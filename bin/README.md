# Firmware files / File firmware

| File | Version / Versi | Address / Alamat |
|---|---|---|
| `Green_ESP32SDR_v3.0_OLED13_full.bin` | Version 1 — OLED 1.3" | `0x0` |
| `Green_ESP32SDR_v3.0_OLED13_app.bin` | Version 1 — OLED 1.3" (update) | `0x10000` |
| `Green_ESP32SDR_v3.0_TFT18_38pin_full.bin` | Version 2 — TFT 1.8", DevKitC 38 pin | `0x0` |
| `Green_ESP32SDR_v3.0_TFT18_38pin_app.bin` | Version 2 — TFT 1.8", DevKitC 38 pin (update) | `0x10000` |
| `Green_ESP32SDR_v3.0_TFT18_30pin_full.bin` | Version 2 — TFT 1.8", DevKit V1 30 pin | `0x0` |
| `Green_ESP32SDR_v3.0_TFT18_30pin_app.bin` | Version 2 — TFT 1.8", DevKit V1 30 pin (update) | `0x10000` |

**EN:** `full.bin` = first install at `0x0` (erases saved WiFi, servers and settings). `app.bin` = update at `0x10000` (keeps settings). ESP32 4 MB, DIO, 80 MHz. How to flash: [docs/en/FLASHING.md](../docs/en/FLASHING.md)

**ID:** `full.bin` = pemasangan pertama di `0x0` (menghapus WiFi, server, dan pengaturan tersimpan). `app.bin` = update di `0x10000` (pengaturan tetap). ESP32 4 MB, DIO, 80 MHz. Cara flash: [docs/id/FLASHING.md](../docs/id/FLASHING.md)

Built with / Dikompilasi dengan: Arduino-ESP32 2.0.17, GCC 8.4.0 (esp-2021r2-patch5), LovyanGFX 1.1.16, U8g2 2.35.30. Checksums: [SHA256SUMS.txt](SHA256SUMS.txt)
