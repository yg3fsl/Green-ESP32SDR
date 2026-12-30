# Bill of materials

🇮🇩 [Versi Bahasa Indonesia](../id/BOM.md) · [← Back to README](../../README.md)

## Version 1 — OLED 1.3"

| # | Part | Qty | Notes |
|---|---|---|---|
| 1 | **ESP32 DevKit** with ESP32-WROOM-32 / 32D | 1 | 30-pin (DevKit V1) or 38-pin (DevKitC). Not ESP32-S2/S3/C3. |
| 2 | **OLED 1.3" 128×64, SH1106, I2C** | 1 | 4 pins: VCC, GND, SCL, SDA. A 0.96" SSD1306 also works (set `OLED_SH1106 0` in `config.h` and compile it yourself). |
| 3 | **Rotary encoder EC11** module (KY-040 style) | 1 | With push switch. Pins: CLK (A), DT (B), SW, +, GND. |
| 4 | **MAX98357A** I2S class-D amplifier module | 1 | 3 W mono. |
| 5 | **Speaker** 4–8 Ω, 2–3 W | 1 | Connect only to OUT+ / OUT− of the MAX98357A. |
| 6 | Jumper wires or perfboard | — | |
| 7 | Micro-USB cable + 5 V / 1 A USB power supply | 1 | |

## Version 2 — TFT 1.8"

| # | Part | Qty | Notes |
|---|---|---|---|
| 1 | **ESP32-DevKitC 38-pin**, ESP32-WROOM-32D | 1 | Default pinout. A DevKit V1 30-pin also works with its own firmware file. |
| 2 | **1.8" TFT + EC11 module** | 1 | ST7735S 128×160 SPI display, EC11 encoder with push, K0 tact switch, 12-pin header (GND VCC SCL SDA RES DC CS BLK A B PUSH K0). PCB 79 × 43 mm, 4 × M3 holes. |
| 3a | **MAX98357A** + speaker 4–8 Ω | 1 | For a built-in speaker. |
| 3b | **PCM5102A** I2S DAC module | 1 | Instead of 3a, for a 3.5 mm headphone / line output. Recommended with the enclosure. |
| 4 | Jumper wires (female–female) or wires soldered to the headers | — | |
| 5 | Micro-USB cable + 5 V / 1 A USB power supply | 1 | |

### Enclosure (optional, Version 2)

| # | Part | Qty | Notes |
|---|---|---|---|
| E1 | Printed **shell** | 1 | PLA or PETG. See [Enclosure guide](ENCLOSURE.md). |
| E2 | Printed **back plate** | 1 | Holds the ESP32 in two rails. |
| E3 | Printed **K0 button cap** | 1 | Orange in the render. |
| E4 | M3 × 8 self-tapping screw (pan head) | 4 | Display module to the front bosses. |
| E5 | M3 × 8 self-tapping screw (countersunk) | 4 | Through the side walls into the back plate posts. |
| E6 | Self-adhesive rubber bumper 12 × 3.5 mm | 4 | Feet. |
| E7 | 3.5 mm panel jack (PJ-392 style, M6 bush) | 1 | Only with the PCM5102A option. |
| — | Filament | ~60 g | All three printed parts together. |

## Why these parts

- **ESP32-WROOM-32 / 32D:** two cores (WiFi + audio on one, display and waterfall on the other) and enough RAM for the audio buffer. Boards with PSRAM (WROVER) also work, but then GPIO16/17 are not free on the 38-pin pinout.
- **MAX98357A:** takes the I2S signal directly, no extra DAC needed, and drives a small speaker.
- **PCM5102A:** a clean line-level output for headphones or an active speaker. It uses the same three I2S signals, so no firmware change should be needed (not yet tested with this firmware).
