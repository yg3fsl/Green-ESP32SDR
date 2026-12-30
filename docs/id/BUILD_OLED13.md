# Panduan rakit — Versi 1 (OLED 1,3")

🇬🇧 [English version](../en/BUILD_OLED13.md) · [← Kembali ke README](../../README.id.md)

▶ **Video uji coba:** [youtube.com/shorts/WT2fB7iHEDc](https://youtube.com/shorts/WT2fB7iHEDc)

![Wiring OLED 1,3"](../wiring/Green_ESP32SDR_wiring_OLED13.png)

Diagram dalam [PDF](../wiring/Green_ESP32SDR_wiring_OLED13.pdf) · [SVG](../wiring/Green_ESP32SDR_wiring_OLED13.svg)

## 1. Komponen

ESP32 DevKit (WROOM-32/32D), OLED 1,3" SH1106 I2C, modul encoder EC11 / KY-040, MAX98357A, speaker 4–8 Ω. Daftar lengkap: [Daftar komponen](BOM.md#versi-1--oled-13).

## 2. Wiring

Semua nomor GPIO adalah label yang tercetak di papan ESP32 (D21 = GPIO21, dan seterusnya). GPIO yang sama ada di DevKit 30 pin maupun 38 pin.

| Modul | Pin | ESP32 |
|---|---|---|
| **OLED 1,3"** | VCC | **3V3** |
| | GND | GND |
| | SCL | GPIO22 |
| | SDA | GPIO21 |
| **Encoder EC11** | A (CLK) | GPIO32 |
| | B (DT) | GPIO33 |
| | SW | GPIO27 |
| | + | **3V3** (bukan 5 V) |
| | GND | GND |
| **MAX98357A** | BCLK | GPIO18 |
| | LRC | GPIO19 |
| | DIN | GPIO23 |
| | VIN | **VIN / 5V** |
| | GND | GND |
| | SD, GAIN | biarkan kosong (aktif, 9 dB) |
| **Speaker** | + / − | OUT+ / OUT− MAX98357A |

Catatan:

1. Satukan semua GND.
2. "+" encoder ke 3V3, jangan ke 5 V: input ESP32 tidak tahan 5 V.
3. Speaker hanya di antara OUT+ dan OUT−. Kedua sisinya tidak boleh menyentuh GND (keluaran MAX98357A model bridge).
4. Jika frekuensi bergerak terbalik saat knob diputar, tukar kabel A (CLK) dan B (DT).
5. Usahakan kabel I2S (BCLK, LRC, DIN) pendek, di bawah ±15 cm.

## 3. Firmware

Paling mudah: flash **`bin/Green_ESP32SDR_v3.0_OLED13_full.bin`** di alamat `0x0`, seperti di [Panduan flashing](FLASHING.md).

Atau kompilasi sendiri:

1. Pasang **Arduino IDE 2**.
2. *File → Preferences → Additional boards manager URLs:* `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
3. *Boards Manager:* pasang **esp32 by Espressif Systems, versi 2.0.17**. Versi 3.x tidak bisa mengompilasi sketch ini.
4. *Library Manager:* pasang **U8g2** (oleh oliver).
5. Buka `firmware/Green_ESP32SDR/Green_ESP32SDR.ino`.
6. Di `config.h` isi:
   ```c
   #define USE_TFT 0        // versi OLED
   #define OLED_SH1106 1    // 1 = SH1106 (1,3"), 0 = SSD1306 (0,96")
   ```
7. *Tools:* Board **ESP32 Dev Module**, Partition Scheme **No OTA (2MB APP/2MB SPIFFS)**, Upload Speed 921600.
8. Klik **Upload**. Jika tertahan di "Connecting…", tahan tombol **BOOT** di ESP32 sampai upload mulai.

Dengan PlatformIO: `pio run -e oled13 -t upload`.

## 4. Booting pertama

1. Layar menampilkan animasi booting lalu **MODE SETUP**.
2. Dari HP, sambung ke WiFi **`ESP32SDR-Setup`** (password **`esp32sdr`**) lalu buka **`192.168.4.1`**.
3. Tekan **Pindai**, pilih WiFi rumah, isi password, lalu **Sambungkan**. Radio menguji koneksi dulu, menyimpannya, lalu restart. Jika gagal, penyebabnya ditampilkan.
4. Buka halaman web di IP yang tampil di layar atau di **`http://esp32sdr.local`**, lalu tambahkan server KiwiSDR favorit Anda.

Berikutnya: [Panduan pemakaian](USER_GUIDE.md).

## Pemeriksaan jika ada masalah

| Gejala | Periksa |
|---|---|
| OLED gelap | VCC di 3V3, SDA/SCL tidak tertukar, alamat I2C 0x3C. Untuk SSD1306 isi `OLED_SH1106 0`. |
| OLED acak, bergeser 2 piksel | Anda memakai SSD1306 tetapi firmware diatur untuk SH1106, atau sebaliknya. |
| Tidak ada suara | VIN MAX98357A di 5 V, BCLK/LRC/DIN tidak tertukar, speaker di OUT+ / OUT−. |
| Knob tidak berfungsi | "+" encoder di 3V3 dan GND tersambung. |
