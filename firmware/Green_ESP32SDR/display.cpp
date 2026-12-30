// ESP32SDR - tampilan OLED 128x64
// Animasi booting, layar WiFi, layar utama ala radio SSB (S-meter berskala + peak hold).
// Sumber asli: ESPica32 | Diedit oleh: Haikal YG3FSL
#include "config.h"
#if !USE_TFT          // driver OLED; untuk TFT lihat display_tft.cpp
#include "display.h"
#include "state.h"
#include "settings.h"
#include "logo.h"
#include <U8g2lib.h>
#include <math.h>

#if OLED_SH1106
static U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE, PIN_OLED_SCL, PIN_OLED_SDA);
#else
static U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE, PIN_OLED_SCL, PIN_OLED_SDA);
#endif

#define FONT_S  u8g2_font_5x8_tr
#define FONT_M  u8g2_font_6x10_tr
#define FONT_B  u8g2_font_6x13B_tr

// ====================== utilitas gambar ======================
static float ease(float t) { if (t < 0) return 0; if (t > 1) return 1; return t * t * (3 - 2 * t); }

static void centerStr(int y, const char* s) {
  u8g2.drawStr((128 - u8g2.getStrWidth(s)) / 2, y, s);
}

// potong teks agar lebarnya <= maxW piksel (font aktif)
static void fitStr(char* s, int maxW) {
  size_t n = strlen(s);
  while (n && u8g2.getStrWidth(s) > maxW) s[--n] = 0;
}

// bilah judul terbalik
static void header(const char* t) {
  u8g2.setFont(FONT_S);
  u8g2.drawRBox(0, 0, 128, 11, 1);
  u8g2.setDrawColor(0);
  centerStr(8, t);
  u8g2.setDrawColor(1);
}

// angka mini 3x5 untuk skala S-meter
struct TinyGlyph { char c; uint16_t bits; };
static const TinyGlyph TINY[] = {
  {'0', 0x7b6f}, {'1', 0x749a}, {'2', 0x73e7}, {'3', 0x79a7}, {'4', 0x49ed},
  {'5', 0x79cf}, {'6', 0x7bcf}, {'7', 0x24a7}, {'8', 0x7bef}, {'9', 0x79ef},
  {'+', 0x05d0}, {'S', 0x79cf},
};
static void tinyStr(int x, int y, const char* s) {     // y = baris atas
  for (; *s; s++, x += 4) {
    uint16_t b = 0;
    for (const TinyGlyph& g : TINY) if (g.c == *s) { b = g.bits; break; }
    for (int r = 0; r < 5; r++)
      for (int c = 0; c < 3; c++)
        if (b & (1 << (r * 3 + c))) u8g2.drawPixel(x + c, y + r);
  }
}
static int tinyW(const char* s) { return (int)strlen(s) * 4 - 1; }

// angka 7-segmen ala display radio (lebar 10, tinggi 19, tebal 2)
static void seg7(int x, int y, char ch) {
  static const char* const SEG[10] = {"abcdef", "bc", "abged", "abgcd", "fgbc", "afgcd", "afgedc", "abc", "abcdefg", "abcdfg"};
  if (ch < '0' || ch > '9') return;
  const int w = 10, h = 19, t = 2, m = h / 2;
  const char* on = SEG[ch - '0'];
  if (strchr(on, 'a')) u8g2.drawBox(x + 1, y, w - 2, t);
  if (strchr(on, 'g')) u8g2.drawBox(x + 1, y + m - 1, w - 2, t);
  if (strchr(on, 'd')) u8g2.drawBox(x + 1, y + h - t, w - 2, t);
  if (strchr(on, 'f')) u8g2.drawBox(x, y + 1, t, m - 1);
  if (strchr(on, 'b')) u8g2.drawBox(x + w - t, y + 1, t, m - 1);
  if (strchr(on, 'e')) u8g2.drawBox(x, y + m + 1, t, h - m - 2);
  if (strchr(on, 'c')) u8g2.drawBox(x + w - t, y + m + 1, t, h - m - 2);
}

// frekuensi gaya radio "7.100.00" (MHz.kHz.10Hz), rata kanan di xr
static void freq7(int xr, int y, uint32_t hz) {
  char b[16];
  snprintf(b, sizeof(b), "%lu.%03lu.%02lu", (unsigned long)(hz / 1000000UL),
           (unsigned long)((hz % 1000000UL) / 1000UL), (unsigned long)((hz % 1000UL) / 10UL));
  int x = xr;
  for (int i = (int)strlen(b) - 1; i >= 0; i--) {
    if (b[i] == '.') { x -= 4; u8g2.drawBox(x + 1, y + 17, 2, 2); }
    else             { x -= 12; seg7(x, y, b[i]); }
  }
}

static bool logoPixel(int x, int y) {
  const int bpr = (LOGO_W + 7) / 8;
  return (pgm_read_byte(&LOGO_BITS[y * bpr + (x >> 3)]) >> (x & 7)) & 1;
}

// generator acak sederhana (deterministik per frame)
static uint32_t rngState = 1;
static void rngSeed(uint32_t s) { rngState = s * 2654435761u + 12345u; }
static uint32_t rng() { rngState = rngState * 1664525u + 1013904223u; return rngState >> 8; }
static int rngRange(int lo, int hi) { return lo + (int)(rng() % (uint32_t)(hi - lo + 1)); }

// ====================== animasi booting ======================
static uint8_t spec[64];

static void bootInitSpectrum() {
  rngSeed(7);
  for (int i = 0; i < 64; i++) {
    int h = rngRange(2, 9);
    const int pk[3][2] = {{20, 28}, {37, 18}, {48, 12}};
    for (auto& p : pk) { int v = p[1] - abs(i - p[0]) * 6; if (v > 0) h += v; }
    spec[i] = h > 40 ? 40 : h;
  }
}

static void drawBoot(uint32_t ms) {
  rngSeed(1000 + ms / 50);
  const int lx = (128 - LOGO_W) / 2, ly = 10;
  if (ms < 1000) {                                   // fase 1: sapuan spektrum 0-30 MHz
    int sx = (int)(ease(ms / 900.0f) * 128);
    for (int i = 0; i < 64; i++) {
      int x = i * 2;
      if (x > sx) break;
      int hh = spec[i] + rngRange(-1, 1);
      if (hh > 40) hh = 40;
      if (hh < 1) hh = 1;
      u8g2.drawBox(x, 63 - hh, 1, hh);
    }
    u8g2.drawVLine(sx > 127 ? 127 : sx, 14, 50);
    u8g2.setFont(FONT_S);
    u8g2.drawStr(0, 7, "SCAN");
    char b[12];
    snprintf(b, sizeof(b), "%4.1fMHz", sx / 128.0f * 30.0f);
    u8g2.drawStr(128 - u8g2.getStrWidth(b), 7, b);
    u8g2.drawHLine(0, 9, 128);
    if ((ms / 150) % 2) u8g2.drawBox(24, 2, 4, 4);
  } else if (ms < 1800) {                            // fase 2: spektrum turun, logo muncul (glitch)
    float t = ease((ms - 1000) / 600.0f);
    for (int i = 0; i < 64; i++) {
      int hh = (int)(spec[i] * (1 - t) + 4 * t);
      if (hh < 1) hh = 1;
      u8g2.drawBox(i * 2, 63 - hh, 1, hh);
    }
    float reveal = ease(((int)ms - 1150) / 500.0f);
    int half = (int)(reveal * 10);
    for (int y = 0; y < LOGO_H; y++) {
      int sy = ly + y;
      if (abs(sy - 18) > half) continue;
      int dx = 0;
      if (reveal < 0.9f && (rng() % 100) < 35) dx = rngRange(-3, 3);
      for (int x = 0; x < LOGO_W; x++)
        if (logoPixel(x, y)) u8g2.drawPixel(lx + x + dx, sy);
    }
  } else {                                           // fase 3: gelombang, kredit, progres
    uint32_t t3 = ms - 1800;
    u8g2.drawXBMP(lx, ly, LOGO_W, LOGO_H, LOGO_BITS);
    u8g2.setFont(FONT_S);
    u8g2.drawHLine(4, 30, 120);
    float ph = t3 / 90.0f, amp = 4.0f * ease(t3 / 400.0f);
    int prev = -1;
    for (int x = 4; x < 124; x++) {
      int y = (int)lroundf(37 + amp * sinf(x / 6.0f - ph) * sinf(x / 120.0f * (float)M_PI));
      if (prev >= 0) { int a = min(prev, y), b = max(prev, y); u8g2.drawVLine(x, a, b - a + 1); }
      prev = y;
    }
    u8g2.setFont(FONT_S);
    static const char line1[] = "by " FW_EDITOR;
    char b[40];
    int n = (int)((sizeof(line1) - 1) * ease(t3 / 700.0f));
    memcpy(b, line1, n);
    b[n] = 0;
    if (n < (int)sizeof(line1) - 1 && (t3 / 100) % 2) strcat(b, "_");
    centerStr(52, b);
    if (t3 > 600) centerStr(61, FW_SOURCE " . v" FW_VERSION);
    u8g2.drawHLine(0, 63, (int)(128 * ease(t3 / 1200.0f)));
  }
}

// ====================== layar WiFi ======================
static void drawWifiConnect(uint32_t ms) {
  header("MENGHUBUNGKAN WIFI");
  const int cx = 64, cy = 34;
  int k = (ms / 250) % 4;                            // busur menyala bergantian
  u8g2.drawBox(cx - 1, cy - 1, 3, 3);
  for (int r = 1; r <= k; r++) {
    for (int a = -45; a <= 45; a += 3) {
      float s = sinf(a * (float)M_PI / 180), c = cosf(a * (float)M_PI / 180);
      for (int th = 0; th < 2; th++) {
        float rr = r * 5 + 1 + th;
        u8g2.drawPixel(cx + (int)lroundf(rr * s), cy - (int)lroundf(rr * c));
      }
    }
  }
  char b[40];
  u8g2.setFont(FONT_M);
  strlcpy(b, cfg.wifiSsid, sizeof(b));
  fitStr(b, 126);
  centerStr(50, b);
  u8g2.setFont(FONT_S);
  snprintf(b, sizeof(b), "percobaan %us / %us", (unsigned)st.wifiSecs, (unsigned)(WIFI_CONNECT_TIMEOUT_MS / 1000));
  centerStr(61, b);
}

// teks penyebab: font besar bila muat, bila tidak dua baris font kecil
static void drawReason(int x, const char* txt) {
  int maxW = 128 - x;
  u8g2.setFont(FONT_B);
  if (u8g2.getStrWidth(txt) <= maxW) { u8g2.drawStr(x, 26, txt); return; }
  u8g2.setFont(FONT_M);
  if (u8g2.getStrWidth(txt) <= maxW) { u8g2.drawStr(x, 25, txt); return; }
  u8g2.setFont(FONT_S);
  char a[40];
  strlcpy(a, txt, sizeof(a));
  int maxC = maxW / 5, cut = -1;
  for (int i = 0; a[i] && i <= maxC; i++) if (a[i] == ' ') cut = i;
  if (cut < 0) { fitStr(a, maxW); u8g2.drawStr(x, 24, a); return; }
  a[cut] = 0;
  u8g2.drawStr(x, 21, a);
  char* r = a + cut + 1;
  fitStr(r, maxW);
  u8g2.drawStr(x, 30, r);
}

static void drawWifiFail() {
  header("WIFI GAGAL");
  u8g2.drawFrame(4, 15, 15, 15);                     // ikon tanda seru
  u8g2.drawVLine(11, 18, 6);
  u8g2.drawVLine(11, 26, 2);
  drawReason(24, st.wifiFail[0] ? st.wifiFail : "Tidak diketahui");
  char b[40];
  u8g2.setFont(FONT_S);
  snprintf(b, sizeof(b), "SSID: %s", cfg.wifiSsid);
  fitStr(b, 104);
  u8g2.drawStr(24, 39, b);
  u8g2.drawHLine(0, 42, 128);
  centerStr(52, st.apMode ? "Mode setup aktif" : "Buka mode setup...");
  centerStr(62, "WiFi: " PORTAL_SSID);
}

static void drawSetup() {
  header("MODE SETUP");
  u8g2.setFont(FONT_S);
  u8g2.drawStr(0, 22, "1 Sambung WiFi:");
  u8g2.setFont(FONT_M);
  u8g2.drawStr(6, 32, PORTAL_SSID);
  u8g2.setFont(FONT_S);
  u8g2.drawStr(0, 42, "  pass: " PORTAL_PASS);
  u8g2.drawStr(0, 54, "2 Buka browser:");
  u8g2.setFont(FONT_M);
  u8g2.drawStr(6, 63, "192.168.4.1");
}

static void drawInfo() {
  header("ALAMAT WEB");
  u8g2.setFont(FONT_S);
  centerStr(24, "Buka di browser:");
  u8g2.setFont(FONT_B);
  centerStr(40, st.ip);
  u8g2.setFont(FONT_S);
  centerStr(54, "atau " MDNS_NAME ".local");
}

// ====================== layar utama ala radio SSB ======================
static const int X0 = 7, X9 = 72, XE = 124;           // posisi S0, S9, +60 dB pada skala

static int dbmToX(float dbm) {
  float x;
  if (dbm <= -73.0f) x = X0 + (dbm + 127.0f) / 54.0f * (X9 - X0);
  else               x = X9 + fminf(60.0f, dbm + 73.0f) / 60.0f * (XE - X9);
  if (x < X0) x = X0;
  return (int)x;
}
static int dbmToXr(float dbm) {                       // dibulatkan (untuk tick/label)
  if (dbm <= -73.0f) return (int)lroundf(X0 + (dbm + 127.0f) / 54.0f * (X9 - X0));
  return (int)lroundf(X9 + fminf(60.0f, dbm + 73.0f) / 60.0f * (XE - X9));
}

static void sText(char* b, size_t cap, float dbm) {
  if (dbm <= -73.0f) {
    int s = (int)floorf((dbm + 127.0f) / 6.0f);
    snprintf(b, cap, "S%d", s < 0 ? 0 : s);
  } else {
    int k = (int)lroundf((dbm + 73.0f) / 10.0f) * 10;
    if (k <= 0) snprintf(b, cap, "S9"); else snprintf(b, cap, "S9+%d", k);
  }
}

static int wifiBars() {
  if (!st.wifiOk) return 0;
  int r = st.wifiRssi;
  return r > -55 ? 4 : r > -65 ? 3 : r > -75 ? 2 : r > -85 ? 1 : 0;
}

static float peakDbm = -127.0f;

static void stepLabel(char* b, size_t cap) {
  uint32_t s = STEPS[st.stepIdx];
  if (s >= 1000) snprintf(b, cap, "%luk", (unsigned long)(s / 1000));
  else           snprintf(b, cap, "%lu", (unsigned long)s);
}

static const char* statusText() {
  if (st.status[0])          return st.status;
  if (!st.wifiOk)            return "WiFi terputus";
  if (cfg.serverCount == 0)  return "Tambah Kiwi di web";
  return "Menyambung Kiwi...";
}

// pemilih di baris bawah (fokus BAND / SERVER): [label] < nilai >
static void selectorRow(const char* label, const char* value) {
  u8g2.setFont(FONT_S);
  int lw = u8g2.getStrWidth(label) + 5;
  u8g2.drawRBox(0, 53, lw, 11, 1);
  u8g2.setDrawColor(0);
  u8g2.drawStr(3, 62, label);
  u8g2.setDrawColor(1);
  int xl = lw + 3, xr = 127;
  u8g2.drawTriangle(xl, 58, xl + 3, 55, xl + 3, 61);       // panah kiri
  u8g2.drawTriangle(xr, 58, xr - 3, 55, xr - 3, 61);       // panah kanan
  char b[32];
  strlcpy(b, value, sizeof(b));
  u8g2.setFont(FONT_B);
  int room = (xr - 6) - (xl + 6);
  fitStr(b, room);
  int w = u8g2.getStrWidth(b);
  u8g2.drawStr(xl + 6 + (room - w) / 2, 63, b);
}

static void drawMain() {
  char b[40];
  bool ok = st.sndOk;
  float dbm = st.rssiDbm;

  // --- bilah atas: mode | step | volume (fokus encoder = kotak terbalik) ---
  u8g2.setFont(FONT_S);
  char sl[8], vl[8];
  stepLabel(sl, sizeof(sl));
  snprintf(vl, sizeof(vl), "V%d", (int)st.volume);
  struct { int x; const char* t; int w; uint8_t f; } fld[3] = {
    {1, MODES[st.mode].name, 19, F_MODE}, {23, sl, 17, F_STEP}, {43, vl, 21, F_VOL}};
  for (auto& f : fld) {
    int tx = f.x + (f.w - 2 - u8g2.getStrWidth(f.t)) / 2;
    if (st.focus == f.f) {
      u8g2.drawRBox(f.x - 1, 0, f.w, 10, 1);
      u8g2.setDrawColor(0);
      u8g2.drawStr(tx, 8, f.t);
      u8g2.setDrawColor(1);
    } else {
      u8g2.drawStr(tx, 8, f.t);
    }
  }
  // indikator Kiwi (bulat penuh = terhubung)
  if (ok) {
    u8g2.drawBox(105, 3, 4, 4);
    u8g2.drawVLine(104, 4, 2); u8g2.drawVLine(109, 4, 2);
    u8g2.drawHLine(106, 2, 2); u8g2.drawHLine(106, 7, 2);
  } else {
    u8g2.drawFrame(105, 2, 4, 6);
  }
  // sinyal WiFi 4 batang
  int bars = wifiBars();
  for (int i = 0; i < 4; i++) {
    int h = 2 + i * 2, x = 116 + i * 3;
    if (i < bars) u8g2.drawBox(x, 8 - h, 2, h);
    else          u8g2.drawHLine(x, 7, 2);
  }
  u8g2.drawHLine(0, 11, 128);

  // --- frekuensi 7-segmen ---
  freq7(108, 14, st.freqHz);
  u8g2.drawStr(110, 22, ok ? "RX" : "--");
  u8g2.drawStr(110, 32, "MHz");
  if (st.focus == F_FREQ) u8g2.drawHLine(110, 24, 10);      // garis kecil = encoder sedang tuning

  // --- skala S-meter ---
  tinyStr(0, 36, "S");
  static const char* const sl1[5] = {"1", "3", "5", "7", "9"};
  for (int i = 0; i < 5; i++) tinyStr(dbmToXr(-127.0f + (1 + i * 2) * 6) - 1, 36, sl1[i]);
  static const char* const sl2[3] = {"+20", "+40", "+60"};
  for (int i = 0; i < 3; i++) {
    int x = dbmToXr(-73.0f + 20 * (i + 1)), tw = tinyW(sl2[i]);
    int lx = x - tw / 2;
    if (lx > 127 - tw) lx = 127 - tw;
    tinyStr(lx, 36, sl2[i]);
  }
  u8g2.drawHLine(X0, 44, XE - X0 + 1);
  for (int s = 0; s <= 9; s++) {
    int x = dbmToXr(-127.0f + s * 6);
    if (s % 2) u8g2.drawVLine(x, 42, 2); else u8g2.drawPixel(x, 43);
  }
  for (int db = 10; db <= 60; db += 10) {
    int x = dbmToXr(-73.0f + db);
    if (db % 20 == 0) u8g2.drawVLine(x, 42, 2); else u8g2.drawPixel(x, 43);
  }
  u8g2.drawHLine(X9, 45, XE - X9 + 1);                     // zona di atas S9: garis tebal

  // --- bar tersegmen + tahan puncak ---
  if (ok) {
    int xe = dbmToX(dbm);
    for (int x = X0; x + 1 <= xe; x += 3) {
      u8g2.drawBox(x, 46, 2, 5);
      if (x >= X9) {                                        // zona +dB berpola
        u8g2.setDrawColor(0);
        u8g2.drawHLine(x, 48, 2);
        u8g2.setDrawColor(1);
      }
    }
    u8g2.drawVLine(dbmToX(peakDbm), 45, 7);
  } else {
    for (int x = X0; x < XE; x += 3) u8g2.drawPixel(x, 48);
  }

  // --- baris bawah ---
  if (st.focus == F_BAND) {
    int bi = st.bandSel;
    char v[24];
    snprintf(v, sizeof(v), "%s %lu", BANDS[bi].name, (unsigned long)BANDS[bi].khz);
    selectorRow("BAND", v);
    return;
  }
  if (st.focus == F_SERVER) {
    char lab[16];
    if (cfg.serverCount) {
      snprintf(lab, sizeof(lab), "SRV %d/%d", st.srvSel + 1, cfg.serverCount);
      selectorRow(lab, cfg.servers[st.srvSel].name);
    } else {
      selectorRow("SRV", "(kosong)");
    }
    return;
  }
  if ((int32_t)(st.toastUntil - millis()) > 0) {
    u8g2.setFont(FONT_S);
    strlcpy(b, st.toast, sizeof(b));
    fitStr(b, 124);
    int w = u8g2.getStrWidth(b);
    u8g2.drawRBox((128 - w) / 2 - 3, 53, w + 6, 11, 1);
    u8g2.setDrawColor(0);
    u8g2.drawStr((128 - w) / 2, 62, b);
    u8g2.setDrawColor(1);
    return;
  }
  if (ok) {
    char sv[12], dv[8];
    sText(sv, sizeof(sv), dbm);
    snprintf(dv, sizeof(dv), "%d", (int)lroundf(dbm));
    u8g2.setFont(FONT_B);
    u8g2.drawStr(0, 63, sv);
    int sw = u8g2.getStrWidth(sv), dw = u8g2.getStrWidth(dv);
    u8g2.setFont(FONT_S);
    int xr = 127 - u8g2.getStrWidth("dBm");
    u8g2.drawStr(xr, 63, "dBm");
    u8g2.setFont(FONT_B);
    u8g2.drawStr(xr - dw - 1, 63, dv);
    u8g2.setFont(FONT_S);
    int xl = sw + 4, room = (xr - dw - 4 - xl);
    strlcpy(b, cfg.servers[cfg.serverIdx].name, sizeof(b));
    fitStr(b, room);
    u8g2.drawStr(xl + (room - u8g2.getStrWidth(b)) / 2, 62, b);
  } else {
    u8g2.setFont(FONT_S);
    strlcpy(b, statusText(), sizeof(b));
    fitStr(b, 126);
    centerStr(62, b);
  }
}

// ====================== task ======================
static uint32_t mix(uint32_t h, uint32_t v) { return (h ^ v) * 16777619u; }
static uint32_t mixStr(uint32_t h, const char* s) { for (; *s; s++) h = mix(h, (uint8_t)*s); return h; }

// Sidik isi layar utama: hanya digambar ulang bila berubah (lalu lintas I2C lebih sedikit)
static uint32_t signature(int screen) {
  uint32_t h = 2166136261u;
  h = mix(h, screen);
  h = mix(h, st.freqHz); h = mix(h, st.mode); h = mix(h, st.stepIdx); h = mix(h, st.volume);
  h = mix(h, st.focus); h = mix(h, st.bandSel); h = mix(h, st.srvSel);
  h = mix(h, (uint32_t)(int32_t)lroundf(st.rssiDbm)); h = mix(h, (uint32_t)(int32_t)peakDbm);
  h = mix(h, st.sndOk); h = mix(h, st.wifiOk); h = mix(h, wifiBars());
  h = mix(h, cfg.serverCount); h = mix(h, cfg.serverIdx);
  h = mixStr(h, st.status);
  bool toastOn = (int32_t)(st.toastUntil - millis()) > 0;
  h = mix(h, toastOn);
  if (toastOn) h = mixStr(h, st.toast);
  h = mixStr(h, cfg.servers[cfg.serverIdx].name);
  return h;
}

static void updatePeak() {
  static uint32_t peakT = 0;
  uint32_t now = millis();
  float d = st.rssiDbm;
  if (!st.sndOk) { peakDbm = -127.0f; return; }
  if (d >= peakDbm) { peakDbm = d; peakT = now; }
  else if (now - peakT > 1000) {                    // tahan 1 detik, lalu turun ~15 dB/detik
    peakDbm -= 0.6f;
    if (peakDbm < d) peakDbm = d;
  }
}

enum { SCR_MAIN, SCR_INFO, SCR_SETUP, SCR_FAIL, SCR_CONNECT };

static void displayTask(void*) {
  u8g2.begin();
  u8g2.setBusClock(400000);
  u8g2.setFontMode(1);                              // teks transparan

  // animasi booting "ESP32SDR"
  bootInitSpectrum();
  uint32_t t0 = millis();
  for (;;) {
    uint32_t el = millis() - t0;
    u8g2.clearBuffer();
    drawBoot(el > BOOT_ANIM_MS ? BOOT_ANIM_MS : el);
    u8g2.sendBuffer();
    if (el >= BOOT_ANIM_MS + 300) break;
    vTaskDelay(pdMS_TO_TICKS(40));
  }

  uint32_t last = 0;
  bool first = true;
  for (;;) {
    uint32_t now = millis();
    updatePeak();
    int scr;
    if (st.wifiPhase == WP_CONNECTING)                     scr = SCR_CONNECT;
    else if (st.apMode)                                    scr = (st.wifiFail[0] && (now / 1000) % 6 >= 4) ? SCR_FAIL : SCR_SETUP;
    else if (st.wifiPhase == WP_FAIL)                      scr = SCR_FAIL;
    else if ((int32_t)(st.infoUntil - now) > 0)            scr = SCR_INFO;
    else                                                   scr = SCR_MAIN;

    // layar beranimasi: digambar setiap frame; layar lain hanya jika isinya berubah
    uint32_t sig = (scr == SCR_CONNECT) ? now / 250 + st.wifiSecs * 7 : signature(scr);
    if (first || sig != last) {
      u8g2.clearBuffer();
      switch (scr) {
        case SCR_CONNECT: drawWifiConnect(now); break;
        case SCR_SETUP:   drawSetup();          break;
        case SCR_FAIL:    drawWifiFail();       break;
        case SCR_INFO:    drawInfo();           break;
        default:          drawMain();           break;
      }
      u8g2.sendBuffer();
      last = sig;
      first = false;
    }
    vTaskDelay(pdMS_TO_TICKS(40));
  }
}

void displayInit() {
  xTaskCreatePinnedToCore(displayTask, "oled", 4096, nullptr, 1, nullptr, 0);
}
#endif  // !USE_TFT
