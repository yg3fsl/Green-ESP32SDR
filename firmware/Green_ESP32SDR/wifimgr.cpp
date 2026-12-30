// ESP32SDR - pengelola WiFi
// Sumber asli: ESPica32 | Diedit oleh: Haikal YG3FSL
#include "wifimgr.h"
#include "config.h"
#include "state.h"
#include <WiFi.h>

static volatile bool     assoc = false;       // terasosiasi dengan access point
static volatile bool     assocEver = false;   // pernah terasosiasi selama percobaan ini
static volatile bool     gotIp = false;
static volatile uint8_t  lastReason = 0;
static volatile uint32_t discCount = 0;

static void onWifiEvent(WiFiEvent_t ev, WiFiEventInfo_t info) {
  switch (ev) {
    case ARDUINO_EVENT_WIFI_STA_CONNECTED:
      assoc = true; assocEver = true;
      break;
    case ARDUINO_EVENT_WIFI_STA_GOT_IP:
      gotIp = true;
      break;
    case ARDUINO_EVENT_WIFI_STA_LOST_IP:
      gotIp = false;
      break;
    case ARDUINO_EVENT_WIFI_STA_DISCONNECTED:
      assoc = false; gotIp = false;
      lastReason = info.wifi_sta_disconnected.reason;
      discCount++;
      break;
    default:
      break;
  }
}

void wifiMgrInit() {
  WiFi.onEvent(onWifiEvent);
}

const char* wifiReasonText(uint8_t r) {
  static char other[28];
  switch (r) {
    case 0:                                  return "";
    case WIFI_REASON_NO_AP_FOUND:            return "SSID tidak ditemukan";
    case WIFI_REASON_AUTH_FAIL:
    case WIFI_REASON_4WAY_HANDSHAKE_TIMEOUT:
    case WIFI_REASON_HANDSHAKE_TIMEOUT:
    case WIFI_REASON_MIC_FAILURE:            return "Password salah";
    case WIFI_REASON_AUTH_EXPIRE:            return "Autentikasi habis waktu";
    case WIFI_REASON_ASSOC_TOOMANY:          return "Router penuh";
    case WIFI_REASON_ASSOC_FAIL:
    case WIFI_REASON_ASSOC_EXPIRE:           return "Router menolak koneksi";
    case WIFI_REASON_BEACON_TIMEOUT:         return "Sinyal hilang / lemah";
    case WIFI_REASON_CONNECTION_FAIL:        return "Koneksi gagal";
    case WIFI_REASON_AUTH_LEAVE:             return "Diputus oleh router";
    case WIFI_REASON_ASSOC_LEAVE:            return "Diputus oleh ESP32";
    default:
      snprintf(other, sizeof(other), "Gagal (kode %u)", (unsigned)r);
      return other;
  }
}

uint8_t  wifiLastReason()  { return lastReason; }
uint32_t wifiDisconnects() { return discCount; }

// Penyebab gagal dari keadaan percobaan terakhir
static void failReason(char* out, size_t cap) {
  if (assocEver && lastReason == 0)            strlcpy(out, "Gagal dapat IP (DHCP)", cap);
  else if (lastReason)                         strlcpy(out, wifiReasonText(lastReason), cap);
  else                                         strlcpy(out, "Tidak ada respon (waktu habis)", cap);
}

static void resetAttempt() {
  assoc = false; assocEver = false; gotIp = false; lastReason = 0;
}

bool wifiConnectBoot(const char* ssid, const char* pass, uint32_t timeoutMs) {
  resetAttempt();
  st.wifiFail[0] = 0;
  st.wifiSecs = 0;
  st.wifiPhase = WP_CONNECTING;
  uint32_t disc0 = discCount;
  WiFi.begin(ssid, pass);
  uint32_t t0 = millis();
  for (;;) {
    uint32_t el = millis() - t0;
    st.wifiSecs = el / 1000;
    if (gotIp) break;
    if (el >= timeoutMs) break;
    // gagal berulang dengan alasan yang jelas: tidak perlu menunggu sampai batas waktu
    if (el > 8000 && discCount - disc0 >= 4 && lastReason != 0) break;
    delay(100);
  }
  if (gotIp) {
    st.wifiPhase = WP_OK;
    return true;
  }
  failReason(st.wifiFail, sizeof(st.wifiFail));
  Serial.printf("[wifi] gagal tersambung ke '%s': %s (kode %u)\n", ssid, st.wifiFail, (unsigned)lastReason);
  st.wifiPhase = WP_FAIL;
  WiFi.disconnect(true);
  return false;
}

// ---------- uji koneksi (mode setup) ----------
static volatile int testState = WT_IDLE;
static uint32_t testT0 = 0, testDisc0 = 0;
static char testSsid[33] = "", testPass[64] = "", testFailTxt[40] = "";

void wifiTestStart(const char* ssid, const char* pass) {
  strlcpy(testSsid, ssid, sizeof(testSsid));
  strlcpy(testPass, pass, sizeof(testPass));
  testFailTxt[0] = 0;
  WiFi.disconnect(false);
  delay(50);
  resetAttempt();
  testDisc0 = discCount;
  WiFi.begin(testSsid, testPass);
  testT0 = millis();
  testState = WT_RUNNING;
}

void wifiTestLoop() {
  if (testState != WT_RUNNING) return;
  uint32_t el = millis() - testT0;
  if (gotIp) { testState = WT_OK; return; }
  if (el >= WIFI_TEST_TIMEOUT_MS || (el > 6000 && discCount - testDisc0 >= 3 && lastReason != 0)) {
    failReason(testFailTxt, sizeof(testFailTxt));
    WiFi.disconnect(false);
    testState = WT_FAIL;
  }
}

int         wifiTestState()   { return testState; }
uint32_t    wifiTestElapsed() { return millis() - testT0; }
const char* wifiTestSsid()    { return testSsid; }
const char* wifiTestPass()    { return testPass; }
const char* wifiTestFail()    { return testFailTxt; }

// ---------- pemindaian ----------
void wifiScanStart() {
  if (WiFi.scanComplete() == WIFI_SCAN_RUNNING) return;
  if (testState == WT_RUNNING) return;          // jangan memindai saat uji koneksi berjalan
  WiFi.scanDelete();
  WiFi.scanNetworks(true, false);               // asinkron, tanpa jaringan tersembunyi
}

int wifiScanState() { return WiFi.scanComplete(); }
