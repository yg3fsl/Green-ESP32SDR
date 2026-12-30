#pragma once
#include <Arduino.h>

// =====================================================================
//  Green ESP32SDR - Radio KiwiSDR mini (ESP32-WROOM + TFT/OLED + encoder)
//  Sumber asli : ESPica32
//  Diedit oleh : Haikal YG3FSL
// =====================================================================

#define FW_NAME     "Green ESP32SDR"
#define FW_VERSION  "3.0"
#define FW_SOURCE   "ESPica32"
#define FW_EDITOR   "Haikal YG3FSL"

// ================= PILIH LAYAR =================
// 1 = TFT 1.8" ST7735S 128x160 + EC11 + tombol K0 (modul "1.8 TFT + EC11")  -> butuh library LovyanGFX
// 0 = OLED 1.3" SH1106 / 0.96" SSD1306 (wiring versi 2.x tetap)             -> butuh library U8g2
#ifndef USE_TFT
#define USE_TFT  1
#endif

#if USE_TFT
// Jenis papan DevKit: 1 = DevKitC 38 pin (umumnya ESP32-WROOM-32D/32E), 0 = DevKit V1 30 pin
#ifndef BOARD_38PIN
#define BOARD_38PIN 1
#endif

#if BOARD_38PIN
// ============ WIRING v3 - DevKitC 38 PIN (urutan kabel sama dengan header modul, tanpa silang) ============
// BARIS ATAS (USB di kanan, kiri->kanan): GND 23 22 TX RX 21 GND 19 18 5 17 16 4 0 2 15 ...
// Modul TFT (kiri->kanan):               GND SCL SDA  -  -  RES  -  DC CS BLK A B PUSH - - K0
//   VCC modul -> 3V3 (baris bawah, paling kiri). TX/RX, GND tengah, GPIO0 & GPIO2 dilewati.
#define PIN_TFT_SCL    23              // SPI SCK
#define PIN_TFT_SDA    22              // SPI MOSI
#define PIN_TFT_RES    21
#define PIN_TFT_DC     19
#define PIN_TFT_CS     18
#define PIN_TFT_BLK     5              // lampu latar (PWM)
#define PIN_ENC_A      17
#define PIN_ENC_B      16
#define PIN_ENC_SW      4              // PUSH
#define PIN_K0         15              // tombol K0
// BARIS BAWAH (kiri->kanan): 3V3 EN VP VN 34 35 32 33 25 26 27 14 12 GND 13 D2 D3 CMD 5V
// MAX98357A:                                          LRC BCLK DIN GAIN SD GND   (Vin -> 5V paling kanan)
//   GAIN & SD dibiarkan kosong, jadi GPIO14 dan GPIO12 (strapping) tidak tersambung.
#define PIN_I2S_LRCK   25              // LRC
#define PIN_I2S_BCK    26              // BCLK
#define PIN_I2S_DOUT   27              // DIN

#else
// ============ WIRING v3 - DevKit V1 30 PIN ============
// Sisi KANAN DevKit ESP32 (dari bawah ke atas): 3V3 GND D15 D2 D4 RX2 TX2 D5 D18 D19 D21 RX0 TX0 D22
// Header modul TFT (kiri ke kanan):            GND VCC SCL SDA RES DC CS BLK A B PUSH  (lewati RX0/TX0)  K0
#define PIN_TFT_SCL    15
#define PIN_TFT_SDA     2
#define PIN_TFT_RES     4
#define PIN_TFT_DC     16
#define PIN_TFT_CS     17
#define PIN_TFT_BLK     5
#define PIN_ENC_A      18
#define PIN_ENC_B      19
#define PIN_ENC_SW     21
#define PIN_K0         22
// Sisi KIRI DevKit (dari bawah ke atas): VIN GND D13 D12 D14 D27 D26
// Header MAX98357A (dari Vin):           Vin GND SD  GAIN DIN BCLK LRC
#define PIN_I2S_DOUT   14
#define PIN_I2S_BCK    27
#define PIN_I2S_LRCK   26
#endif

// ---- penyesuaian panel TFT ----
// Rotasi, tukar merah/biru dan tipe panel bisa diatur langsung dari web (kartu Tampilan > Kalibrasi layar)
// tanpa upload ulang. Nilai di bawah hanya titik awal.
#define TFT_ROTATION    3              // 3 atau 1 = horizontal (web: "Putar 180" membalik di antara keduanya)
#define TFT_INVERT      0              // jika warna terbalik (latar putih): isi 1
#define TFT_SPI_HZ      27000000       // turunkan ke 20000000 bila gambar rusak/bersemut

#else
// ============ WIRING v2 (OLED) - sama seperti versi sebelumnya ============
#define OLED_SH1106    1               // 1 = SH1106 (umumnya OLED 1.3"), 0 = SSD1306 (0.96")
#define PIN_OLED_SDA   21
#define PIN_OLED_SCL   22
#define PIN_ENC_A      32
#define PIN_ENC_B      33
#define PIN_ENC_SW     27
#define PIN_K0         -1              // tidak ada tombol K0 (isi nomor GPIO jika menambah tombol)
#define PIN_I2S_BCK    18
#define PIN_I2S_LRCK   19
#define PIN_I2S_DOUT   23
#endif

#define BOOT_ANIM_MS   3000            // lama animasi booting

// ================= AUDIO =================
// 0 = modul I2S eksternal (MAX98357A, PCM5102, UDA1334...)
// 1 = DAC internal ESP32 (GPIO25) ke amplifier analog (PAM8403, LM386...)
#define AUDIO_INTERNAL_DAC  0
#define KIWI_AUDIO_RATE        12000   // Hz yang dikirim Kiwi
#define I2S_RATE               48000   // 4 x 12000 (interpolasi linear)
#define AUDIO_RING_BYTES       65536   // kapasitas buffer: ~2,7 detik audio

// ================= ENCODER & TOMBOL =================
#define FOCUS_TIMEOUT_MS 6000          // kembali ke tuning setelah encoder tidak disentuh
#define ENC_STEPS_PER_DETENT 4         // EC11 normal = 4; jika lompat 2 per klik, isi 2
#define LONG_PRESS_MS  600             // tekan lama: kembali ke tuning frekuensi
#define VLONG_PRESS_MS 2000            // tekan sangat lama: tampilkan alamat web
#define K0_LONG_MS     700             // K0: klik = band berikutnya, tahan = mute

// ================= WATERFALL (khusus TFT) =================
// Kecepatan (1..4) dan zoom (lebar/detail) waterfall dipilih dari web.
#define WF_RANGE_DB    40              // rentang warna di atas derau (dB): kecil = lebih kontras
#define WF_FLOOR_IDX   8               // tingkat warna derau (0..63): 8 = biru sangat gelap, latar lebih hitam
#define WF_PAUSE_UNDERRUNS 3           // audio putus sebanyak ini dalam 60 dtk -> waterfall dijeda
#define WF_PAUSE_MS    120000          // lama jeda waterfall agar audio pulih

// ================= JAM =================
#define NTP_SERVER1    "pool.ntp.org"
#define NTP_SERVER2    "time.google.com"
#define TZ_OFFSET_HOURS 7              // jam lokal di panel jam (7 = WIB, 8 = WITA, 9 = WIT)
#define TZ_LABEL       "WIB"

// ================= JARINGAN =================
#define PORTAL_SSID  "ESP32SDR-Setup"
#define PORTAL_PASS  "esp32sdr"        // minimal 8 karakter
#define MDNS_NAME    "esp32sdr"        // http://esp32sdr.local
#define KIWI_IDENT   "ESP32SDR"        // nama yang terlihat oleh operator Kiwi (tanpa spasi)
#define WIFI_CONNECT_TIMEOUT_MS 20000  // batas waktu menyambung WiFi saat booting
#define WIFI_TEST_TIMEOUT_MS    15000  // batas waktu uji WiFi dari web (mode setup)

// ================= WIFI BAWAAN (opsional) =================
// Dipakai hanya jika belum ada WiFi tersimpan di flash. Biarkan kosong agar
// pada booting pertama radio membuka mode konfigurasi (portal "ESP32SDR-Setup").
#define DEFAULT_WIFI_SSID  ""
#define DEFAULT_WIFI_PASS  ""
