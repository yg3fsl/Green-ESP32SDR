# Green ESP32SDR

[![GitHub stars](https://img.shields.io/github/stars/yg3fsl/Green-ESP32SDR?style=flat&color=2ea043)](https://github.com/yg3fsl/Green-ESP32SDR/stargazers) [![Forks](https://img.shields.io/github/forks/yg3fsl/Green-ESP32SDR?style=flat)](https://github.com/yg3fsl/Green-ESP32SDR/forks) [![Last commit](https://img.shields.io/github/last-commit/yg3fsl/Green-ESP32SDR)](https://github.com/yg3fsl/Green-ESP32SDR/commits/main) [![Hits](https://hits.sh/github.com/yg3fsl/Green-ESP32SDR.svg?label=views)](https://hits.sh/github.com/yg3fsl/Green-ESP32SDR/)

**A standalone IP SDR monitor based on the ESP32.**
It connects over WiFi to any public [KiwiSDR](http://kiwisdr.com/) receiver, plays the audio through a small I2S amplifier or DAC, and shows frequency, mode, S-meter (and a live waterfall on the TFT version) on its own screen. After the first WiFi setup it needs no PC and no phone: tune it with the knob like a real radio.

🌐 **Website:** [yg3fsl.github.io/Green-ESP32SDR](https://yg3fsl.github.io/Green-ESP32SDR/) · 📦 **Download firmware:** [bin/](bin/)

🇮🇩 **[Baca dalam Bahasa Indonesia → README.id.md](README.id.md)**

| Version 1 — OLED 1.3" | Version 2 — TFT 1.8" + enclosure |
|---|---|
| ![OLED screens](docs/images/oled13_screens.png) | ![TFT screens](docs/images/tft18_screens.png) |

![3D-printed enclosure](docs/images/enclosure_render.png)


Case For 1,3 inch pocket : buy me a coffee please :)   https://cults3d.com/:5605124

---

## Demo videos

Test runs on real hardware (click to play on YouTube):

| Version 1 — OLED 1.3" | Version 2 — TFT 1.8" |
|---|---|
| [![Green ESP32SDR OLED 1.3 test video](https://img.youtube.com/vi/WT2fB7iHEDc/hqdefault.jpg)](https://youtube.com/shorts/WT2fB7iHEDc) | [![Green ESP32SDR TFT 1.8 test video](https://img.youtube.com/vi/SmVWeEjh-Ec/hqdefault.jpg)](https://youtube.com/shorts/SmVWeEjh-Ec) |
| [▶ youtube.com/shorts/WT2fB7iHEDc](https://youtube.com/shorts/WT2fB7iHEDc) | [▶ youtube.com/shorts/SmVWeEjh-Ec](https://youtube.com/shorts/SmVWeEjh-Ec) |

## Two versions, one firmware

| | **Version 1 — OLED 1.3"** | **Version 2 — TFT 1.8"** |
|---|---|---|
| Display | 1.3" OLED SH1106, 128×64, I2C | 1.8" TFT ST7735S, 128×160 (landscape), SPI, on a module with EC11 + K0 |
| Controls | EC11 / KY-040 rotary encoder | EC11 encoder + K0 button (on the module) |
| S-meter | Scaled S1…S9 / +20…+60 with peak hold | Same, colored, +dB zone in red |
| Waterfall | — | Yes, standard SDR colors, ±3.6 kHz up to ±117 kHz |
| Look | Monochrome | Orange or green phosphor theme |
| ESP32 board | DevKit 30 or 38 pin | DevKitC 38 pin (default) or DevKit V1 30 pin |
| Ready-made firmware | `Green_ESP32SDR_v3.0_OLED13_full.bin` | `…_TFT18_38pin_full.bin` / `…_TFT18_30pin_full.bin` |
| Enclosure | — | 3D-printed, 88 × 52 × 50 mm (STL / 3MF / STEP) |

Both versions are built from the same source code (`firmware/Green_ESP32SDR`). The display type and the board pinout are chosen at compile time.

## Features

- **KiwiSDR client on the ESP32:** audio over WebSocket (port 8073), LSB / USB / AM / CW / NBFM, ADPCM, adaptive audio buffer.
- **Up to 10 saved KiwiSDR servers**, chosen from the knob or from the web page.
- **Bands:** 160 m … 10 m amateur bands, WWV 10 MHz, plus 11 m (AM 27.185 / USB 27.555).
- **Built-in web page** (`http://esp32sdr.local`): tuning, mode, step, volume, band, server list, WiFi scan & connect with the reason when it fails, display settings, diagnostics.
- **WiFi setup portal:** on first boot it opens the hotspot `ESP32SDR-Setup`.
- **TFT version:** 7-segment rig-style dial, narrow waterfall from the Kiwi (`W/F` stream, ~5 KB RAM), two layouts (with waterfall / full big dial), orange or green phosphor theme, K0 button (click = next band, hold = mute), screen calibration from the web page, UTC clock (NTP).

## Quick start

1. **Pick your version** and buy the parts → [Bill of materials](docs/en/BOM.md)
2. **Wire it** → [Build guide – Version 1 (OLED 1.3")](docs/en/BUILD_OLED13.md) · [Build guide – Version 2 (TFT 1.8")](docs/en/BUILD_TFT18.md)
3. **Flash the ready-made .bin** from the [`bin/`](bin/) folder → [Flashing guide](docs/en/FLASHING.md)
4. **First boot:** join the WiFi `ESP32SDR-Setup` (password `esp32sdr`), open `192.168.4.1`, choose your home WiFi → [User guide](docs/en/USER_GUIDE.md)
5. *(Version 2, optional)* **Print the enclosure** → [Enclosure guide](docs/en/ENCLOSURE.md)

## Repository layout

```
Green-ESP32SDR/
├── firmware/Green_ESP32SDR/   Arduino sketch (open Green_ESP32SDR.ino)
├── bin/                       Ready-made firmware images + SHA256SUMS.txt
├── docs/
│   ├── en/                    English guides
│   ├── id/                    Panduan Bahasa Indonesia
│   ├── wiring/                Wiring diagrams (PNG, PDF, SVG)
│   └── images/                Screenshots and renders
├── enclosure/                 STL, 3MF (ready to slice) and STEP (editable)
├── platformio.ini             PlatformIO build (3 environments)
└── .github/workflows/         GitHub Actions: builds the .bin files
```

## Wiring diagrams

| Version 1 — OLED 1.3" | Version 2 — TFT 1.8" (38 pin) | Version 2 — TFT 1.8" (30 pin) |
|---|---|---|
| [![](docs/wiring/Green_ESP32SDR_wiring_OLED13.png)](docs/wiring/Green_ESP32SDR_wiring_OLED13.pdf) | [![](docs/wiring/Green_ESP32SDR_wiring_TFT18_38pin.png)](docs/wiring/Green_ESP32SDR_wiring_TFT18_38pin.pdf) | [![](docs/wiring/Green_ESP32SDR_wiring_TFT18_30pin.png)](docs/wiring/Green_ESP32SDR_wiring_TFT18_30pin.pdf) |

## Building from source

- **Arduino IDE:** board package **esp32 by Espressif 2.0.17** (3.x does not work), board **ESP32 Dev Module**, partition **No OTA (2MB APP/2MB SPIFFS)**, library **LovyanGFX** (TFT) or **U8g2** (OLED). Choose the version in `config.h`. Details in the build guides.
- **PlatformIO:** `pio run -e oled13`, `pio run -e tft18` or `pio run -e tft18_30pin`.

The files in `bin/` were compiled with Arduino-ESP32 2.0.17 and GCC 8.4.0 (esp-2021r2-patch5), LovyanGFX 1.1.16 and U8g2 2.35.30.

## Status

Firmware v3.0. Both versions have been tried on real hardware: see the [demo videos](#demo-videos). The TFT version runs on an ESP32-WROOM-32D DevKitC with the 1.8" TFT + EC11 module. Please report anything that does not work in the Issues, together with photos of your build.

## Credits

- Original source: **ESPica32** (kiwi-radio-mini)
- Edited and developed by **Haikal YG3FSL**
- Libraries: [Arduino-ESP32](https://github.com/espressif/arduino-esp32), [LovyanGFX](https://github.com/lovyan03/LovyanGFX), [U8g2](https://github.com/olikraus/u8g2)
- Thanks to the KiwiSDR project and to every KiwiSDR owner who keeps a public receiver online.

73 de YG3FSL
