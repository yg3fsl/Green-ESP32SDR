#pragma once
#include <Arduino.h>

enum { MODE_LSB, MODE_USB, MODE_AM, MODE_CW, MODE_FM, MODE_COUNT };

// Fungsi yang dikendalikan encoder. Klik = pindah ke berikutnya (urutan di bawah).
enum { F_FREQ, F_STEP, F_MODE, F_VOL, F_BAND, F_SERVER, FOCUS_COUNT };

// Tahap koneksi WiFi (untuk layar OLED saat booting)
enum { WP_IDLE, WP_CONNECTING, WP_OK, WP_FAIL };

// Tampilan TFT
enum { THEME_ORANGE, THEME_GREEN, THEME_COUNT };
enum { PANEL_WF, PANEL_FULL, PANEL_COUNT };                   // tampilan: dengan waterfall / full (dial besar)
enum { WF_OFF, WF_CONNECTING, WF_ON, WF_NA, WF_PAUSED };      // status waterfall

struct ModeDef { const char* name; const char* kiwi; int lo; int hi; };

extern const ModeDef MODES[MODE_COUNT];
#define STEP_COUNT 5
extern const uint32_t STEPS[STEP_COUNT];

// Band amatir + 11 m (frekuensi & mode yang umum dipakai)
struct BandDef { const char* name; uint32_t khz; uint8_t mode; };
#define BAND_COUNT 12
extern const BandDef BANDS[BAND_COUNT];
int bandIndexFor(uint32_t hz);   // band tempat frekuensi berada (-1 = di bawah band pertama)

struct RadioState {
  volatile uint32_t freqHz      = 7100000;
  volatile uint8_t  mode        = MODE_LSB;
  volatile uint8_t  stepIdx     = 2;
  volatile uint8_t  volume      = 40;        // 0..100
  volatile uint8_t  focus       = F_FREQ;
  volatile int8_t   bandSel     = 0;         // band yang ditampilkan saat fokus BAND
  volatile int8_t   srvSel      = 0;         // server pilihan (pratinjau) saat fokus SERVER
  volatile uint16_t bufFloorMs  = 400;       // buffer audio minimum (ms)
  volatile bool     bufAuto     = true;      // naikkan buffer otomatis bila audio putus
  volatile bool     adpcm       = true;      // minta audio terkompresi ADPCM (data 4x lebih kecil)
  volatile uint16_t pktNomMs    = 43;        // durasi audio per paket SND (ms): 43 mentah, 171 ADPCM
  volatile uint16_t bufMs       = 0;         // isi buffer saat ini (ms)
  volatile uint16_t bufTargetMs = 0;         // target buffer saat ini (ms)
  volatile uint16_t underruns   = 0;         // jumlah audio putus sejak boot
  volatile float    rssiDbm     = -127.0f;
  volatile bool     adcOvl      = false;
  volatile uint32_t bandwidthHz = 30000000;  // dilaporkan Kiwi lewat MSG
  volatile bool     wifiOk      = false;
  volatile int8_t   wifiRssi    = -127;      // sinyal WiFi (dBm), diperbarui tiap detik dari loop()
  volatile bool     sndOk       = false;
  volatile bool     apMode      = false;     // mode setup (WiFi sendiri)
  volatile bool     muted       = false;     // mute (tombol K0 ditahan / web)
  volatile uint8_t  theme       = THEME_ORANGE;
  volatile uint8_t  panel       = PANEL_WF;
  volatile bool     wfEnable    = true;      // waterfall diminta (bisa dimatikan dari web)
  volatile uint8_t  wfState     = WF_OFF;
  volatile uint8_t  bright      = 80;        // kecerahan TFT 10..100
  volatile bool     tftRot180   = false;     // kalibrasi TFT: putar 180 derajat
  volatile bool     tftSwapRB   = true;      // kalibrasi TFT: tukar merah/biru (modul ST7735S umumnya perlu)
  volatile uint8_t  tftPanel    = 0;         // kalibrasi TFT: tipe memori panel A/B/C (0..2)
  volatile uint8_t  wfSpeed     = 3;         // kecepatan waterfall dari Kiwi: 1 lambat .. 4 sangat cepat
  volatile uint8_t  wfZoom      = 12;        // zoom waterfall 7..12: 12 = +-3,6 kHz ... 7 = +-117 kHz (rentang = 30 MHz / 2^zoom)
  volatile uint32_t infoUntil   = 0;         // tampilkan layar alamat web sampai millis() ini
  volatile uint8_t  wifiPhase   = WP_IDLE;
  volatile uint8_t  wifiSecs    = 0;         // detik berjalan saat menyambung WiFi
  char              wifiFail[40] = "";       // penyebab WiFi gagal saat booting
  char              status[32]  = "";
  char              toast[24]   = "";        // pesan singkat di baris bawah OLED
  volatile uint32_t toastUntil  = 0;
  char              ip[20]      = "";
};
extern RadioState st;
