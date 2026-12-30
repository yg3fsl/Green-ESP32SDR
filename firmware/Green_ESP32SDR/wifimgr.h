#pragma once
#include <Arduino.h>

// ESP32SDR - pengelola WiFi: koneksi, penyebab gagal, uji koneksi dan pemindaian jaringan

enum { WT_IDLE, WT_RUNNING, WT_OK, WT_FAIL };

void        wifiMgrInit();                       // daftarkan event WiFi (panggil sekali di setup)

// Menyambung saat booting (memblokir). Mengisi st.wifiPhase / st.wifiSecs / st.wifiFail.
bool        wifiConnectBoot(const char* ssid, const char* pass, uint32_t timeoutMs);

const char* wifiReasonText(uint8_t reason);      // kode alasan ESP-IDF -> teks Indonesia
uint8_t     wifiLastReason();                    // alasan putus terakhir (0 = tidak ada)
uint32_t    wifiDisconnects();                   // jumlah putus sejak boot

// Uji koneksi tanpa restart (dipakai di mode setup, WiFi AP+STA)
void        wifiTestStart(const char* ssid, const char* pass);
void        wifiTestLoop();
int         wifiTestState();                     // WT_*
uint32_t    wifiTestElapsed();                   // ms sejak uji dimulai
const char* wifiTestSsid();
const char* wifiTestPass();
const char* wifiTestFail();                      // penyebab gagal uji

// Pemindaian jaringan (asinkron)
void        wifiScanStart();
int         wifiScanState();                     // -1 berjalan, -2 belum/gagal, >=0 jumlah hasil
