// =====================================================================
//  Green ESP32SDR - Radio KiwiSDR mini (ESP32 + OLED + 1 encoder)
//  Sumber asli : ESPica32
//  Diedit oleh : Haikal YG3FSL
// =====================================================================
#include <Arduino.h>
#include <WiFi.h>
#include "config.h"
#include "state.h"
#include "settings.h"
#include "audio.h"
#include "kiwi.h"
#include "display.h"
#include "encoder.h"
#include "web.h"
#include "debug.h"
#include "wifimgr.h"
#include "kiwiwf.h"

static uint32_t focusT = 0;      // terakhir encoder dipakai di luar tuning

// Satu encoder (ringkas):
//  - putar              -> mengubah nilai fungsi aktif
//  - klik               -> fungsi berikutnya: FREKUENSI > STEP > MODE > VOLUME > BAND > SERVER > FREKUENSI
//                          (di SERVER: klik = sambung ke server yang dipilih, lalu kembali ke frekuensi)
//  - tekan lama         -> langsung kembali ke tuning frekuensi (di SERVER = batal)
//  - tekan sangat lama  -> tampilkan alamat web di layar
// Tombol K0 (modul TFT): klik = band berikutnya, tahan = mute / unmute
static void enterFocus(uint8_t f) {
  st.focus = f;
  if (f == F_BAND) {
    int bi = bandIndexFor(st.freqHz);
    st.bandSel = bi < 0 ? 0 : bi;
  } else if (f == F_SERVER) {
    st.srvSel = cfg.serverCount ? cfg.serverIdx : 0;
  }
}

static void connectSelectedServer() {
  if (!cfg.serverCount) return;
  int i = st.srvSel;
  if (i < 0 || i >= cfg.serverCount) return;
  if (i == cfg.serverIdx && st.sndOk) return;       // sudah tersambung ke server ini
  cfg.serverIdx = i;
  settingsSaveIdx();
  snprintf(st.toast, sizeof(st.toast), "Sambung: %s", cfg.servers[i].name);
  st.toastUntil = millis() + 2500;
  kiwiConnect();
}

static void handleEncoder() {
  uint32_t now = millis();
  int32_t d = encoderDelta();
  BtnEvent b = encoderButton();

  if (b == BTN_SHORT) {
    if (st.focus == F_SERVER) {
      st.focus = F_FREQ;
      connectSelectedServer();
    } else {
      enterFocus((st.focus + 1) % FOCUS_COUNT);
    }
    focusT = now;
  } else if (b == BTN_LONG) {
    st.focus = F_FREQ;                               // keluar cepat (di SERVER = batal)
  } else if (b == BTN_VLONG) {
    st.focus = F_FREQ;
    st.infoUntil = now + 8000;
  }

  if (d) {
    focusT = now;
    int dir = d > 0 ? 1 : -1;
    switch (st.focus) {
      case F_FREQ: {
        static uint32_t lastMove = 0;
        uint32_t dt = now - lastMove;
        lastMove = now;
        int mult = (abs(d) > 1 || dt < 30) ? 10 : (dt < 70 ? 4 : 1);   // putar cepat = lompatan besar
        int64_t step = STEPS[st.stepIdx];
        int64_t f = (int64_t)st.freqHz + (int64_t)d * step * mult;
        f = (f / step) * step;
        if (f < 10000) f = 10000;
        if (f > (int64_t)st.bandwidthHz) f = st.bandwidthHz;
        st.freqHz = (uint32_t)f;
        kiwiRequestTune();
        break;
      }
      case F_STEP:
        st.stepIdx = constrain((int)st.stepIdx + dir, 0, STEP_COUNT - 1);
        break;
      case F_MODE:
        st.mode = ((int)st.mode + dir + MODE_COUNT) % MODE_COUNT;
        kiwiRequestTune();
        break;
      case F_VOL: {
        int v = (int)st.volume + d * 2;
        st.volume = constrain(v, 0, 100);
        break;
      }
      case F_BAND: {                                 // band langsung ditala saat diputar
        int bi = ((int)st.bandSel + dir + BAND_COUNT) % BAND_COUNT;
        st.bandSel = bi;
        st.freqHz = BANDS[bi].khz * 1000UL;
        st.mode = BANDS[bi].mode;
        kiwiRequestTune();
        break;
      }
      case F_SERVER:                                 // hanya pratinjau; sambung saat diklik
        if (cfg.serverCount) st.srvSel = ((int)st.srvSel + dir + cfg.serverCount) % cfg.serverCount;
        break;
    }
  }

  // tombol K0
  BtnEvent k = k0Button();
  if (k == BTN_SHORT) {
    int bi = bandIndexFor(st.freqHz);
    // jika tepat di preset band, lompat ke berikutnya; jika di tengah band, ke preset berikutnya juga
    bi = (bi + 1) % BAND_COUNT;
    st.freqHz = BANDS[bi].khz * 1000UL;
    st.mode = BANDS[bi].mode;
    st.bandSel = bi;
    kiwiRequestTune();
    snprintf(st.toast, sizeof(st.toast), "Band %s", BANDS[bi].name);
    st.toastUntil = now + 1500;
  } else if (k == BTN_LONG) {
    st.muted = !st.muted;
    strlcpy(st.toast, st.muted ? "MUTE" : "Suara aktif", sizeof(st.toast));
    st.toastUntil = now + 1500;
  }

  // tidak disentuh beberapa detik: kembali ke tuning (pilihan server dibatalkan)
  if (st.focus != F_FREQ && now - focusT > FOCUS_TIMEOUT_MS) st.focus = F_FREQ;
}

// Simpan frekuensi/mode/volume 3 detik setelah perubahan terakhir (mengurangi keausan flash)
static void autosaveState() {
  static uint32_t snapF = 0;
  static uint8_t snapM = 255, snapV = 255, snapS = 255, snapA = 255, snapC = 255;
  static uint8_t snapT = 255, snapP = 255, snapW = 255, snapL = 255;
  static uint8_t snapR = 255, snapX = 255, snapY = 255, snapS2 = 255, snapZ = 255;
  static uint16_t snapB = 0;
  static bool dirty = false;
  static uint32_t tChange = 0;
  uint32_t now = millis();

  if (st.freqHz != snapF || st.mode != snapM || st.volume != snapV || st.stepIdx != snapS || st.bufFloorMs != snapB || (uint8_t)st.bufAuto != snapA || (uint8_t)st.adpcm != snapC ||
      st.theme != snapT || st.panel != snapP || (uint8_t)st.wfEnable != snapW || st.bright != snapL ||
      (uint8_t)st.tftRot180 != snapR || (uint8_t)st.tftSwapRB != snapX || st.tftPanel != snapY ||
      st.wfSpeed != snapS2 || st.wfZoom != snapZ) {
    snapF = st.freqHz; snapM = st.mode; snapV = st.volume; snapS = st.stepIdx; snapB = st.bufFloorMs; snapA = st.bufAuto; snapC = st.adpcm;
    snapT = st.theme; snapP = st.panel; snapW = st.wfEnable; snapL = st.bright;
    snapR = st.tftRot180; snapX = st.tftSwapRB; snapY = st.tftPanel; snapS2 = st.wfSpeed; snapZ = st.wfZoom;
    dirty = true;
    tChange = now;
  }
  if (dirty && now - tChange > 3000) {
    settingsSaveState();
    dirty = false;
  }
}

void setup() {
  Serial.begin(115200);
  Serial.printf("\n=== %s v%s ===\nSumber: %s | Diedit oleh: %s\n", FW_NAME, FW_VERSION, FW_SOURCE, FW_EDITOR);
  settingsLoad();
  settingsLoadState();
  encoderInit();
  displayInit();                         // animasi booting berjalan di core 0 sambil WiFi menyambung
  audioInit();
  wifiMgrInit();
  delay(100);

  // Mode setup: belum ada WiFi tersimpan, atau encoder ditekan saat dinyalakan
  bool needSetup = (digitalRead(PIN_ENC_SW) == LOW) || !settingsHasWifi();

  if (!needSetup) {
    WiFi.persistent(false);
    WiFi.mode(WIFI_STA);
    WiFi.setHostname(MDNS_NAME);
    WiFi.setSleep(false);                // tanpa hemat daya: jitter audio lebih kecil
    WiFi.setAutoReconnect(true);
    if (!wifiConnectBoot(cfg.wifiSsid, cfg.wifiPass, WIFI_CONNECT_TIMEOUT_MS)) {
      delay(4000);                       // beri waktu membaca penyebab gagal di OLED
      needSetup = true;
    }
  }

  if (needSetup) {
    st.apMode = true;
    st.wifiPhase = WP_IDLE;
    webStart(true);                      // sisanya ditangani di loop()
    return;
  }

  st.wifiOk = true;
  st.wifiRssi = WiFi.RSSI();
  strlcpy(st.ip, WiFi.localIP().toString().c_str(), sizeof(st.ip));
  Serial.printf("[wifi] tersambung ke '%s', IP %s\n", cfg.wifiSsid, st.ip);
  configTime(0, 0, NTP_SERVER1, NTP_SERVER2);   // jam UTC dari internet (untuk layar & panel jam)
  webStart(false);
#if USE_TFT
  wfInit();                              // task waterfall (aktif bila panel waterfall dipilih)
#endif
  st.infoUntil = millis() + 7000;        // tampilkan alamat web saat booting
  if (cfg.serverCount) kiwiConnect();
}

void loop() {
  dbgLoopTick();
  webLoop();
  if (st.apMode) { wifiTestLoop(); delay(2); return; }

  st.wifiOk = (WiFi.status() == WL_CONNECTED);
  static uint32_t tRssi = 0;
  if (millis() - tRssi > 1000) {
    tRssi = millis();
    st.wifiRssi = st.wifiOk ? WiFi.RSSI() : -127;
  }
  kiwiLoop();
  dbgPoll();
  handleEncoder();
  autosaveState();
  delay(1);
}
