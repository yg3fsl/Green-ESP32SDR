# Daftar komponen

🇬🇧 [English version](../en/BOM.md) · [← Kembali ke README](../../README.id.md)

## Versi 1 — OLED 1,3"

| # | Komponen | Jml | Catatan |
|---|---|---|---|
| 1 | **ESP32 DevKit** dengan ESP32-WROOM-32 / 32D | 1 | 30 pin (DevKit V1) atau 38 pin (DevKitC). Bukan ESP32-S2/S3/C3. |
| 2 | **OLED 1,3" 128×64, SH1106, I2C** | 1 | 4 pin: VCC, GND, SCL, SDA. OLED 0,96" SSD1306 juga bisa (isi `OLED_SH1106 0` di `config.h` lalu kompilasi sendiri). |
| 3 | Modul **rotary encoder EC11** (model KY-040) | 1 | Dengan tombol tekan. Pin: CLK (A), DT (B), SW, +, GND. |
| 4 | Modul amplifier I2S kelas D **MAX98357A** | 1 | 3 W mono. |
| 5 | **Speaker** 4–8 Ω, 2–3 W | 1 | Sambungkan hanya ke OUT+ / OUT− MAX98357A. |
| 6 | Kabel jumper atau PCB lubang | — | |
| 7 | Kabel micro-USB + adaptor USB 5 V / 1 A | 1 | |

## Versi 2 — TFT 1,8"

| # | Komponen | Jml | Catatan |
|---|---|---|---|
| 1 | **ESP32-DevKitC 38 pin**, ESP32-WROOM-32D | 1 | Susunan pin bawaan. DevKit V1 30 pin juga bisa dengan file firmware-nya sendiri. |
| 2 | **Modul TFT 1,8" + EC11** | 1 | Layar SPI ST7735S 128×160, encoder EC11 dengan tombol, tombol K0, header 12 pin (GND VCC SCL SDA RES DC CS BLK A B PUSH K0). PCB 79 × 43 mm, 4 lubang M3. |
| 3a | **MAX98357A** + speaker 4–8 Ω | 1 | Untuk speaker di dalam. |
| 3b | Modul DAC I2S **PCM5102A** | 1 | Pengganti 3a, untuk keluaran headphone / line 3,5 mm. Disarankan bersama enclosure. |
| 4 | Kabel jumper (female–female) atau kabel yang disolder ke header | — | |
| 5 | Kabel micro-USB + adaptor USB 5 V / 1 A | 1 | |

### Enclosure (opsional, Versi 2)

| # | Komponen | Jml | Catatan |
|---|---|---|---|
| E1 | **Cangkang** cetak 3D | 1 | PLA atau PETG. Lihat [Panduan enclosure](ENCLOSURE.md). |
| E2 | **Pelat belakang** cetak 3D | 1 | Menahan ESP32 di dua rel. |
| E3 | **Tutup tombol K0** cetak 3D | 1 | Oranye di gambar render. |
| E4 | Sekrup tap M3 × 8 (kepala bulat) | 4 | Modul layar ke tiang panel depan. |
| E5 | Sekrup tap M3 × 8 (kepala benam / countersunk) | 4 | Lewat dinding samping ke tiang pelat belakang. |
| E6 | Karet kaki tempel 12 × 3,5 mm | 4 | Kaki. |
| E7 | Jack panel 3,5 mm (model PJ-392, ulir M6) | 1 | Hanya untuk pilihan PCM5102A. |
| — | Filamen | ±60 g | Ketiga bagian cetak sekaligus. |

## Alasan pemilihan komponen

- **ESP32-WROOM-32 / 32D:** dua core (WiFi + audio di satu core, layar dan waterfall di core lain) dan RAM cukup untuk buffer audio. Papan dengan PSRAM (WROVER) juga bisa, tetapi GPIO16/17 tidak bebas pada susunan pin 38 pin.
- **MAX98357A:** menerima sinyal I2S langsung tanpa DAC tambahan, dan bisa menggerakkan speaker kecil.
- **PCM5102A:** keluaran level line yang bersih untuk headphone atau speaker aktif. Memakai tiga sinyal I2S yang sama, jadi firmware seharusnya tidak perlu diubah (belum diuji dengan firmware ini).
