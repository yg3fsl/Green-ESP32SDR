#include "debug.h"
#include "state.h"
#include "settings.h"
#include <WiFi.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

// Paquete SND de Kiwi: 512 muestras a 12 kHz = 42,7 ms -> ~23,4 paquetes/s
#define PKT_MS          42.7f
#define GAP_EVENT_MS    200     // un retraso (sobre lo normal) mayor que esto se apunta como evento
#define GAP_NET_MS      150     // al cortarse el audio: sin datos desde hace mas que esto (sobre lo normal) = red

// ---------- estadisticas de la conexion actual ----------
static volatile uint32_t lastPktMs = 0;
static uint32_t pkts, bytes, droppedPk;
static uint32_t openMs, tcpMs, hsMs, connCount;
static uint32_t gapHist[6];
static uint32_t nomMs = 43;            // intervalo normal entre paquetes
static bool     isAdpcm = false;
static uint32_t gapMax, gapMaxAt;
static volatile int32_t driftP, driftM;
static volatile uint16_t bufMin = 0xFFFF;
static uint16_t bufMinPrev = 0xFFFF;
static uint32_t bufWinT;

// ---------- bucle principal ----------
static uint32_t lastLoop, loopMaxWin, loopMaxPrev, loopWinT, loopSlow, lastSlowAt, lastSlowDur;

// ---------- cortes ----------
static volatile uint32_t uSeq, uAt, uGap;
static uint32_t seenSeq;
static uint32_t underNet, underEsp, underBuf;
static int wifiMin = 0, wifiNow = 0;
static uint32_t wifiT;

// ---------- registro de eventos ----------
#define EV_N 14
static struct { uint32_t t; char txt[84]; } ev[EV_N];
static uint8_t evHead = 0, evCount = 0;

static void fmtClock(uint32_t ms, char* b, size_t n) {
  uint32_t s = ms / 1000;
  snprintf(b, n, "%lu:%02lu:%02lu", (unsigned long)(s / 3600), (unsigned long)((s / 60) % 60), (unsigned long)(s % 60));
}

void dbgEvent(const char* fmt, ...) {
  char txt[84];
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(txt, sizeof(txt), fmt, ap);
  va_end(ap);
  ev[evHead].t = millis();
  strlcpy(ev[evHead].txt, txt, sizeof(ev[evHead].txt));
  evHead = (evHead + 1) % EV_N;
  if (evCount < EV_N) evCount++;
  Serial.printf("[dbg] %s\n", txt);
}

// ---------- entradas ----------
void dbgReset() {
  pkts = bytes = 0;
  memset(gapHist, 0, sizeof(gapHist));
  gapMax = gapMaxAt = 0;
  lastPktMs = 0;
  driftP = driftM = 0;
  droppedPk = 0;
  openMs = millis();
  bufMin = 0xFFFF; bufMinPrev = 0xFFFF; bufWinT = openMs;
  connCount++;
}

void dbgConnected(uint32_t t, uint32_t h) { tcpMs = t; hsMs = h; }

void dbgPacket(size_t len, bool ad) {
  uint32_t now = millis();
  nomMs = ad ? 171 : 43;
  isAdpcm = ad;
  pkts++;
  bytes += len;
  if (lastPktMs) {
    uint32_t gap = now - lastPktMs;
    uint32_t ex = gap > nomMs ? gap - nomMs : 0;                  // retraso sobre lo normal
    int b = ex < 20 ? 0 : ex < 80 ? 1 : ex < 200 ? 2 : ex < 450 ? 3 : ex < 950 ? 4 : 5;
    gapHist[b]++;
    if (ex > gapMax) { gapMax = ex; gapMaxAt = now; }
    if (ex > GAP_EVENT_MS) {
      bool esp = lastSlowAt >= lastPktMs && lastSlowDur > 100;
      dbgEvent("TERLAMBAT %lu ms tanpa paket%s (buffer %u ms, WiFi %d dBm)", (unsigned long)ex,
               esp ? " [loop ESP32 lambat]" : "", (unsigned)st.bufMs, (int)WiFi.RSSI());
    }
  }
  lastPktMs = now;
}

void dbgDropped() { droppedPk++; }
void dbgDrift(int adj) { if (adj > 0) driftP++; else if (adj < 0) driftM++; }
void dbgBufSample(uint16_t ms) { if (ms < bufMin) bufMin = ms; }

void dbgUnderrun() {                       // tarea de audio: solo toma una foto; lo demas lo hace dbgPoll()
  uint32_t now = millis();
  uint32_t lp = lastPktMs;
  uGap = lp ? now - lp : 0x7FFFFFFF;
  uAt = now;
  uSeq = uSeq + 1;
}

void dbgLoopTick() {
  uint32_t now = millis();
  if (lastLoop) {
    uint32_t p = now - lastLoop;
    if (p > loopMaxWin) loopMaxWin = p;
    if (p > 100) {
      loopSlow++;
      lastSlowAt = now;
      lastSlowDur = p;
      if (p > 300) dbgEvent("LOOP LAMBAT: ESP32 butuh %lu ms untuk kembali melayani jaringan", (unsigned long)p);
    }
  }
  lastLoop = now;
  if (now - loopWinT > 60000) { loopMaxPrev = loopMaxWin; loopMaxWin = 0; loopWinT = now; }
}

void dbgLoopSkip() { lastLoop = millis(); }

void dbgPoll() {
  uint32_t now = millis();
  if (now - bufWinT > 10000) { bufMinPrev = bufMin; bufMin = 0xFFFF; bufWinT = now; }
  if (now - wifiT > 2000) {
    wifiT = now;
    wifiNow = WiFi.RSSI();
    if (wifiMin == 0 || wifiNow < wifiMin) wifiMin = wifiNow;
  }
  if (uSeq != seenSeq) {
    seenSeq = uSeq;
    uint32_t gap = uGap, at = uAt;
    if (gap == 0x7FFFFFFF) {
      dbgEvent("PUTUS: belum ada audio (koneksi baru dibuka)");
    } else if (gap > nomMs + GAP_NET_MS) {
      bool esp = lastSlowAt >= (at - gap) && lastSlowDur > 100;
      if (esp) { underEsp++; dbgEvent("PUTUS karena ESP32: loop lambat (%lu ms) -> jaringan tak dilayani %lu ms", (unsigned long)lastSlowDur, (unsigned long)gap); }
      else     { underNet++; dbgEvent("PUTUS karena JARINGAN: %lu ms tanpa paket, WiFi %d dBm", (unsigned long)gap, (int)WiFi.RSSI()); }
    } else {
      underBuf++;
      dbgEvent("PUTUS BUFFER/CLOCK: data datang (terakhir %lu ms lalu) tapi buffer kosong", (unsigned long)gap);
    }
  }
}

void dbgClearCounters() {
  underNet = underEsp = underBuf = 0;
  st.underruns = 0;
  memset(gapHist, 0, sizeof(gapHist));
  gapMax = 0;
  droppedPk = 0;
  driftP = driftM = 0;
  loopSlow = 0; loopMaxWin = loopMaxPrev = 0;
  wifiMin = 0;
  evCount = 0; evHead = 0;
  pkts = bytes = 0;
  openMs = millis();
}

// ---------- informe ----------
void dbgReport(String& out) {
  char b[200], clk[16];
  uint32_t now = millis();
  float secs = (now - openMs) / 1000.0f;

  fmtClock(now - openMs, clk, sizeof(clk));
  snprintf(b, sizeof(b), "Koneksi: %s  (jumlah koneksi sejak boot: %lu)\n", st.sndOk ? clk : "TIDAK TERHUBUNG", (unsigned long)connCount);
  out += b;
  snprintf(b, sizeof(b), "Perkiraan ping ke Kiwi: TCP %lu ms, handshake %lu ms\n", (unsigned long)tcpMs, (unsigned long)hsMs);
  out += b;
  float pps = secs > 1 ? pkts / secs : 0;
  float need = 1000.0f / nomMs;                                  // paquetes/s necesarios para ir en tiempo real
  float thr = secs > 1 ? bytes / secs / 1024.0f : 0;
  snprintf(b, sizeof(b), "Audio: %s. Paket: %lu (%.1f/dtk; real-time butuh %.1f/dtk)\n", isAdpcm ? "ADPCM terkompresi" : "PCM tanpa kompresi",
           (unsigned long)pkts, pps, need);
  out += b;
  snprintf(b, sizeof(b), "Data diterima: %.1f kB/dtk (%.0f %% dari kebutuhan)\n", thr, need > 0 ? pps / need * 100.0f : 0.0f);
  out += b;
  snprintf(b, sizeof(b), "Keterlambatan paket di atas normal (ms): <20: %lu | 20-80: %lu | 80-200: %lu | 200-450: %lu | 450-950: %lu | >950: %lu\n",
           (unsigned long)gapHist[0], (unsigned long)gapHist[1], (unsigned long)gapHist[2],
           (unsigned long)gapHist[3], (unsigned long)gapHist[4], (unsigned long)gapHist[5]);
  out += b;
  if (gapMax) {
    snprintf(b, sizeof(b), "Keterlambatan maks: %lu ms (%lu dtk lalu)\n", (unsigned long)gapMax, (unsigned long)((now - gapMaxAt) / 1000));
    out += b;
  }
  uint16_t bm = bufMin < bufMinPrev ? bufMin : bufMinPrev;
  snprintf(b, sizeof(b), "Buffer: %u ms (target %u ms, minimum 20 dtk terakhir: %u ms)\n", (unsigned)st.bufMs, (unsigned)st.bufTargetMs,
           bm == 0xFFFF ? 0u : (unsigned)bm);
  out += b;
  uint32_t total = underNet + underEsp + underBuf;
  snprintf(b, sizeof(b), "AUDIO PUTUS: %u  ->  jaringan %lu | ESP32 %lu | buffer/clock %lu\n", (unsigned)st.underruns,
           (unsigned long)underNet, (unsigned long)underEsp, (unsigned long)underBuf);
  out += b;
  snprintf(b, sizeof(b), "Paket dibuang (buffer penuh): %lu | koreksi clock: +%ld -%ld\n", (unsigned long)droppedPk, (long)driftP, (long)driftM);
  out += b;
  uint32_t lm = loopMaxWin > loopMaxPrev ? loopMaxWin : loopMaxPrev;
  snprintf(b, sizeof(b), "WiFi: %d dBm (terburuk %d) | loop ESP32: maks %lu ms, lambat >100 ms: %lu\n", wifiNow, wifiMin, (unsigned long)lm, (unsigned long)loopSlow);
  out += b;

  // veredicto
  out += "\nKesimpulan: ";
  bool slow = secs > 30 && pps < need * 0.9f;
  if (slow && !isAdpcm)
    out += "koneksi TIDAK mencapai real-time (audio yang diterima lebih sedikit dari yang diputar). Aktifkan 'Audio terkompresi ADPCM'.";
  else if (slow && isAdpcm)
    out += "dengan ADPCM pun tidak real-time: Kiwi atau internetnya lambat. Coba Kiwi lain.";
  else if (st.underruns == 0 && total == 0)  out += "tidak ada putus.";
  else if (underNet >= underEsp && underNet >= underBuf && underNet)
    out += "putus berasal dari JARINGAN (paket tidak tiba tepat waktu). Naikkan buffer minimum, dekatkan ESP32 ke router, atau coba Kiwi lain.";
  else if (underEsp >= underBuf && underEsp)
    out += "putus disebabkan ESP32 sendiri (loop lambat). Tutup halaman web saat mendengarkan.";
  else if (underBuf)
    out += "data datang tapi buffer kosong: naikkan buffer minimum atau aktifkan 'Buffer otomatis'.";
  else out += "putus tanpa klasifikasi.";
  out += "\n";

  out += "\nKejadian terakhir (terbaru di atas):\n";
  if (!evCount) out += "  (tidak ada)\n";
  for (int i = 0; i < evCount; i++) {
    int k = (evHead - 1 - i + EV_N) % EV_N;
    fmtClock(ev[k].t, clk, sizeof(clk));
    snprintf(b, sizeof(b), "  %s  %s\n", clk, ev[k].txt);
    out += b;
  }
}
