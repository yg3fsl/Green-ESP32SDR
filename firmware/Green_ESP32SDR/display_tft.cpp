// Green ESP32SDR - tampilan TFT 1.8" ST7735S (horizontal 160x128), tema oranye / hijau fosfor
// Digambar ke sprite 8-bit berpalet (20 KB) lalu dikirim sekaligus: tanpa kedip, ganti tema = ganti palet.
// Sumber asli: ESPica32 | Diedit oleh: Haikal YG3FSL
#include "config.h"
#if USE_TFT
#define LGFX_USE_V1
#include <LovyanGFX.hpp>
#include <math.h>
#include <time.h>
#include "display.h"
#include "state.h"
#include "settings.h"
#include "logo.h"
#include "kiwiwf.h"

// ---------------- panel ----------------
class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ST7735S _panel;
  lgfx::Bus_SPI       _bus;
  lgfx::Light_PWM     _light;
public:
  LGFX() {
    {
      auto c = _bus.config();
      c.spi_host   = SPI2_HOST;
      c.spi_mode   = 0;
      c.freq_write = TFT_SPI_HZ;
      c.freq_read  = 16000000;
      c.spi_3wire  = true;
      c.use_lock   = true;
      c.dma_channel = SPI_DMA_CH_AUTO;
      c.pin_sclk = PIN_TFT_SCL;
      c.pin_mosi = PIN_TFT_SDA;
      c.pin_miso = -1;
      c.pin_dc   = PIN_TFT_DC;
      _bus.config(c);
      _panel.setBus(&_bus);
    }
    {
      auto c = _panel.config();
      c.pin_cs  = PIN_TFT_CS;
      c.pin_rst = PIN_TFT_RES;
      c.pin_busy = -1;
      c.memory_width  = 128;
      c.memory_height = 160;
      c.panel_width   = 128;
      c.panel_height  = 160;
      c.offset_x = 0;
      c.offset_y = 0;
      c.offset_rotation = 0;
      c.readable = false;
      c.invert = TFT_INVERT;
      c.rgb_order = true;
      c.dlen_16bit = false;
      c.bus_shared = false;
      _panel.config(c);
    }
    {
      auto c = _light.config();
      c.pin_bl = PIN_TFT_BLK;
      c.invert = false;
      c.freq = 12000;
      c.pwm_channel = 7;
      _light.config(c);
      _panel.setLight(&_light);
    }
    setPanel(&_panel);
  }
  // Kalibrasi saat berjalan (dari web). Berlaku setelah setRotation() berikutnya.
  // Tipe panel: 0 = A (memori 128x160, offset 0), 1 = B (132x162, offset 2/1), 2 = C (132x162, offset 0)
  void calibrate(bool swapRB, uint8_t type) {
    auto c = _panel.config();
    c.memory_width  = type == 0 ? 128 : 132;
    c.memory_height = type == 0 ? 160 : 162;
    c.offset_x = type == 1 ? 2 : 0;
    c.offset_y = type == 1 ? 1 : 0;
    c.rgb_order = swapRB;          // LovyanGFX: true = bit RGB, false = bit BGR pada MADCTL
    _panel.config(c);
  }
};

static LGFX tft;
static LGFX_Sprite spr(&tft);
static bool sprOk = false;

static const int W = 160, H = 128;

// ---------------- palet ----------------
// 0 hitam, 1 utama, 2 terang, 3 sedang, 4 redup, 5 segmen mati, 6 zona +dB, 7 bar mati
// 16..32 gradasi logo, 64..127 gradasi waterfall (64 tingkat)
enum { C_BG = 0, C_MAIN, C_HI, C_MID, C_DIM, C_GHOST, C_RED, C_OFF, C_LOGO = 16, C_WF = 64 };

struct Rgb { uint8_t r, g, b; };
struct Theme { Rgb main, hi, mid, dim, ghost, red, off; };
static const Theme THEMES[THEME_COUNT] = {
  // oranye fosfor
  {{255, 110, 0}, {255, 150, 30}, {200, 70, 0}, {64, 22, 0}, {14, 5, 0}, {255, 10, 50}, {34, 11, 0}},
  // hijau fosfor
  {{60, 255, 90}, {170, 255, 170}, {30, 150, 50}, {9, 42, 14}, {3, 11, 4}, {255, 40, 50}, {6, 26, 9}},
};
static uint8_t themeNow = 255;

static void setPal(int i, Rgb c) { spr.setPaletteColor(i, c.r, c.g, c.b); }

static void applyTheme(uint8_t t) {
  const Theme& T = THEMES[t % THEME_COUNT];
  setPal(C_BG, {0, 0, 0});
  setPal(C_MAIN, T.main); setPal(C_HI, T.hi); setPal(C_MID, T.mid); setPal(C_DIM, T.dim);
  setPal(C_GHOST, T.ghost); setPal(C_RED, T.red); setPal(C_OFF, T.off);
  for (int y = 0; y < 17; y++) {                       // logo: atas terang, bawah lebih gelap
    float f = 1.0f - y / 17.0f * 0.45f;
    setPal(C_LOGO + y, {(uint8_t)(T.hi.r * f), (uint8_t)(T.hi.g * f), (uint8_t)(T.hi.b * f)});
  }
  // waterfall: skala warna standar SDR (sama di semua tema) agar kekuatan sinyal mudah dikenali:
  // derau biru gelap -> biru -> cyan -> hijau -> kuning -> oranye -> merah -> putih (sangat kuat)
  static const struct { float f; Rgb c; } WFC[] = {
    {0.00f, {0, 0, 0}},     {0.12f, {0, 2, 30}},    {0.25f, {0, 20, 115}},  {0.38f, {0, 105, 215}},
    {0.50f, {0, 200, 200}}, {0.62f, {40, 220, 60}}, {0.74f, {230, 230, 0}}, {0.85f, {255, 130, 0}},
    {0.94f, {255, 30, 20}}, {1.00f, {255, 220, 220}}};
  const int NW = sizeof(WFC) / sizeof(WFC[0]);
  for (int i = 0; i < 64; i++) {
    float f = i / 63.0f;
    int k = 0;
    while (k < NW - 2 && f > WFC[k + 1].f) k++;
    float u = (f - WFC[k].f) / (WFC[k + 1].f - WFC[k].f);
    u = u * u * (3 - 2 * u);                            // transisi warna halus
    const Rgb &a = WFC[k].c, &b = WFC[k + 1].c;
    setPal(C_WF + i, {(uint8_t)(a.r + (b.r - a.r) * u), (uint8_t)(a.g + (b.g - a.g) * u), (uint8_t)(a.b + (b.b - a.b) * u)});
  }
  themeNow = t;
}

// ---------------- primitif ----------------
static inline void box(int x, int y, int w, int h, uint8_t c) { if (w > 0 && h > 0) spr.fillRect(x, y, w, h, c); }
static inline void frame(int x, int y, int w, int h, uint8_t c) { spr.drawRect(x, y, w, h, c); }
static inline void hline(int x, int y, int w, uint8_t c) { if (w > 0) spr.drawFastHLine(x, y, w, c); }
static inline void vline(int x, int y, int h, uint8_t c) { if (h > 0) spr.drawFastVLine(x, y, h, c); }
static inline void px(int x, int y, uint8_t c) { spr.drawPixel(x, y, c); }
static void rbox(int x, int y, int w, int h, uint8_t c) { box(x + 1, y, w - 2, h, c); box(x, y + 1, w, h - 2, c); }

static int tw(const char* s, int size = 1) { return (int)strlen(s) * 6 * size; }
static int text(int x, int y, const char* s, uint8_t c, int size = 1) {       // y = atas teks
  spr.setTextSize(size);
  spr.setTextColor(c);
  spr.drawString(s, x, y);
  return tw(s, size);
}
static void ctext(int y, const char* s, uint8_t c, int size = 1) { text((W - tw(s, size)) / 2, y, s, c, size); }

// angka mini 3x5
struct TinyGlyph { char c; uint16_t bits; };
static const TinyGlyph TINY[] = {
  {'0', 0x7b6f}, {'1', 0x749a}, {'2', 0x73e7}, {'3', 0x79a7}, {'4', 0x49ed},
  {'5', 0x79cf}, {'6', 0x7bcf}, {'7', 0x24a7}, {'8', 0x7bef}, {'9', 0x79ef},
  {'+', 0x05d0}, {'S', 0x79cf}, {'-', 0x01c0},
};
static void tiny(int x, int y, const char* s, uint8_t c) {
  for (; *s; s++, x += 4) {
    uint16_t b = 0;
    for (const TinyGlyph& g : TINY) if (g.c == *s) { b = g.bits; break; }
    for (int r = 0; r < 5; r++)
      for (int k = 0; k < 3; k++)
        if (b & (1 << (r * 3 + k))) px(x + k, y + r, c);
  }
}
static int tinyW(const char* s) { return (int)strlen(s) * 4 - 1; }

// segmen 7-seg berujung runcing (heksagon) seperti layar LCD radio
static inline bool segEdge(int i, int t) { return abs(2 * i - (t - 1)) > 1; }   // baris/kolom tepi = lebih pendek
static void segH(int x, int y, int w, int t, uint8_t c) {
  for (int i = 0; i < t; i++) { int in = segEdge(i, t) ? 3 : 2; hline(x + in, y + i, w - 2 * in, c); }
}
static void segV(int x, int y, int h, int t, uint8_t c) {
  for (int i = 0; i < t; i++) { if (segEdge(i, t)) vline(x + i, y + 1, h - 2, c); else vline(x + i, y, h, c); }
}
static void seg7(int x, int y, char ch, uint8_t c, int w = 14, int h = 28, int t = 3) {
  static const char* const SEG[10] = {"abcdef", "bc", "abged", "abgcd", "fgbc", "afgcd", "afgedc", "abc", "abcdefg", "abcdfg"};
  if (ch < '0' || ch > '9') return;
  const char* on = SEG[ch - '0'];
  int m = h / 2;
  if (strchr(on, 'a')) segH(x, y, w, t, c);
  if (strchr(on, 'g')) segH(x, y + m - (t + 1) / 2, w, t, c);
  if (strchr(on, 'd')) segH(x, y + h - t, w, t, c);
  if (strchr(on, 'f')) segV(x, y + 2, m - 2, t, c);
  if (strchr(on, 'b')) segV(x + w - t, y + 2, m - 2, t, c);
  if (strchr(on, 'e')) segV(x, y + m + 1, h - m - 3, t, c);
  if (strchr(on, 'c')) segV(x + w - t, y + m + 1, h - m - 3, t, c);
}

static float ease(float t) { if (t < 0) return 0; if (t > 1) return 1; return t * t * (3 - 2 * t); }
static bool logoPixel(int x, int y) {
  const int bpr = (LOGO_W + 7) / 8;
  return (pgm_read_byte(&LOGO_BITS[y * bpr + (x >> 3)]) >> (x & 7)) & 1;
}

static uint32_t rngState = 1;
static void rngSeed(uint32_t s) { rngState = s * 2654435761u + 12345u; }
static uint32_t rng() { rngState = rngState * 1664525u + 1013904223u; return rngState >> 8; }
static int rngRange(int lo, int hi) { return lo + (int)(rng() % (uint32_t)(hi - lo + 1)); }

// ====================== booting ======================
static uint8_t spec[80];
static void bootInitSpectrum() {
  rngSeed(5);
  for (int i = 0; i < 80; i++) {
    int h = rngRange(3, 12);
    const int pk[3][2] = {{24, 40}, {46, 26}, {61, 18}};
    for (auto& p : pk) { int v = p[1] - abs(i - p[0]) * 7; if (v > 0) h += v; }
    spec[i] = h > 70 ? 70 : h;
  }
}

static void drawLogo(int x, int y, int half, bool glitch) {
  for (int r = 0; r < LOGO_H; r++) {
    if (half >= 0 && abs(r - 8) > half) continue;
    int dx = (glitch && (rng() % 100) < 35) ? rngRange(-4, 4) : 0;
    for (int k = 0; k < LOGO_W; k++) if (logoPixel(k, r)) px(x + k + dx, y + r, C_LOGO + r);
  }
}

static void drawBoot(uint32_t ms) {
  rngSeed(1000 + ms / 50);
  const int lx = (W - LOGO_W) / 2, ly = 44;
  if (ms < 1000) {                                     // fase 1: sapuan spektrum 0-30 MHz
    int sx = (int)(ease(ms / 900.0f) * W);
    for (int i = 0; i < 80; i++) {
      int x = i * 2;
      if (x > sx) break;
      int hh = spec[i] + rngRange(-1, 1);
      if (hh > 70) hh = 70;
      if (hh < 1) hh = 1;
      vline(x, H - hh, hh, hh > 30 ? C_HI : (hh > 14 ? C_MAIN : C_MID));
    }
    vline(sx > W - 1 ? W - 1 : sx, 16, H - 16, C_HI);
    text(0, 2, "SCAN", C_MAIN);
    char b[12];
    snprintf(b, sizeof(b), "%4.1f MHz", sx / (float)W * 30.0f);
    text(W - tw(b), 2, b, C_HI);
    hline(0, 12, W, C_DIM);
    if ((ms / 150) % 2) box(30, 3, 5, 5, C_RED);
  } else if (ms < 1800) {                              // fase 2: spektrum turun, logo muncul (glitch)
    float k = ease((ms - 1000) / 600.0f);
    for (int i = 0; i < 80; i++) {
      int hh = (int)(spec[i] * (1 - k) + 5 * k);
      if (hh < 1) hh = 1;
      vline(i * 2, H - hh, hh, C_MID);
    }
    float rev = ease(((int)ms - 1150) / 500.0f);
    drawLogo(lx, ly, (int)(rev * 10), rev < 0.9f);
  } else {                                             // fase 3: logo + gelombang + kredit
    uint32_t t3 = ms - 1800;
    drawLogo(lx, ly, -1, false);
    float amp = 6.0f * ease(t3 / 400.0f), ph = t3 / 90.0f;
    int prev = -1;
    for (int x = 6; x < W - 6; x++) {
      int y = (int)lroundf(80 + amp * sinf(x / 7.0f - ph) * sinf((x - 6) / (float)(W - 12) * (float)M_PI));
      if (prev >= 0) { int a = min(prev, y), b = max(prev, y); vline(x, a, b - a + 1, C_MAIN); }
      prev = y;
    }
    static const char l1[] = "by " FW_EDITOR;
    char b[40];
    int n = (int)((sizeof(l1) - 1) * ease(t3 / 700.0f));
    memcpy(b, l1, n);
    b[n] = 0;
    if (n < (int)sizeof(l1) - 1 && (t3 / 100) % 2) strcat(b, "_");
    text((W - tw(l1)) / 2, 96, b, C_MAIN);
    if (t3 > 600) ctext(107, FW_SOURCE " . v" FW_VERSION, C_MID);
    frame(10, 120, W - 20, 5, C_DIM);
    box(11, 121, (int)((W - 22) * ease(t3 / 1200.0f)), 3, C_MAIN);
  }
}

// ====================== layar WiFi / setup / info ======================
static void headerBar(const char* t, uint8_t c) {
  rbox(0, 0, W, 13, c);
  ctext(3, t, C_BG);
}

static void drawWifiConnect(uint32_t ms) {
  headerBar("MENGHUBUNGKAN WIFI", C_MAIN);
  const int cx = 80, cy = 68;
  int k = (ms / 250) % 4;
  box(cx - 2, cy - 2, 5, 5, C_MAIN);
  for (int r = 1; r <= 3; r++) {                       // busur sinyal menyala bergantian
    uint8_t c = r <= k ? C_MAIN : C_DIM;
    int rr = r * 9;
    for (int a = -45; a <= 45; a += 2) {
      float s = sinf(a * (float)M_PI / 180), co = cosf(a * (float)M_PI / 180);
      for (int th = 0; th < 3; th++) px(cx + (int)lroundf((rr - th) * s), cy - (int)lroundf((rr - th) * co), c);
    }
  }
  char b[40];
  strlcpy(b, cfg.wifiSsid, sizeof(b));
  if (tw(b, 2) > W) { b[13] = 0; ctext(82, b, C_HI, 1); }
  else ctext(82, b, C_HI, 2);
  snprintf(b, sizeof(b), "percobaan %us / %us", (unsigned)st.wifiSecs, (unsigned)(WIFI_CONNECT_TIMEOUT_MS / 1000));
  ctext(104, b, C_MID);
  frame(10, 117, W - 20, 6, C_DIM);
  box(11, 118, (int)((W - 22) * fminf(1.0f, st.wifiSecs * 1000.0f / WIFI_CONNECT_TIMEOUT_MS)), 4, C_MAIN);
}

static void drawWifiFail() {
  headerBar("WIFI GAGAL", C_RED);
  const int cx = 80, cy = 46;
  spr.drawTriangle(cx, cy - 24, cx - 26, cy + 18, cx + 26, cy + 18, C_RED);
  box(cx - 1, cy - 10, 3, 16, C_RED);
  box(cx - 1, cy + 10, 3, 3, C_RED);
  const char* r = st.wifiFail[0] ? st.wifiFail : "Tidak diketahui";
  ctext(72, r, C_HI);
  char b[40];
  snprintf(b, sizeof(b), "SSID: %s", cfg.wifiSsid);
  b[26] = 0;
  ctext(86, b, C_MID);
  hline(0, 98, W, C_DIM);
  ctext(103, st.apMode ? "Mode setup aktif" : "Buka mode setup...", C_MAIN);
  ctext(115, "WiFi: " PORTAL_SSID, C_MID);
}

static void drawSetup() {
  headerBar("MODE SETUP", C_MAIN);
  text(4, 20, "1. Sambungkan HP ke WiFi:", C_MID);
  ctext(33, PORTAL_SSID, C_HI, 1);
  text(4, 47, "   password: " PORTAL_PASS, C_MAIN);
  hline(0, 60, W, C_DIM);
  text(4, 66, "2. Buka di browser:", C_MID);
  ctext(80, "192.168.4.1", C_HI, 2);
  hline(0, 100, W, C_DIM);
  ctext(106, "Pindai & pilih WiFi rumah", C_MID);
  ctext(117, "lalu tekan Sambungkan", C_MID);
}

static void drawInfo() {
  headerBar("ALAMAT WEB", C_MAIN);
  ctext(28, "Buka di browser:", C_MID);
  if (tw(st.ip, 2) <= W) ctext(46, st.ip, C_HI, 2); else ctext(50, st.ip, C_HI, 1);
  ctext(74, "atau", C_MID);
  ctext(88, "http://" MDNS_NAME ".local", C_MAIN);
  ctext(112, FW_NAME " v" FW_VERSION, C_DIM);
}

// ====================== layar utama ======================
static const int X0 = 6, X9 = 92, XE = 156;                // S0, S9, +60 dB pada skala
static float dbmToXf(float d) {
  float x = (d <= -73.0f) ? X0 + (d + 127.0f) / 54.0f * (X9 - X0) : X9 + fminf(60.0f, d + 73.0f) / 60.0f * (XE - X9);
  return x < X0 ? X0 : x;
}
static int dbmToXr(float d) { return (int)lroundf(dbmToXf(d)); }

static void sText(char* b, size_t cap, float d) {
  if (d <= -73.0f) { int s = (int)floorf((d + 127.0f) / 6.0f); snprintf(b, cap, "S%d", s < 0 ? 0 : s); return; }
  int k = (int)lroundf((d + 73.0f) / 10.0f) * 10;
  if (k <= 0) snprintf(b, cap, "S9"); else snprintf(b, cap, "S9+%d", k);
}

// nama band berdasarkan batas band (kHz)
static const char* bandName() {
  static const struct { uint32_t lo, hi; const char* n; } E[] = {
    {1800, 2000, "160m"}, {3500, 4000, "80m"}, {7000, 7300, "40m"}, {9995, 10005, "WWV"}, {10100, 10150, "30m"},
    {14000, 14350, "20m"}, {18068, 18168, "17m"}, {21000, 21450, "15m"}, {24890, 24990, "12m"},
    {26500, 27999, "11m"}, {28000, 29700, "10m"}};
  uint32_t k = st.freqHz / 1000;
  for (auto& e : E) if (k >= e.lo && k <= e.hi) return e.n;
  return "";
}

static float peakDbm = -127.0f;
static void updatePeak() {
  static uint32_t peakT = 0;
  uint32_t now = millis();
  float d = st.rssiDbm;
  if (!st.sndOk) { peakDbm = -127.0f; return; }
  if (d >= peakDbm) { peakDbm = d; peakT = now; }
  else if (now - peakT > 1000) { peakDbm -= 0.6f; if (peakDbm < d) peakDbm = d; }
}

static bool utcNow(struct tm* t) {
  time_t now = time(nullptr);
  if (now < 1700000000) return false;                 // NTP belum tersinkron
  gmtime_r(&now, t);
  return true;
}

static const char* statusText() {
  if (st.status[0])         return st.status;
  if (!st.wifiOk)           return "WiFi terputus";
  if (cfg.serverCount == 0) return "Tambah Kiwi di web";
  return "Menyambung Kiwi...";
}

static void stepLabel(char* b, size_t cap) {
  uint32_t s = STEPS[st.stepIdx];
  if (s >= 1000) snprintf(b, cap, "%luk", (unsigned long)(s / 1000)); else snprintf(b, cap, "%lu", (unsigned long)s);
}

static void topBar(bool ok) {
  rbox(0, 0, 17, 11, ok ? C_MAIN : C_MID);
  text(2, 2, ok ? "RX" : "--", C_BG);
  char sl[8], vl[8];
  stepLabel(sl, sizeof(sl));
  snprintf(vl, sizeof(vl), "V%d", (int)st.volume);
  struct { int x; const char* t; int w; uint8_t f; } fld[3] = {
    {20, MODES[st.mode].name, 22, F_MODE}, {45, sl, 22, F_STEP}, {70, st.muted ? "MUTE" : vl, 26, F_VOL}};
  for (auto& f : fld) {
    int tx = f.x + (f.w - tw(f.t)) / 2;
    bool foc = st.focus == f.f;
    if (f.f == F_VOL && st.muted) { rbox(f.x, 0, f.w, 11, C_RED); text(tx, 2, f.t, C_BG); continue; }
    if (foc) { rbox(f.x, 0, f.w, 11, C_MAIN); text(tx, 2, f.t, C_BG); }
    else     { frame(f.x, 0, f.w, 11, C_DIM); text(tx, 2, f.t, C_MAIN); }
  }
  if (st.panel == PANEL_WF) {
    uint8_t s = st.wfState;
    if (s == WF_ON) text(100, 2, "WF", C_MAIN);
    else if (s == WF_CONNECTING || s == WF_PAUSED) { if ((millis() / 500) % 2) text(100, 2, "WF", C_MID); }
  }
  if (ok) spr.fillCircle(130, 5, 3, C_MAIN); else spr.drawCircle(130, 5, 3, C_MID);
  int r = st.wifiRssi, bars = !st.wifiOk ? 0 : r > -55 ? 4 : r > -65 ? 3 : r > -75 ? 2 : r > -85 ? 1 : 0;
  for (int i = 0; i < 4; i++) { int h = 3 + i * 2; box(144 + i * 4, 9 - h, 3, h, i < bars ? C_MAIN : C_DIM); }
  hline(0, 13, W, C_DIM);
}

static void freqArea(bool ok) {
  uint32_t hz = st.freqHz;
  char big[16], sm[8];
  snprintf(big, sizeof(big), "%2lu.%03lu", (unsigned long)(hz / 1000000UL), (unsigned long)((hz % 1000000UL) / 1000UL));
  snprintf(sm, sizeof(sm), "%02lu", (unsigned long)((hz % 1000UL) / 10UL));
  int x = 1, y = 15;
  for (const char* p = big; *p; p++) {
    if (*p == '.') { box(x + 1, y + 25, 3, 3, C_HI); x += 6; continue; }
    seg7(x, y, '8', C_GHOST);
    if (*p != ' ') seg7(x, y, *p, C_HI);
    x += 16;
  }
  x += 1; box(x, y + 26, 2, 2, C_HI); x += 4;
  for (const char* p = sm; *p; p++) { seg7(x, y + 14, '8', C_GHOST, 8, 14, 2); seg7(x, y + 14, *p, C_HI, 8, 14, 2); x += 10; }
  text(91, 17, "MHz", C_MID);
  vline(117, 15, 28, C_DIM);
  const char* bn = bandName();
  char b[8];
  strlcpy(b, bn, sizeof(b));
  b[6] = 0;
  if (char* sp = strchr(b, ' ')) *sp = 0;               // "11m AM" -> "11m"
  text(121, 16, b[0] ? b : "---", C_HI);
  if (st.focus == F_FREQ) hline(121, 25, b[0] ? tw(b) : 18, C_MAIN);
  if (ok) {
    char sv[12], dv[12];
    sText(sv, sizeof(sv), st.rssiDbm);
    sv[6] = 0;
    text(121, 28, sv, C_HI);
    snprintf(dv, sizeof(dv), "%ddBm", (int)lroundf(st.rssiDbm));
    text(121, 37, dv, C_MID);
  } else {
    text(121, 32, "--", C_MID);
  }
  hline(0, 45, W, C_DIM);
}

static void sMeter(bool ok) {
  const int y = 48;
  tiny(0, y, "S", C_MID);
  static const char* const l1[5] = {"1", "3", "5", "7", "9"};
  for (int i = 0; i < 5; i++) { int su = 1 + i * 2; tiny(dbmToXr(-127.0f + su * 6) - 1, y, l1[i], su == 9 ? C_MAIN : C_MID); }
  static const char* const l2[3] = {"+20", "+40", "+60"};
  for (int i = 0; i < 3; i++) {
    int w = tinyW(l2[i]), x = dbmToXr(-73.0f + 20 * (i + 1)) - w / 2;
    if (x > W - 1 - w) x = W - 1 - w;
    tiny(x, y, l2[i], C_RED);
  }
  hline(X0, y + 9, X9 - X0, C_MID);
  hline(X9, y + 9, XE - X9 + 1, C_RED);
  for (int s = 0; s <= 9; s++) { int x = dbmToXr(-127.0f + s * 6); vline(x, (s % 2) ? y + 6 : y + 7, (s % 2) ? 3 : 2, C_MID); }
  for (int db = 10; db <= 60; db += 10) { int x = dbmToXr(-73.0f + db); vline(x, (db % 20 == 0) ? y + 6 : y + 7, (db % 20 == 0) ? 3 : 2, C_RED); }
  float xe = ok ? dbmToXf(st.rssiDbm) : X0;
  for (int x = X0; x + 2 <= XE; x += 3) {
    bool lit = x + 2 <= xe;
    box(x, y + 11, 2, 7, lit ? (x < X9 ? C_MAIN : C_RED) : C_OFF);
  }
  if (ok) vline(dbmToXr(peakDbm), y + 10, 9, C_HI);
}

// ---- panel bawah: waterfall ----
static void panelWaterfall() {
  const int wy = 69, top = wy + 15, rows = 117 - top;
  hline(0, wy, W, C_DIM);
  float pxk = WF_W / wfSpanKhz;                         // piksel per kHz
  // skala otomatis: pilih jarak label (kHz) terkecil yang masih >= 20 piksel
  static const uint8_t MAJ[] = {1, 2, 5, 10, 20, 50, 100}, MIN_[] = {1, 1, 1, 2, 5, 10, 20};
  int si = 0;
  while (si < 6 && MAJ[si] * pxk < 20) si++;
  int major = MAJ[si], minor = MIN_[si];
  int kmax = (int)(wfSpanKhz / 2) + 1;
  for (int k = -kmax; k <= kmax; k += 1) {
    if (k % minor) continue;
    int x = 80 + (int)lroundf(k * pxk);
    if (x < 0 || x >= W) continue;
    vline(x, wy + 1, (k % major == 0) ? 4 : 2, k == 0 ? C_HI : C_MID);
    if (major == 1) { int xh = 80 + (int)lroundf((k + 0.5f) * pxk); if (xh >= 0 && xh < W) px(xh, wy + 1, C_DIM); }
  }
  for (int k = major; k <= kmax; k += major) {
    for (int sg = -1; sg <= 1; sg += 2) {
      int x = 80 + (int)lroundf(sg * k * pxk);
      char b[16];
      snprintf(b, sizeof(b), "%+d", sg * k);
      int w = tinyW(b);
      if (x - w / 2 < 0 || x + w / 2 >= W) continue;
      tiny(x - w / 2, wy + 6, b, C_MID);
    }
  }
  tiny(79, wy + 6, "0", C_HI);
  const ModeDef& m = MODES[st.mode];                    // passband sesuai mode
  int x0 = 80 + (int)lroundf(m.lo / 1000.0f * pxk), x1 = 80 + (int)lroundf(m.hi / 1000.0f * pxk);
  if (x1 - x0 < 2) { if (m.hi <= 0) x0 = x1 - 2; else x1 = x0 + 2; }   // zoom lebar: passband tetap terlihat
  box(x0, wy + 12, x1 - x0, 2, C_MAIN);

  uint8_t s = st.wfState;
  if (s == WF_ON || wfLines > 0) {
    uint16_t h = wfHead;
    for (int r = 0; r < rows; r++) {
      const uint8_t* row = wfBuf[(h + WF_ROWS - r) % WF_ROWS];
      for (int x = 0; x < W; x++) px(x, top + r, C_WF + row[x]);
    }
    for (int y = top; y < 117; y += 2) px(80, y, C_HI);
  }
  if (s != WF_ON) {
    const char* t = s == WF_CONNECTING ? "Menyambung waterfall..." : s == WF_PAUSED ? "WF dijeda: audio putus"
                  : s == WF_NA ? "WF tidak tersedia" : "Waterfall mati";
    int w = tw(t) + 8;
    box((W - w) / 2, top + 10, w, 12, C_BG);
    frame((W - w) / 2, top + 10, w, 12, C_DIM);
    ctext(top + 12, t, C_MID);
  }
}

// ====================== tampilan FULL (tanpa waterfall): dial besar + S-meter besar ======================
static const int GX0 = 8, GX9 = 84, GXE = 152;            // skala S-meter besar
static float gX(float d) {
  float x = (d <= -73.0f) ? GX0 + (d + 127.0f) / 54.0f * (GX9 - GX0) : GX9 + fminf(60.0f, d + 73.0f) / 60.0f * (GXE - GX9);
  return x < GX0 ? GX0 : x;
}
static int gXr(float d) { return (int)lroundf(gX(d)); }

static void bigFreq() {
  uint32_t hz = st.freqHz;
  char big[16], sm[8];
  snprintf(big, sizeof(big), "%2lu.%03lu", (unsigned long)(hz / 1000000UL), (unsigned long)((hz % 1000000UL) / 1000UL));
  snprintf(sm, sizeof(sm), "%02lu", (unsigned long)((hz % 1000UL) / 10UL));
  const int y = 15;
  int x = 2;
  for (const char* p = big; *p; p++) {
    if (*p == '.') { box(x + 1, y + 38, 4, 4, C_HI); x += 7; continue; }
    seg7(x, y, '8', C_GHOST, 20, 42, 4);
    if (*p != ' ') seg7(x, y, *p, C_HI, 20, 42, 4);
    x += 23;
  }
  x += 1;
  box(x, y + 39, 3, 3, C_HI);
  x += 5;
  text(x + 1, y + 2, "MHz", C_MID);
  for (const char* p = sm; *p; p++) { seg7(x, y + 22, '8', C_GHOST, 12, 20, 3); seg7(x, y + 22, *p, C_HI, 12, 20, 3); x += 14; }
  if (st.focus == F_FREQ) hline(x - 27, y + 14, 25, C_MAIN);   // garis kecil = encoder sedang tuning
}

static void infoRow() {
  const int y = 61;
  hline(0, 58, W, C_DIM);
  const char* bn = bandName();
  int x = text(0, y, bn[0] ? bn : "---", C_HI) + 8;
  x += text(x, y, MODES[st.mode].name, C_MAIN) + 8;
  const ModeDef& m = MODES[st.mode];
  char b[16];
  snprintf(b, sizeof(b), "BW %.1fk", (m.hi - m.lo) / 1000.0f);
  text(x, y, b, C_MID);
  if (st.muted) text(W - tw("MUTE"), y, "MUTE", C_RED);
}

static void bigMeter(bool ok) {
  const int ly = 71, by = 86, bh = 13;
  // label skala (font normal agar mudah dibaca)
  static const int su[5] = {1, 3, 5, 7, 9};
  for (int i = 0; i < 5; i++) {
    char b[2] = {(char)('0' + su[i]), 0};
    text(gXr(-127.0f + su[i] * 6) - 2, ly, b, su[i] == 9 ? C_HI : C_MID);
  }
  text(0, ly, "S", C_MID);
  static const char* const l2[3] = {"+20", "+40", "+60"};
  for (int i = 0; i < 3; i++) {
    int x = gXr(-73.0f + 20 * (i + 1)) - tw(l2[i]) / 2;
    if (x > W - tw(l2[i])) x = W - tw(l2[i]);
    text(x, ly, l2[i], C_RED);
  }
  // garis skala + tick
  hline(GX0, by - 3, GX9 - GX0, C_MID);
  box(GX9, by - 4, GXE - GX9 + 1, 2, C_RED);
  for (int s = 0; s <= 9; s++) { int x = gXr(-127.0f + s * 6); vline(x, (s % 2) ? by - 7 : by - 5, (s % 2) ? 4 : 2, C_MID); }
  for (int db = 10; db <= 60; db += 10) { int x = gXr(-73.0f + db); vline(x, (db % 20 == 0) ? by - 8 : by - 6, (db % 20 == 0) ? 4 : 2, C_RED); }
  // bar tersegmen tebal
  float xe = ok ? gX(st.rssiDbm) : GX0;
  for (int x = GX0; x + 3 <= GXE + 1; x += 4) {
    bool lit = x + 3 <= xe;
    box(x, by, 3, bh, lit ? (x < GX9 ? C_MAIN : C_RED) : C_OFF);
  }
  if (ok) { int xp = gXr(peakDbm); vline(xp, by - 1, bh + 2, C_HI); vline(xp + 1, by - 1, bh + 2, C_HI); }
}

static void bigReadout(bool ok) {
  const int y = 102;
  if (!ok) { ctext(y + 4, statusText(), C_MID); return; }
  char sv[12], dv[12];
  sText(sv, sizeof(sv), st.rssiDbm);
  text(0, y, sv, strchr(sv, '+') ? C_RED : C_HI, 2);
  snprintf(dv, sizeof(dv), "%d", (int)lroundf(st.rssiDbm));
  int xr = W - tw("dBm");
  text(xr, y + 7, "dBm", C_MID);
  text(xr - tw(dv, 2) - 2, y, dv, C_HI, 2);
}

static void drawFull(bool ok) {
  bigFreq();
  infoRow();
  bigMeter(ok);
  bigReadout(ok);
}

// ---- bilah bawah ----
static void selector(const char* lab, const char* val) {
  int w = tw(lab) + 6;
  rbox(0, 118, w, 10, C_MAIN);
  text(3, 119, lab, C_BG);
  spr.fillTriangle(w + 3, 123, w + 7, 119, w + 7, 127, C_MAIN);
  spr.fillTriangle(W - 1, 123, W - 5, 119, W - 5, 127, C_MAIN);
  int room = W - 9 - (w + 10);
  char b[32];
  strlcpy(b, val, sizeof(b));
  while (tw(b) > room && strlen(b)) b[strlen(b) - 1] = 0;
  text(w + 10 + (room - tw(b)) / 2, 119, b, C_HI);
}

static void bottomBar(bool ok) {
  if (st.focus == F_BAND) {
    char v[24];
    snprintf(v, sizeof(v), "%s %lu", BANDS[st.bandSel].name, (unsigned long)BANDS[st.bandSel].khz);
    selector("BAND", v);
    return;
  }
  if (st.focus == F_SERVER) {
    char lab[16];
    if (cfg.serverCount) { snprintf(lab, sizeof(lab), "SRV %d/%d", st.srvSel + 1, cfg.serverCount); selector(lab, cfg.servers[st.srvSel].name); }
    else selector("SRV", "(kosong)");
    return;
  }
  char b[40];
  if ((int32_t)(st.toastUntil - millis()) > 0) {
    strlcpy(b, st.toast, sizeof(b));
    b[25] = 0;
    int w = tw(b) + 6;
    rbox((W - w) / 2, 118, w, 10, C_MAIN);
    ctext(119, b, C_BG);
    return;
  }
  struct tm t;
  char tm5[8] = "--:--Z";
  if (utcNow(&t)) snprintf(tm5, sizeof(tm5), "%02d:%02dZ", t.tm_hour, t.tm_min);
  strlcpy(b, ok ? cfg.servers[cfg.serverIdx].name : statusText(), sizeof(b));
  int room = (W - tw(tm5) - 4) / 6;
  if ((int)strlen(b) > room) b[room] = 0;
  text(0, 119, b, ok ? C_MAIN : C_MID);
  text(W - tw(tm5), 119, tm5, C_MID);
}

static void drawMain() {
  bool ok = st.sndOk;
  topBar(ok);
  if (st.panel == PANEL_FULL) {
    hline(0, 13, W, C_DIM);
    drawFull(ok);
  } else {
    freqArea(ok);
    sMeter(ok);
    panelWaterfall();
  }
  bottomBar(ok);
}

// ====================== task ======================
static uint32_t mix(uint32_t h, uint32_t v) { return (h ^ v) * 16777619u; }
static uint32_t mixStr(uint32_t h, const char* s) { for (; *s; s++) h = mix(h, (uint8_t)*s); return h; }

static uint32_t signature(int scr) {
  uint32_t h = 2166136261u;
  h = mix(h, scr);
  h = mix(h, st.freqHz); h = mix(h, st.mode); h = mix(h, st.stepIdx); h = mix(h, st.volume); h = mix(h, st.muted);
  h = mix(h, st.focus); h = mix(h, st.bandSel); h = mix(h, st.srvSel); h = mix(h, st.panel); h = mix(h, st.wfState);
  h = mix(h, (uint32_t)(int32_t)lroundf(st.rssiDbm)); h = mix(h, (uint32_t)(int32_t)peakDbm);
  h = mix(h, st.sndOk); h = mix(h, st.wifiOk); h = mix(h, st.wifiRssi / 5);
  h = mix(h, cfg.serverCount); h = mix(h, cfg.serverIdx); h = mix(h, st.wifiSecs);
  h = mixStr(h, st.status); h = mixStr(h, st.wifiFail); h = mixStr(h, st.ip);
  bool toastOn = (int32_t)(st.toastUntil - millis()) > 0;
  h = mix(h, toastOn);
  if (toastOn) h = mixStr(h, st.toast);
  if (st.panel == PANEL_WF) h = mix(h, wfLines);
  time_t now = time(nullptr);
  h = mix(h, (uint32_t)(now / 60));
  if (st.wfState == WF_CONNECTING || st.wfState == WF_PAUSED) h = mix(h, millis() / 500);
  return h;
}

enum { SCR_MAIN, SCR_INFO, SCR_SETUP, SCR_FAIL, SCR_CONNECT };

static void push() {
  spr.pushSprite(0, 0);
}

static void displayTask(void*) {
  tft.init();
  tft.calibrate(st.tftSwapRB, st.tftPanel);
  tft.setRotation(st.tftRot180 ? (TFT_ROTATION ^ 2) : TFT_ROTATION);
  bool calRot = st.tftRot180, calSwap = st.tftSwapRB;
  uint8_t calType = st.tftPanel;
  tft.setBrightness(st.bright * 255 / 100);
  tft.fillScreen((uint32_t)0);
  spr.setColorDepth(lgfx::palette_8bit);               // 8-bit berpalet: 160x128 = 20 KB
  sprOk = spr.createSprite(W, H) != nullptr;
  if (!sprOk) Serial.println("[tft] RAM tidak cukup untuk sprite!");
  spr.setFont(&fonts::Font0);
  applyTheme(st.theme);
  uint8_t brightNow = st.bright;

  bootInitSpectrum();
  uint32_t t0 = millis();
  for (;;) {                                         // animasi booting
    uint32_t el = millis() - t0;
    if (sprOk) { spr.fillScreen(C_BG); drawBoot(el > BOOT_ANIM_MS ? BOOT_ANIM_MS : el); push(); }
    if (el >= BOOT_ANIM_MS + 300) break;
    vTaskDelay(pdMS_TO_TICKS(30));
  }

  uint32_t last = 0;
  bool first = true;
  for (;;) {
    uint32_t now = millis();
    updatePeak();
    if (st.theme != themeNow) { applyTheme(st.theme); first = true; }
    if (st.bright != brightNow) { brightNow = st.bright; tft.setBrightness(brightNow * 255 / 100); }
    if (st.tftRot180 != calRot || st.tftSwapRB != calSwap || st.tftPanel != calType) {   // kalibrasi dari web
      calRot = st.tftRot180; calSwap = st.tftSwapRB; calType = st.tftPanel;
      tft.calibrate(calSwap, calType);
      tft.setRotation(calRot ? (TFT_ROTATION ^ 2) : TFT_ROTATION);
      tft.fillScreen((uint32_t)0);
      first = true;
    }
    int scr;
    if (st.wifiPhase == WP_CONNECTING)              scr = SCR_CONNECT;
    else if (st.apMode)                             scr = (st.wifiFail[0] && (now / 1000) % 6 >= 4) ? SCR_FAIL : SCR_SETUP;
    else if (st.wifiPhase == WP_FAIL)               scr = SCR_FAIL;
    else if ((int32_t)(st.infoUntil - now) > 0)     scr = SCR_INFO;
    else                                            scr = SCR_MAIN;
    uint32_t sig = (scr == SCR_CONNECT) ? now / 250 + st.wifiSecs * 7 : signature(scr);
    if (sprOk && (first || sig != last)) {
      spr.fillScreen(C_BG);
      switch (scr) {
        case SCR_CONNECT: drawWifiConnect(now); break;
        case SCR_SETUP:   drawSetup();          break;
        case SCR_FAIL:    drawWifiFail();       break;
        case SCR_INFO:    drawInfo();           break;
        default:          drawMain();           break;
      }
      push();
      last = sig;
      first = false;
    }
    vTaskDelay(pdMS_TO_TICKS(30));
  }
}

void displayInit() {
  xTaskCreatePinnedToCore(displayTask, "tft", 6144, nullptr, 1, nullptr, 0);
}
#endif
