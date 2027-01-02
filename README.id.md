# Green ESP32SDR

[![GitHub stars](https://img.shields.io/github/stars/yg3fsl/Green-ESP32SDR?style=flat&color=2ea043)](https://github.com/yg3fsl/Green-ESP32SDR/stargazers) [![Forks](https://img.shields.io/github/forks/yg3fsl/Green-ESP32SDR?style=flat)](https://github.com/yg3fsl/Green-ESP32SDR/forks) [![Last commit](https://img.shields.io/github/last-commit/yg3fsl/Green-ESP32SDR)](https://github.com/yg3fsl/Green-ESP32SDR/commits/main) [![Hits](https://hits.sh/github.com/yg3fsl/Green-ESP32SDR.svg?label=views)](https://hits.sh/github.com/yg3fsl/Green-ESP32SDR/)

**IP SDR monitor stand-alone berbasis ESP32.**
Alat ini tersambung lewat WiFi ke penerima [KiwiSDR](http://kiwisdr.com/) publik mana pun, memutar audionya lewat amplifier atau DAC I2S kecil, dan menampilkan frekuensi, mode, S-meter (serta waterfall langsung di versi TFT) di layarnya sendiri. Setelah setup WiFi pertama, alat ini tidak butuh PC atau HP lagi: tala dengan knob seperti radio sungguhan.

🌐 **Website:** [yg3fsl.github.io/Green-ESP32SDR](https://yg3fsl.github.io/Green-ESP32SDR/) · 📦 **Unduh firmware:** [bin/](bin/)

🇬🇧 **[Read in English → README.md](README.md)**

| Versi 1 — OLED 1,3" | Versi 2 — TFT 1,8" + enclosure |
|---|---|
| ![Layar OLED](docs/images/oled13_screens.png) | ![Layar TFT](docs/images/tft18_screens.png) |

![Enclosure cetak 3D](docs/images/enclosure_render.png)

---

## Video demo

Hasil uji coba di perangkat asli (klik untuk memutar di YouTube):

| Versi 1 — OLED 1,3" | Versi 2 — TFT 1,8" |
|---|---|
| [![Video uji coba Green ESP32SDR OLED 1,3](https://img.youtube.com/vi/WT2fB7iHEDc/hqdefault.jpg)](https://youtube.com/shorts/WT2fB7iHEDc) | [![Video uji coba Green ESP32SDR TFT 1,8](https://img.youtube.com/vi/SmVWeEjh-Ec/hqdefault.jpg)](https://youtube.com/shorts/SmVWeEjh-Ec) |
| [▶ youtube.com/shorts/WT2fB7iHEDc](https://youtube.com/shorts/WT2fB7iHEDc) | [▶ youtube.com/shorts/SmVWeEjh-Ec](https://youtube.com/shorts/SmVWeEjh-Ec) |

## Dua versi, satu firmware

| | **Versi 1 — OLED 1,3"** | **Versi 2 — TFT 1,8"** |
|---|---|---|
| Layar | OLED 1,3" SH1106, 128×64, I2C | TFT 1,8" ST7735S, 128×160 (horizontal), SPI, dalam modul bersama EC11 + K0 |
| Kontrol | Rotary encoder EC11 / KY-040 | Encoder EC11 + tombol K0 (di modul) |
| S-meter | Berskala S1…S9 / +20…+60 dengan peak hold | Sama, berwarna, zona +dB merah |
| Waterfall | — | Ada, warna standar SDR, ±3,6 kHz sampai ±117 kHz |
| Tampilan | Monokrom | Tema fosfor oranye atau hijau |
| Papan ESP32 | DevKit 30 atau 38 pin | DevKitC 38 pin (bawaan) atau DevKit V1 30 pin |
| Firmware siap pakai | `Green_ESP32SDR_v3.0_OLED13_full.bin` | `…_TFT18_38pin_full.bin` / `…_TFT18_30pin_full.bin` |
| Enclosure | — | Cetak 3D, 88 × 52 × 50 mm (STL / 3MF / STEP) |

Kedua versi dikompilasi dari kode sumber yang sama (`firmware/Green_ESP32SDR`). Jenis layar dan susunan pin papan dipilih saat kompilasi.

## Fitur

- **Klien KiwiSDR di ESP32:** audio lewat WebSocket (port 8073), LSB / USB / AM / CW / NBFM, ADPCM, buffer audio adaptif.
- **Hingga 10 server KiwiSDR tersimpan**, dipilih dari knob atau dari halaman web.
- **Band:** band amatir 160 m … 10 m, WWV 10 MHz, plus 11 m (AM 27.185 / USB 27.555).
- **Halaman web bawaan** (`http://esp32sdr.local`): tuning, mode, step, volume, band, daftar server, pindai & sambung WiFi beserta penyebab bila gagal, pengaturan tampilan, diagnostik.
- **Portal setup WiFi:** saat pertama menyala, alat membuka hotspot `ESP32SDR-Setup`.
- **Versi TFT:** dial 7-segmen ala rig, waterfall sempit dari Kiwi (aliran `W/F`, ±5 KB RAM), dua tata letak (dengan waterfall / full dial besar), tema fosfor oranye atau hijau, tombol K0 (klik = band berikutnya, tahan = mute), kalibrasi layar dari web, jam UTC (NTP).

## Mulai cepat

1. **Pilih versi** dan beli komponennya → [Daftar komponen](docs/id/BOM.md)
2. **Rakit kabelnya** → [Panduan rakit – Versi 1 (OLED 1,3")](docs/id/BUILD_OLED13.md) · [Panduan rakit – Versi 2 (TFT 1,8")](docs/id/BUILD_TFT18.md)
3. **Flash file .bin siap pakai** dari folder [`bin/`](bin/) → [Panduan flashing](docs/id/FLASHING.md)
4. **Booting pertama:** sambung ke WiFi `ESP32SDR-Setup` (password `esp32sdr`), buka `192.168.4.1`, pilih WiFi rumah → [Panduan pemakaian](docs/id/USER_GUIDE.md)
5. *(Versi 2, opsional)* **Cetak enclosure** → [Panduan enclosure](docs/id/ENCLOSURE.md)

## Isi repository

```
Green-ESP32SDR/
├── firmware/Green_ESP32SDR/   Sketch Arduino (buka Green_ESP32SDR.ino)
├── bin/                       File firmware siap pakai + SHA256SUMS.txt
├── docs/
│   ├── en/                    Panduan bahasa Inggris
│   ├── id/                    Panduan Bahasa Indonesia
│   ├── wiring/                Diagram wiring (PNG, PDF, SVG)
│   └── images/                Tangkapan layar dan render
├── enclosure/                 STL, 3MF (siap slice) dan STEP (bisa diedit)
├── platformio.ini             Build PlatformIO (3 environment)
└── .github/workflows/         GitHub Actions: mengompilasi file .bin
```

## Diagram wiring

| Versi 1 — OLED 1,3" | Versi 2 — TFT 1,8" (38 pin) | Versi 2 — TFT 1,8" (30 pin) |
|---|---|---|
| [![](docs/wiring/Green_ESP32SDR_wiring_OLED13.png)](docs/wiring/Green_ESP32SDR_wiring_OLED13.pdf) | [![](docs/wiring/Green_ESP32SDR_wiring_TFT18_38pin.png)](docs/wiring/Green_ESP32SDR_wiring_TFT18_38pin.pdf) | [![](docs/wiring/Green_ESP32SDR_wiring_TFT18_30pin.png)](docs/wiring/Green_ESP32SDR_wiring_TFT18_30pin.pdf) |

## Kompilasi dari kode sumber

- **Arduino IDE:** paket board **esp32 by Espressif 2.0.17** (versi 3.x tidak bisa), board **ESP32 Dev Module**, partisi **No OTA (2MB APP/2MB SPIFFS)**, library **LovyanGFX** (TFT) atau **U8g2** (OLED). Pilih versinya di `config.h`. Rinciannya ada di panduan rakit.
- **PlatformIO:** `pio run -e oled13`, `pio run -e tft18`, atau `pio run -e tft18_30pin`.

File di `bin/` dikompilasi dengan Arduino-ESP32 2.0.17 dan GCC 8.4.0 (esp-2021r2-patch5), LovyanGFX 1.1.16, dan U8g2 2.35.30.

## Status

Firmware v3.0. Kedua versi sudah diuji coba di perangkat asli: lihat [video demo](#video-demo). Versi TFT berjalan pada ESP32-WROOM-32D DevKitC dengan modul TFT 1,8" + EC11. Laporkan apa pun yang tidak berjalan di bagian Issues, beserta foto rakitan Anda.

## Kredit

- Sumber asli: **ESPica32** (kiwi-radio-mini)
- Diedit dan dikembangkan oleh **Haikal YG3FSL**
- Library: [Arduino-ESP32](https://github.com/espressif/arduino-esp32), [LovyanGFX](https://github.com/lovyan03/LovyanGFX), [U8g2](https://github.com/olikraus/u8g2)
- Terima kasih kepada proyek KiwiSDR dan semua pemilik KiwiSDR yang menjaga penerimanya tetap online untuk umum.

73 de YG3FSL
