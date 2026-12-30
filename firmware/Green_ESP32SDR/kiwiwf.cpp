// Green ESP32SDR - klien waterfall KiwiSDR
// Membuka koneksi kedua "/kiwi/<id>/W/F" (id sama dengan koneksi audio, jadi Kiwi menghitungnya satu pendengar),
// meminta potongan sempit di sekitar frekuensi tala, lalu mengecilkan 1024 bin menjadi 160 piksel.
// Berjalan di task sendiri agar pembukaan koneksi (memblokir beberapa detik) tidak memutus audio.
// Sumber asli: ESPica32 | Diedit oleh: Haikal YG3FSL
#include "config.h"
#if USE_TFT
#include "kiwiwf.h"
#include "kiwiws.h"
#include "kiwi.h"
#include "state.h"
#include "settings.h"
#include <stdarg.h>

uint8_t           wfBuf[WF_ROWS][WF_W];
volatile uint16_t wfHead = 0;
volatile uint32_t wfLines = 0;
volatile float    wfSpanKhz = 14.648f;

static Kws      ws;
static float    floorDb = 60.0f;        // perkiraan derau (nilai bin) yang dihaluskan
static uint32_t lastLineAt = 0;
static uint32_t centerHz = 0;           // frekuensi tengah yang terakhir diminta
static float    shiftFrac = 0;          // sisa pergeseran < 1 piksel (penting di zoom lebar)
static uint8_t  zoomNow = 12, speedNow = 3;

static void sendf(const char* fmt, ...) {
  char buf[160];
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(buf, sizeof(buf), fmt, ap);
  va_end(ap);
  ws.sendText(buf);
}

// geser seluruh riwayat secara horizontal saat frekuensi berubah (gambar lama ikut bergeser)
static void shiftRows(int px) {
  if (px == 0) return;
  if (px >= WF_W || px <= -WF_W) { memset(wfBuf, 0, sizeof(wfBuf)); return; }
  for (int r = 0; r < WF_ROWS; r++) {
    uint8_t* row = wfBuf[r];
    if (px > 0) { memmove(row, row + px, WF_W - px); memset(row + WF_W - px, 0, px); }
    else        { memmove(row - px, row, WF_W + px); memset(row, 0, -px); }
  }
}

static void sendCenter(bool shift) {
  uint32_t f = st.freqHz;
  float span = st.bandwidthHz / 1000.0f / (float)(1 << zoomNow);
  wfSpanKhz = span;
  if (shift && centerHz) {
    float px = ((int32_t)(f - centerHz)) / 1000.0f / span * WF_W + shiftFrac;
    int ip = (int)lroundf(px);
    shiftFrac = px - ip;                  // disimpan: langkah tuning kecil tetap terakumulasi
    shiftRows(ip);
  } else shiftFrac = 0;
  centerHz = f;
  sendf("SET zoom=%d cf=%.3f", zoomNow, f / 1000.0);
}

// satu baris W/F: header 16 byte lalu 1024 bin 8-bit (dBm = nilai - 255)
static void onLine(const uint8_t* bins, size_t n) {
  if (n < WF_W) return;
  uint8_t raw[WF_W], px[WF_W];
  uint16_t hist[64] = {0};
  for (int i = 0; i < WF_W; i++) {
    size_t b0 = (size_t)i * n / WF_W, b1 = (size_t)(i + 1) * n / WF_W;
    uint8_t m = 0;
    uint32_t sum = 0;
    for (size_t b = b0; b < b1; b++) { if (bins[b] > m) m = bins[b]; sum += bins[b]; }
    // campuran puncak + rata-rata: sinyal sempit (CW) tetap terlihat, derau lebih halus
    raw[i] = (uint8_t)((3 * m + sum / (b1 - b0)) / 4);   // dominan puncak: detail tajam, derau tetap halus
  }
  for (int i = 0; i < WF_W; i++) {            // penghalusan horizontal ringan [1 2 1]
    int l = raw[i > 0 ? i - 1 : i], r = raw[i < WF_W - 1 ? i + 1 : i];
    px[i] = (uint8_t)((l + 6 * raw[i] + r) / 8);        // penghalusan horizontal sangat ringan
    hist[px[i] >> 2]++;
  }
  // derau = persentil 30 dari baris ini, dihaluskan antar baris
  int acc = 0, p30 = 0;
  for (int k = 0; k < 64; k++) { acc += hist[k]; if (acc >= WF_W / 4) { p30 = k * 4 + 2; break; } }
  floorDb = (lastLineAt == 0) ? p30 : floorDb * 0.8f + p30 * 0.2f;

  uint16_t prev = wfHead, h = (wfHead + 1) % WF_ROWS;
  bool blend = lastLineAt != 0;
  for (int i = 0; i < WF_W; i++) {
    // derau dipetakan ke biru gelap (bukan hitam), seperti waterfall SDR pada umumnya
    int v = (int)(WF_FLOOR_IDX + (px[i] - floorDb) * (63.0f - WF_FLOOR_IDX) / WF_RANGE_DB);
    v = v < 0 ? 0 : (v > 63 ? 63 : v);
    if (blend) v = (v * 3 + wfBuf[prev][i] + 2) / 4;       // pencampuran antarbaris ringan: lembut tapi tetap detail
    wfBuf[h][i] = (uint8_t)v;
  }
  wfHead = h;
  wfLines++;
  lastLineAt = millis();
  st.wfState = WF_ON;
}

static void onMsg(uint8_t op, const uint8_t* d, size_t len) {
  if (op != 2 || len < 3) return;
  if (!memcmp(d, "W/F", 3)) {
    if (len > 16) onLine(d + 16, len - 16);
  } else if (!memcmp(d, "MSG", 3)) {
    char buf[160];
    size_t m = len - 3 < sizeof(buf) - 1 ? len - 3 : sizeof(buf) - 1;
    memcpy(buf, d + 3, m);
    buf[m] = 0;
    if (strstr(buf, "too_busy") || strstr(buf, "badp=1") || strstr(buf, "down=1")) {
      Serial.printf("[wf] Kiwi menolak waterfall: %.100s\n", buf);
      st.wfState = WF_NA;
    }
  }
}

static void wfTask(void*) {
  uint32_t retryAt = 0, pausedUntil = 0, lastKeep = 0, lastSet = 0, openedAt = 0, sid = 0;
  uint16_t urBase = 0;
  uint32_t urWindow = 0;
  for (;;) {
    uint32_t now = millis();
    bool paused = (int32_t)(pausedUntil - now) > 0;
    bool want = st.wfEnable && st.panel == PANEL_WF && st.sndOk && !st.apMode && cfg.serverCount && !paused;

    if (!want) {
      if (ws.isOpen()) ws.close();
      st.wfState = !st.wfEnable ? WF_OFF : (paused ? WF_PAUSED : (st.wfState == WF_NA ? WF_NA : WF_OFF));
    } else if (!ws.isOpen()) {
      if ((int32_t)(now - retryAt) >= 0) {
        st.wfState = WF_CONNECTING;
        const KiwiServer& s = currentServer();
        sid = kiwiSessionId();
        char path[48], err[80], pw[100];
        snprintf(path, sizeof(path), "/kiwi/%lu/W/F", (unsigned long)sid);
        Serial.printf("[wf] menyambung ws://%s:%u%s\n", s.host, (unsigned)s.port, path);
        if (ws.open(s.host, s.port, path, onMsg, err, sizeof(err))) {
          kiwiAuthPass(pw, sizeof(pw));
          sendf("SET auth t=kiwi p=%s", pw);
          sendf("SERVER DE CLIENT %s W/F", KIWI_IDENT);
          sendf("SET send_dB=1");
          centerHz = 0;
          zoomNow = st.wfZoom;
          speedNow = st.wfSpeed;
          sendCenter(false);
          sendf("SET maxdb=0 mindb=-100");
          sendf("SET wf_speed=%d", speedNow);
          sendf("SET wf_comp=0");
          memset(wfBuf, 0, sizeof(wfBuf));
          lastLineAt = 0;
          openedAt = lastKeep = lastSet = millis();
          urBase = st.underruns;
          urWindow = millis();
        } else {
          Serial.printf("[wf] gagal membuka: %s\n", err);
          st.wfState = WF_NA;
          retryAt = millis() + 30000;
        }
      }
    } else {
      if (!ws.poll()) {
        Serial.printf("[wf] tertutup: %s\n", ws.closeReason());
        if (st.wfState != WF_NA) st.wfState = WF_CONNECTING;
        retryAt = millis() + 10000;
      } else {
        now = millis();
        if (sid != kiwiSessionId()) ws.close();                       // audio tersambung ulang: ikut buka ulang
        if (st.wfZoom != zoomNow) {                                   // zoom diganti dari web
          zoomNow = st.wfZoom;
          memset(wfBuf, 0, sizeof(wfBuf));
          sendCenter(false);
          lastSet = now;
        }
        if (st.wfSpeed != speedNow) { speedNow = st.wfSpeed; sendf("SET wf_speed=%d", speedNow); }
        if (st.freqHz != centerHz && now - lastSet > 150) { lastSet = now; sendCenter(true); }
        if (now - lastKeep >= 1000) { lastKeep = now; sendf("SET keepalive"); }
        if (lastLineAt == 0 && now - openedAt > 10000) {               // tidak ada data: kemungkinan dibatasi
          Serial.println("[wf] tidak ada data waterfall dari Kiwi");
          st.wfState = WF_NA;
          ws.close();
          retryAt = now + 60000;
        }
        // audio mulai sering putus -> jeda waterfall agar audio diprioritaskan
        if (now - urWindow > 60000) { urWindow = now; urBase = st.underruns; }
        if ((uint16_t)(st.underruns - urBase) >= WF_PAUSE_UNDERRUNS) {
          Serial.println("[wf] audio sering putus: waterfall dijeda");
          ws.close();
          pausedUntil = now + WF_PAUSE_MS;
          st.wfState = WF_PAUSED;
        }
      }
    }
    vTaskDelay(pdMS_TO_TICKS(ws.isOpen() ? 10 : 100));
  }
}

void wfInit() {
  memset(wfBuf, 0, sizeof(wfBuf));
  xTaskCreatePinnedToCore(wfTask, "wf", 6144, nullptr, 1, nullptr, 0);
}
#endif
