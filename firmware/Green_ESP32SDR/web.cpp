// ESP32SDR - server web
// Halaman web adalah satu file statis di flash (webui.h); semua data diambil lewat API JSON.
// Sumber asli: ESPica32 | Diedit oleh: Haikal YG3FSL
#include "web.h"
#include "config.h"
#include "settings.h"
#include "state.h"
#include "kiwi.h"
#include "webui.h"
#include "debug.h"
#include "wifimgr.h"
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <ESPmDNS.h>

static WebServer web(80);
static DNSServer dns;
static bool ap = false;
static uint32_t restartAt = 0;          // restart terjadwal (setelah WiFi berhasil diuji)

// ---------- utilitas ----------
static String jsonEsc(const char* in) {
  String o;
  for (; *in; in++) {
    unsigned char c = (unsigned char)*in;
    if (c == '"' || c == '\\') { o += '\\'; o += (char)c; }
    else if (c < 32) o += ' ';
    else o += (char)c;
  }
  return o;
}

static void sendJson(const String& j) {
  web.sendHeader("Cache-Control", "no-store");
  web.send(200, "application/json", j);
}

// Jawaban aksi: {"ok":1,"msg":"..."}
static void reply(bool ok, const String& msg) {
  String j = F("{\"ok\":");
  j += ok ? '1' : '0';
  j += F(",\"msg\":\"");
  j += jsonEsc(msg.c_str());
  j += F("\"}");
  sendJson(j);
}

// Menerima juga alamat lengkap "http://host:8073/" selain host saja
static void cleanHost(char* host, size_t cap, int& port) {
  String s = host;
  s.trim();
  int i = s.indexOf("://");
  if (i >= 0) s = s.substring(i + 3);
  i = s.indexOf('/');
  if (i >= 0) s = s.substring(0, i);
  i = s.lastIndexOf(':');
  if (i >= 0) {
    int p = s.substring(i + 1).toInt();
    if (p > 0) port = p;
    s = s.substring(0, i);
  }
  strlcpy(host, s.c_str(), cap);
}

// ---------- halaman ----------
static void handleRoot() {
  web.sendHeader("Cache-Control", "no-cache");
  web.send_P(200, "text/html; charset=utf-8", PAGE_HTML);
}

// Info umum: mode, firmware, WiFi, daftar server, mode, step, band
static void handleInfo() {
  String j;
  j.reserve(1800);
  j += F("{\"ap\":");   j += ap ? '1' : '0';
  j += F(",\"tft\":");  j += USE_TFT ? '1' : '0';
  j += F(",\"th\":");   j += String((int)st.theme);
  j += F(",\"fw\":\""); j += F(FW_NAME);
  j += F("\",\"ver\":\""); j += F(FW_VERSION);
  j += F("\",\"src\":\""); j += F(FW_SOURCE);
  j += F("\",\"ed\":\""); j += F(FW_EDITOR);
  j += F("\",\"mdns\":\""); j += F(MDNS_NAME);
  j += F("\",\"ssid\":\""); j += jsonEsc(cfg.wifiSsid);
  j += F("\",\"ip\":\"");   j += jsonEsc(st.ip);
  j += F("\",\"idx\":");    j += String((int)cfg.serverIdx);
  j += F(",\"sv\":[");
  for (int i = 0; i < cfg.serverCount; i++) {
    const KiwiServer& s = cfg.servers[i];
    if (i) j += ',';
    j += F("{\"n\":\""); j += jsonEsc(s.name);
    j += F("\",\"h\":\""); j += jsonEsc(s.host);
    j += F("\",\"p\":");   j += String((int)s.port);
    j += F(",\"k\":");     j += s.pass[0] ? '1' : '0';
    j += '}';
  }
  j += F("],\"modes\":[");
  for (int i = 0; i < MODE_COUNT; i++) {
    if (i) j += ',';
    j += '"'; j += MODES[i].name; j += '"';
  }
  j += F("],\"steps\":[");
  for (int i = 0; i < STEP_COUNT; i++) {
    if (i) j += ',';
    j += String((unsigned long)STEPS[i]);
  }
  j += F("],\"bands\":[");
  for (int i = 0; i < BAND_COUNT; i++) {
    if (i) j += ',';
    j += F("[\""); j += BANDS[i].name; j += F("\",");
    j += String((unsigned long)BANDS[i].khz); j += ',';
    j += String((int)BANDS[i].mode); j += ']';
  }
  j += F("]}");
  sendJson(j);
}

// ---------- aksi server Kiwi ----------
static void handleConnect() {
  char host[64];
  strlcpy(host, web.arg("host").c_str(), sizeof(host));
  int port = web.arg("port").toInt();
  cleanHost(host, sizeof(host), port);
  if (!host[0]) { reply(false, "Host Kiwi belum diisi."); return; }
  if (port <= 0 || port > 65535) port = 8073;

  String nm = web.arg("name");
  nm.trim();
  int idx = serverUpsert(nm.c_str(), host, (uint16_t)port, web.arg("pass").c_str());
  cfg.serverIdx = idx;
  settingsSave();

  if (ap) reply(true, "Server disimpan. Isi WiFi agar radio bisa terhubung setelah restart.");
  else    reply(true, String("Menyambung ke ") + cfg.servers[idx].name + "...");
  if (!ap) kiwiConnect();               // setelah jawaban terkirim (membuka koneksi butuh beberapa detik)
}

static void handleUse() {
  int i = web.arg("i").toInt();
  if (i < 0 || i >= cfg.serverCount) { reply(false, "Server tidak ditemukan."); return; }
  cfg.serverIdx = i;
  settingsSaveIdx();
  if (ap) reply(true, String("Server dipilih: ") + cfg.servers[i].name);
  else    reply(true, String("Menyambung ke ") + cfg.servers[i].name + "...");
  if (!ap) kiwiConnect();
}

static void handleDel() {
  int i = web.arg("i").toInt();
  if (i < 0 || i >= cfg.serverCount) { reply(false, "Server tidak ditemukan."); return; }
  bool wasCurrent = serverRemove(i);
  settingsSave();
  reply(true, "Server dihapus.");
  if (!ap) {
    if (cfg.serverCount == 0) kiwiDisconnect();
    else if (wasCurrent)      kiwiConnect();
  }
}

// ---------- WiFi ----------
static String ipStr(IPAddress a) { return a.toString(); }

// POST /api/wifi/connect : ssid, wpass
//  - mode setup : uji dulu tanpa restart; jika berhasil disimpan lalu restart otomatis
//  - mode normal: simpan lalu restart (koneksi lama harus diputus untuk mencoba yang baru)
static void handleWifiConnect() {
  String ssid = web.arg("ssid");
  ssid.trim();
  String pass = web.arg("wpass");
  if (!ssid.length() || ssid.length() > 32) { reply(false, "Nama WiFi (SSID) tidak valid."); return; }
  if (pass.length() && pass.length() < 8)   { reply(false, "Password WiFi minimal 8 karakter."); return; }
  // password kosong + jaringan sama = pakai password tersimpan
  bool same = strcmp(ssid.c_str(), cfg.wifiSsid) == 0;
  String usePass = (!pass.length() && same) ? String(cfg.wifiPass) : pass;

  if (ap) {
    if (wifiTestState() == WT_RUNNING) { reply(false, "Uji koneksi masih berjalan, tunggu sebentar."); return; }
    reply(true, String("Mencoba menyambung ke ") + ssid + "...");
    wifiTestStart(ssid.c_str(), usePass.c_str());
    return;
  }
  strlcpy(cfg.wifiSsid, ssid.c_str(), sizeof(cfg.wifiSsid));
  strlcpy(cfg.wifiPass, usePass.c_str(), sizeof(cfg.wifiPass));
  settingsSave();
  reply(true, "WiFi disimpan. Radio restart dan mencoba jaringan baru...");
  restartAt = millis() + 800;
}

// GET /api/wifi/scan        -> hasil pemindaian terakhir (atau {"busy":1})
// GET /api/wifi/scan?start=1 -> mulai memindai
static void handleWifiScan() {
  if (web.hasArg("start")) wifiScanStart();
  int n = wifiScanState();
  if (n == WIFI_SCAN_RUNNING) { sendJson(F("{\"busy\":1}")); return; }
  if (n < 0) { sendJson(F("{\"busy\":0,\"list\":[]}")); return; }

  // buang SSID kosong & duplikat (ambil yang terkuat), urutkan dari sinyal terkuat
  const int MAXN = 40;
  int idx[MAXN], cnt = 0;
  for (int i = 0; i < n && cnt < MAXN; i++) {
    String si = WiFi.SSID(i);
    if (!si.length()) continue;
    int dup = -1;
    for (int k = 0; k < cnt; k++) if (WiFi.SSID(idx[k]) == si) { dup = k; break; }
    if (dup >= 0) { if (WiFi.RSSI(i) > WiFi.RSSI(idx[dup])) idx[dup] = i; continue; }
    idx[cnt++] = i;
  }
  for (int a = 1; a < cnt; a++)
    for (int b = a; b > 0 && WiFi.RSSI(idx[b]) > WiFi.RSSI(idx[b - 1]); b--) { int t = idx[b]; idx[b] = idx[b - 1]; idx[b - 1] = t; }

  String j;
  j.reserve(60 + cnt * 60);
  j += F("{\"busy\":0,\"list\":[");
  for (int k = 0; k < cnt; k++) {
    int i = idx[k];
    if (k) j += ',';
    j += F("{\"s\":\""); j += jsonEsc(WiFi.SSID(i).c_str());
    j += F("\",\"r\":"); j += String(WiFi.RSSI(i));
    j += F(",\"c\":");   j += String(WiFi.channel(i));
    j += F(",\"e\":");   j += (WiFi.encryptionType(i) == WIFI_AUTH_OPEN) ? '0' : '1';
    j += '}';
  }
  j += F("]}");
  sendJson(j);
}

// GET /api/wifi/status : status koneksi dan penyebab gagal
static void handleWifiStatus() {
  String j;
  j.reserve(420);
  bool con = !ap && WiFi.status() == WL_CONNECTED;
  j += F("{\"ap\":");   j += ap ? '1' : '0';
  j += F(",\"con\":");  j += con ? '1' : '0';
  j += F(",\"ssid\":\""); j += jsonEsc(cfg.wifiSsid);
  j += F("\",\"bootFail\":\""); j += jsonEsc(st.wifiFail);
  j += F("\",\"disc\":"); j += String((unsigned long)wifiDisconnects());
  j += F(",\"last\":\""); j += jsonEsc(wifiReasonText(wifiLastReason()));
  j += '"';
  if (con) {
    j += F(",\"ip\":\"");  j += ipStr(WiFi.localIP());
    j += F("\",\"gw\":\""); j += ipStr(WiFi.gatewayIP());
    j += F("\",\"mac\":\""); j += WiFi.macAddress();
    j += F("\",\"rssi\":"); j += String(WiFi.RSSI());
    j += F(",\"ch\":");     j += String(WiFi.channel());
  }
  if (ap) {
    int ts = wifiTestState();
    j += F(",\"test\":"); j += String(ts);
    j += F(",\"tssid\":\""); j += jsonEsc(wifiTestSsid());
    j += F("\",\"tsec\":"); j += String((unsigned long)(wifiTestElapsed() / 1000));
    j += F(",\"tfail\":\""); j += jsonEsc(wifiTestFail());
    j += '"';
    if (ts == WT_OK) { j += F(",\"tip\":\""); j += ipStr(WiFi.localIP()); j += '"'; }
    if (restartAt) { j += F(",\"rs\":"); j += String((long)(restartAt - millis()) / 1000 + 1); }
  }
  j += F(",\"up\":"); j += String((unsigned long)(millis() / 1000));
  j += '}';
  sendJson(j);
}

// ---------- sistem ----------
static void handleRestart() {
  reply(true, "Radio restart...");
  restartAt = millis() + 600;
}

// Status singkat dalam teks (untuk cek cepat / skrip)
static void handleStatus() {
  char b[160];
  uint32_t f = st.freqHz;
  const char* nm = cfg.serverCount ? cfg.servers[cfg.serverIdx].name : "-";
  snprintf(b, sizeof(b), "Kiwi: %s (%s) | %lu.%02lu kHz %s | %.0f dBm",
           nm, st.sndOk ? "terhubung" : "terputus",
           (unsigned long)(f / 1000), (unsigned long)((f % 1000) / 10),
           MODES[st.mode].name, (double)st.rssiDbm);
  web.send(200, "text/plain; charset=utf-8", b);
}

// ---------- kontrol radio ----------
static void sendState() {
  String j;
  j.reserve(280);
  const char* nm = cfg.serverCount ? cfg.servers[cfg.serverIdx].name : "-";
  j += F("{\"f\":");  j += String((unsigned long)st.freqHz);
  j += F(",\"m\":");  j += String((int)st.mode);
  j += F(",\"s\":");  j += String((int)st.stepIdx);
  j += F(",\"v\":");  j += String((int)st.volume);
  j += F(",\"ok\":"); j += st.sndOk ? '1' : '0';
  j += F(",\"w\":");  j += st.wifiOk ? '1' : '0';
  j += F(",\"d\":");  j += String((int)st.rssiDbm);
  j += F(",\"ovl\":"); j += st.adcOvl ? '1' : '0';
  j += F(",\"bf\":"); j += String((int)st.bufFloorMs);
  j += F(",\"ba\":"); j += st.bufAuto ? '1' : '0';
  j += F(",\"ad\":"); j += st.adpcm ? '1' : '0';
  j += F(",\"bm\":"); j += String((int)st.bufMs);
  j += F(",\"bt\":"); j += String((int)st.bufTargetMs);
  j += F(",\"u\":");  j += String((int)st.underruns);
  j += F(",\"bw\":"); j += String((unsigned long)st.bandwidthHz);
  j += F(",\"idx\":"); j += String((int)cfg.serverIdx);
  j += F(",\"rs\":"); j += String((int)WiFi.RSSI());
  j += F(",\"th\":"); j += String((int)st.theme);
  j += F(",\"pn\":"); j += String((int)st.panel);
  j += F(",\"wf\":"); j += st.wfEnable ? '1' : '0';
  j += F(",\"ws\":"); j += String((int)st.wfState);
  j += F(",\"bl\":"); j += String((int)st.bright);
  j += F(",\"mu\":"); j += st.muted ? '1' : '0';
  j += F(",\"rt\":"); j += st.tftRot180 ? '1' : '0';
  j += F(",\"sw\":"); j += st.tftSwapRB ? '1' : '0';
  j += F(",\"tp\":"); j += String((int)st.tftPanel);
  j += F(",\"wsp\":"); j += String((int)st.wfSpeed);
  j += F(",\"wzm\":"); j += String((int)st.wfZoom);
  j += F(",\"n\":\""); j += jsonEsc(nm);
  j += F("\",\"st\":\""); j += jsonEsc(st.status);
  j += F("\"}");
  sendJson(j);
}

static void handleState() { sendState(); }

static void handleDebug() {
  String t;
  t.reserve(2600);
  dbgReport(t);
  web.sendHeader("Cache-Control", "no-store");
  web.send(200, "text/plain; charset=utf-8", t);
}

static void clampFreq(long& f) {
  if (f < 10000) f = 10000;
  if (f > (long)st.bandwidthHz) f = st.bandwidthHz;
}

// POST /api/set : f (Hz), df (Hz, relatif), m (mode), s (step), v (volume),
//                 bf (buffer min ms), ba (buffer otomatis), ad (ADPCM), dr (reset diagnostik)
static void handleSet() {
  bool tune = false;
  if (web.hasArg("f")) {
    long f = web.arg("f").toInt();
    clampFreq(f);
    st.freqHz = (uint32_t)f;
    tune = true;
  }
  if (web.hasArg("df")) {
    long step = STEPS[st.stepIdx];
    long df = web.arg("df").toInt();
    long f = (long)st.freqHz + df;
    // rapikan ke kelipatan step searah gerakan (versi lama selalu memotong ke bawah,
    // sehingga tombol "-" dari frekuensi tak rata bisa melompat lebih dari 1 step)
    if (df >= 0) f = (f / step) * step;
    else         f = ((f + step - 1) / step) * step;
    clampFreq(f);
    st.freqHz = (uint32_t)f;
    tune = true;
  }
  if (web.hasArg("m")) {
    int m = web.arg("m").toInt();
    if (m >= 0 && m < MODE_COUNT && m != st.mode) { st.mode = m; tune = true; }
  }
  if (web.hasArg("s")) {
    int s = web.arg("s").toInt();
    if (s >= 0 && s < STEP_COUNT) st.stepIdx = s;
  }
  if (web.hasArg("bf")) {
    int b = web.arg("bf").toInt();
    if (b >= 100 && b <= 2000) st.bufFloorMs = b;
  }
  if (web.hasArg("dr")) dbgClearCounters();
  if (web.hasArg("ad")) st.adpcm = web.arg("ad").toInt() != 0;
  if (web.hasArg("ba")) st.bufAuto = web.arg("ba").toInt() != 0;
  if (web.hasArg("th")) st.theme = web.arg("th").toInt() % THEME_COUNT;
  if (web.hasArg("pn")) st.panel = web.arg("pn").toInt() % PANEL_COUNT;
  if (web.hasArg("wf")) st.wfEnable = web.arg("wf").toInt() != 0;
  if (web.hasArg("bl")) st.bright = constrain((int)web.arg("bl").toInt(), 10, 100);
  if (web.hasArg("mu")) st.muted = web.arg("mu").toInt() != 0;
  if (web.hasArg("rt")) st.tftRot180 = web.arg("rt").toInt() != 0;
  if (web.hasArg("sw")) st.tftSwapRB = web.arg("sw").toInt() != 0;
  if (web.hasArg("tp")) st.tftPanel = web.arg("tp").toInt() % 3;
  if (web.hasArg("wsp")) st.wfSpeed = constrain((int)web.arg("wsp").toInt(), 1, 4);
  if (web.hasArg("wzm")) { int z = web.arg("wzm").toInt(); if (z >= 7 && z <= 12) st.wfZoom = z; }
  if (web.hasArg("v")) {
    int v = web.arg("v").toInt();
    st.volume = constrain(v, 0, 100);
  }
  if (tune) kiwiRequestTune();
  sendState();
}

static void handleNotFound() {
  if (ap) handleRoot();                     // portal captive: alamat apa pun -> halaman utama
  else    web.send(404, "text/plain", "404 - tidak ditemukan");
}

// ---------- API ----------
void webStart(bool apMode) {
  ap = apMode;
  if (ap) {
    WiFi.persistent(false);
    WiFi.mode(WIFI_AP_STA);              // AP untuk portal + STA untuk memindai & menguji WiFi
    WiFi.softAP(PORTAL_SSID, PORTAL_PASS);
    delay(300);
    dns.start(53, "*", WiFi.softAPIP());
  } else {
    if (MDNS.begin(MDNS_NAME)) MDNS.addService("http", "tcp", 80);
  }
  web.on("/", HTTP_GET, handleRoot);
  web.on("/status", HTTP_GET, handleStatus);
  web.on("/api/info", HTTP_GET, handleInfo);
  if (!ap) {
    web.on("/api/state", HTTP_GET, handleState);
    web.on("/api/debug", HTTP_GET, handleDebug);
    web.on("/api/set", HTTP_POST, handleSet);
  }
  web.on("/api/connect", HTTP_POST, handleConnect);
  web.on("/api/use", HTTP_POST, handleUse);
  web.on("/api/del", HTTP_POST, handleDel);
  web.on("/api/wifi/connect", HTTP_POST, handleWifiConnect);
  web.on("/api/wifi/scan", HTTP_GET, handleWifiScan);
  web.on("/api/wifi/status", HTTP_GET, handleWifiStatus);
  web.on("/api/restart", HTTP_POST, handleRestart);
  web.onNotFound(handleNotFound);
  web.begin();
}

void webLoop() {
  if (ap) dns.processNextRequest();
  web.handleClient();

  // mode setup: WiFi baru berhasil diuji -> simpan, beri waktu halaman menampilkan IP, lalu restart
  static bool testSaved = false;
  if (ap && !testSaved && wifiTestState() == WT_OK) {
    strlcpy(cfg.wifiSsid, wifiTestSsid(), sizeof(cfg.wifiSsid));
    strlcpy(cfg.wifiPass, wifiTestPass(), sizeof(cfg.wifiPass));
    settingsSave();
    st.wifiFail[0] = 0;
    testSaved = true;
    restartAt = millis() + 8000;
    Serial.printf("[wifi] uji berhasil: '%s' IP %s, restart...\n", cfg.wifiSsid, WiFi.localIP().toString().c_str());
  }
  if (restartAt && (int32_t)(millis() - restartAt) >= 0) {
    delay(100);
    ESP.restart();
  }
}
