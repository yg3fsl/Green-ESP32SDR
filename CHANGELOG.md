# Changelog / Catatan perubahan

## v3.0 — Green ESP32SDR

**EN**
- New Version 2 with the 1.8" TFT + EC11 module (ST7735S 128×160, landscape): 7-segment dial, colored S-meter with red +dB zone, UTC clock.
- Narrow waterfall from the KiwiSDR (`W/F` stream): standard SDR colors, width ±3.6 kHz up to ±117 kHz, four speeds, auto-pause when the audio drops out.
- Two TFT layouts (with waterfall / full big dial), orange or green phosphor theme for screen and web page.
- K0 button: click = next band, hold = mute.
- Screen calibration from the web page (rotate 180°, swap red/blue, panel type A/B/C).
- Wiring for ESP32-DevKitC 38-pin (default) and DevKit V1 30-pin, laid out for straight soldering.
- 3D-printed enclosure (88 × 52 × 50 mm).
- Version 1 (OLED 1.3") still supported from the same source.

**ID**
- Versi 2 baru dengan modul TFT 1,8" + EC11 (ST7735S 128×160, horizontal): dial 7-segmen, S-meter berwarna dengan zona +dB merah, jam UTC.
- Waterfall sempit dari KiwiSDR (aliran `W/F`): warna standar SDR, lebar ±3,6 kHz sampai ±117 kHz, empat kecepatan, jeda otomatis bila audio putus.
- Dua tata letak TFT (dengan waterfall / full dial besar), tema fosfor oranye atau hijau untuk layar dan web.
- Tombol K0: klik = band berikutnya, tahan = mute.
- Kalibrasi layar dari web (putar 180°, tukar merah/biru, tipe panel A/B/C).
- Wiring untuk ESP32-DevKitC 38 pin (bawaan) dan DevKit V1 30 pin, disusun agar soldernya lurus.
- Enclosure cetak 3D (88 × 52 × 50 mm).
- Versi 1 (OLED 1,3") tetap didukung dari kode sumber yang sama.

## v2.x — OLED

**EN:** Modern web interface in Indonesian, WiFi scan and connect with the failure reason, SSB-style S-meter with scale on the OLED, new boot animation, knob menu for step / mode / volume / band / server, 11 m presets, green phosphor web theme.

**ID:** Antarmuka web modern berbahasa Indonesia, pindai dan sambung WiFi beserta penyebab gagal, S-meter berskala ala radio SSB di OLED, animasi booting baru, menu knob untuk step / mode / volume / band / server, preset 11 m, tema web fosfor hijau.

## v1 — ESPica32

**EN:** Original KiwiSDR receiver for ESP32 with OLED and one encoder (kiwi-radio-mini by ESPica32).

**ID:** Penerima KiwiSDR asli untuk ESP32 dengan OLED dan satu encoder (kiwi-radio-mini oleh ESPica32).
