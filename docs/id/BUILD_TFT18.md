# Panduan rakit — Versi 2 (TFT 1,8")

🇬🇧 [English version](../en/BUILD_TFT18.md) · [← Kembali ke README](../../README.id.md)

▶ **Video uji coba:** [youtube.com/shorts/SmVWeEjh-Ec](https://youtube.com/shorts/SmVWeEjh-Ec)

![Wiring TFT 38 pin](../wiring/Green_ESP32SDR_wiring_TFT18_38pin.png)

Diagram: 38 pin [PDF](../wiring/Green_ESP32SDR_wiring_TFT18_38pin.pdf) · [SVG](../wiring/Green_ESP32SDR_wiring_TFT18_38pin.svg) — 30 pin [PNG](../wiring/Green_ESP32SDR_wiring_TFT18_30pin.png) · [PDF](../wiring/Green_ESP32SDR_wiring_TFT18_30pin.pdf)

## 1. Komponen

ESP32-DevKitC 38 pin (WROOM-32D) atau DevKit V1 30 pin, modul TFT 1,8" + EC11, serta MAX98357A + speaker atau DAC PCM5102A. Daftar lengkap: [Daftar komponen](BOM.md#versi-2--tft-18).

Modul TFT punya satu header 12 pin: **GND VCC SCL SDA RES DC CS BLK A B PUSH K0**. Wiring di bawah mengikuti urutan itu, jadi kabelnya berjajar dan mudah disolder.

## 2a. Wiring — ESP32-DevKitC 38 pin (bawaan)

Papan dilihat dari atas, USB di kanan. **Modul TFT ke baris atas, modul audio ke baris bawah.**

| Modul TFT | ESP32 | | MAX98357A | ESP32 |
|---|---|---|---|---|
| GND | GND (baris atas, paling kiri) | | LRC | GPIO25 |
| VCC | **3V3** (baris bawah, paling kiri) — bukan 5 V! | | BCLK | GPIO26 |
| SCL | GPIO23 | | DIN | GPIO27 |
| SDA | GPIO22 | | GAIN | biarkan kosong |
| RES | GPIO21 (lewati TX, RX) | | SD | biarkan kosong |
| DC | GPIO19 (lewati GND) | | GND | GND (baris bawah) |
| CS | GPIO18 | | VIN | **5V** (baris bawah, paling kanan) |
| BLK | GPIO5 | | | |
| A | GPIO17 | | Speaker | OUT+ / OUT− MAX98357A |
| B | GPIO16 | | | |
| PUSH | GPIO4 | | | |
| K0 | GPIO15 (lewati GPIO0, GPIO2) | | | |

- Hanya kabel **VCC** yang menyeberang ke baris bawah (3V3), dan hanya **VIN** MAX98357A yang pindah ke pin 5V. Kabel lainnya lurus.
- **Jangan pakai** GPIO0, GPIO2, GPIO12 (strapping saat boot), TX/RX (serial), atau D0–D3, CMD, CLK (memori flash).
- ESP32-WROOM-32D tidak punya PSRAM, jadi GPIO16 dan GPIO17 bebas dipakai.

File firmware: **`bin/Green_ESP32SDR_v3.0_TFT18_38pin_full.bin`**

## 2b. Wiring — ESP32 DevKit V1 30 pin

![Wiring TFT 30 pin](../wiring/Green_ESP32SDR_wiring_TFT18_30pin.png)

| Modul TFT | ESP32 | | MAX98357A | ESP32 |
|---|---|---|---|---|
| GND / VCC | GND / **3V3** | | LRC / BCLK / DIN | D26 / D27 / D14 |
| SCL / SDA | D15 / D2 | | GAIN / SD | biarkan kosong |
| RES / DC / CS | D4 / RX2 (GPIO16) / TX2 (GPIO17) | | GND / VIN | GND / VIN (5V) |
| BLK | D5 | | | |
| A / B / PUSH / K0 | D18 / D19 / D21 / D22 | | | |

File firmware: **`bin/Green_ESP32SDR_v3.0_TFT18_30pin_full.bin`**

## 2c. Pilihan audio: PCM5102A sebagai pengganti MAX98357A

Pakai ini untuk keluaran headphone atau line 3,5 mm (disarankan bersama enclosure). Modul ini memakai tiga sinyal I2S yang sama, jadi firmware-nya sama. *Pilihan ini belum diuji dengan firmware ini.*

| PCM5102A | ESP32 38 pin | ESP32 30 pin |
|---|---|---|
| BCK | GPIO26 | D27 |
| LCK (LRCK) | GPIO25 | D26 |
| DIN | GPIO27 | D14 |
| VIN | 5V | VIN (5V) |
| GND | GND | GND |
| SCK | GND (atau sambung jembatan solder SCK) | GND |

Pada papan PCM5102A ungu yang umum, atur pad solder **FLT = L, DEMP = L, XSMT = H, FMT = L**. Kebanyakan papan sudah begitu dari pabrik. Untuk enclosure, sambungkan pad keluaran L / G / R ke jack panel PJ-392 di pelat belakang.

## 3. Firmware

Paling mudah: flash `full.bin` sesuai papan Anda di alamat `0x0`, seperti di [Panduan flashing](FLASHING.md).

Atau kompilasi sendiri:

1. Pasang **Arduino IDE 2**, tambahkan URL board `https://espressif.github.io/arduino-esp32/package_esp32_index.json`, lalu pasang **esp32 by Espressif Systems versi 2.0.17** (3.x tidak bisa).
2. *Library Manager:* pasang **LovyanGFX** (oleh lovyan03).
3. Buka `firmware/Green_ESP32SDR/Green_ESP32SDR.ino`.
4. Di `config.h` isi:
   ```c
   #define USE_TFT 1
   #define BOARD_38PIN 1    // 1 = DevKitC 38 pin, 0 = DevKit V1 30 pin
   ```
5. *Tools:* Board **ESP32 Dev Module**, Partition Scheme **No OTA (2MB APP/2MB SPIFFS)**.
6. **Upload.** Jika tertahan di "Connecting…", tahan tombol **BOOT** sampai upload mulai.

Dengan PlatformIO: `pio run -e tft18 -t upload` (38 pin) atau `pio run -e tft18_30pin -t upload`.

## 4. Booting pertama dan kalibrasi layar

1. Layar menampilkan animasi booting dengan warna tema, lalu **MODE SETUP**.
2. Sambung ke WiFi **`ESP32SDR-Setup`** (password **`esp32sdr`**), buka **`192.168.4.1`**, tekan **Pindai**, pilih WiFi Anda, isi password, tekan **Sambungkan**.
3. Setelah restart, buka IP yang tampil di layar atau **`http://esp32sdr.local`**.

Panel ST7735 1,8" berbeda-beda antar produksi. Jika gambar tampak salah, perbaiki dari halaman web, kartu **Tampilan → Kalibrasi layar**. Langsung berlaku dan tersimpan:

| Gejala | Pengaturan |
|---|---|
| Gambar terbalik (knob di sisi yang salah) | **Putar 180°** |
| Oranye tampak biru, waterfall biru tampak merah | **Tukar merah / biru** (bawaan: nyala) |
| Tepi terpotong, atau ada garis acak di tepi | **Tipe panel** A (bawaan), B, atau C: pilih yang pas |
| Warna terbalik (latar putih) | `TFT_INVERT 1` di `config.h` |
| Gambar bersemut / rusak | `TFT_SPI_HZ 20000000` di `config.h`, kabel lebih pendek |

Berikutnya: [Panduan pemakaian](USER_GUIDE.md) · [Enclosure](ENCLOSURE.md)
