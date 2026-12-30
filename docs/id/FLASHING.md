# Panduan flashing

🇬🇧 [English version](../en/FLASHING.md) · [← Kembali ke README](../../README.id.md)

## File yang mana?

Semua file ada di folder [`bin/`](../../bin/).

| Rakitan Anda | Pemasangan pertama (alamat `0x0`) | Update, pengaturan tetap (alamat `0x10000`) |
|---|---|---|
| Versi 1 — OLED 1,3" | `Green_ESP32SDR_v3.0_OLED13_full.bin` | `Green_ESP32SDR_v3.0_OLED13_app.bin` |
| Versi 2 — TFT 1,8", DevKitC 38 pin | `Green_ESP32SDR_v3.0_TFT18_38pin_full.bin` | `Green_ESP32SDR_v3.0_TFT18_38pin_app.bin` |
| Versi 2 — TFT 1,8", DevKit V1 30 pin | `Green_ESP32SDR_v3.0_TFT18_30pin_full.bin` | `Green_ESP32SDR_v3.0_TFT18_30pin_app.bin` |

- **`full.bin`** berisi bootloader, tabel partisi, dan firmware. Tulis di **`0x0`**. File ini juga **menghapus WiFi, server, dan pengaturan yang tersimpan**.
- **`app.bin`** hanya firmware. Tulis di **`0x10000`** untuk meng-update ESP32 yang sudah menjalankan Green ESP32SDR tanpa menghapus pengaturannya.

Semua file untuk ESP32 4 MB (WROOM-32 / 32D), DIO, 80 MHz. Periksa file unduhan dengan [`SHA256SUMS.txt`](../../bin/SHA256SUMS.txt): `sha256sum FILE` (Linux/macOS) atau `certutil -hashfile FILE SHA256` (Windows).

Komputer Anda butuh driver USB papan: **CP210x** atau **CH340**, sesuai chip di dekat soket USB.

## Cara A — lewat browser (paling mudah)

Bisa di Chrome atau Edge pada komputer.

1. Buka web flasher Espressif: **https://espressif.github.io/esptool-js/**
2. Baudrate **921600**, klik **Connect**, lalu pilih port serial ESP32.
3. *Flash Address* **`0x0`**, pilih file `full.bin`.
4. Klik **Program** dan tunggu sampai 100 %.
5. Tekan tombol **EN / RST** di ESP32.

Jika tidak tersambung, tahan **BOOT** saat klik Connect, atau coba baudrate lebih rendah (460800).

## Cara B — esptool (Windows, macOS, Linux)

```bash
pip install esptool
# pemasangan pertama (juga menghapus pengaturan lama)
esptool.py --chip esp32 --port COM5 --baud 921600 write_flash 0x0 Green_ESP32SDR_v3.0_TFT18_38pin_full.bin
# update, pengaturan tetap
esptool.py --chip esp32 --port COM5 --baud 921600 write_flash 0x10000 Green_ESP32SDR_v3.0_TFT18_38pin_app.bin
```

Ganti `COM5` dengan port Anda (`/dev/ttyUSB0` di Linux, `/dev/cu.usbserial-…` di macOS). Jika ESP32 berperilaku aneh setelah flashing, jalankan sekali `esptool.py --chip esp32 erase_flash` lalu flash `full.bin` lagi.

## Cara C — Espressif Flash Download Tool (Windows)

1. Unduh *Flash Download Tools* dari situs Espressif lalu jalankan.
2. ChipType **ESP32**, WorkMode **Develop**, LoadMode **UART**.
3. Baris pertama: centang, pilih `full.bin`, alamat **`0x0`**.
4. SPI SPEED **80MHz**, SPI MODE **DIO**, centang **DoNotChgBin**.
5. Pilih port COM, BAUD 921600, klik **START**.

## Kompilasi sendiri

Lihat panduan rakit: [Versi 1](BUILD_OLED13.md#3-firmware) · [Versi 2](BUILD_TFT18.md#3-firmware). Repository ini juga punya pengaturan [PlatformIO](../../platformio.ini) dan workflow GitHub Actions yang mengompilasi ketiga file.
