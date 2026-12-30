# Build guide — Version 2 (TFT 1.8")

🇮🇩 [Versi Bahasa Indonesia](../id/BUILD_TFT18.md) · [← Back to README](../../README.md)

▶ **Demo video:** [youtube.com/shorts/SmVWeEjh-Ec](https://youtube.com/shorts/SmVWeEjh-Ec)

![Wiring TFT 38 pin](../wiring/Green_ESP32SDR_wiring_TFT18_38pin.png)

Diagrams: 38-pin [PDF](../wiring/Green_ESP32SDR_wiring_TFT18_38pin.pdf) · [SVG](../wiring/Green_ESP32SDR_wiring_TFT18_38pin.svg) — 30-pin [PNG](../wiring/Green_ESP32SDR_wiring_TFT18_30pin.png) · [PDF](../wiring/Green_ESP32SDR_wiring_TFT18_30pin.pdf)

## 1. Parts

ESP32-DevKitC 38-pin (WROOM-32D) or DevKit V1 30-pin, the 1.8" TFT + EC11 module, and either a MAX98357A + speaker or a PCM5102A DAC. Full list: [BOM](BOM.md#version-2--tft-18).

The TFT module has one 12-pin header: **GND VCC SCL SDA RES DC CS BLK A B PUSH K0**. The wiring below follows that order, so the wires run side by side and are easy to solder.

## 2a. Wiring — ESP32-DevKitC 38-pin (default)

Board seen from the top, USB on the right. **The TFT module goes to the top row, the audio module to the bottom row.**

| TFT module | ESP32 | | MAX98357A | ESP32 |
|---|---|---|---|---|
| GND | GND (top row, far left) | | LRC | GPIO25 |
| VCC | **3V3** (bottom row, far left) — not 5 V! | | BCLK | GPIO26 |
| SCL | GPIO23 | | DIN | GPIO27 |
| SDA | GPIO22 | | GAIN | leave unconnected |
| RES | GPIO21 (skip TX, RX) | | SD | leave unconnected |
| DC | GPIO19 (skip GND) | | GND | GND (bottom row) |
| CS | GPIO18 | | VIN | **5V** (bottom row, far right) |
| BLK | GPIO5 | | | |
| A | GPIO17 | | Speaker | OUT+ / OUT− of the MAX98357A |
| B | GPIO16 | | | |
| PUSH | GPIO4 | | | |
| K0 | GPIO15 (skip GPIO0, GPIO2) | | | |

- Only the **VCC** wire crosses to the bottom row (3V3), and only the MAX98357A **VIN** moves to the 5V pin. All other wires run straight.
- **Do not use** GPIO0, GPIO2, GPIO12 (boot strapping), TX/RX (serial) or D0–D3, CMD, CLK (flash memory).
- The ESP32-WROOM-32D has no PSRAM, so GPIO16 and GPIO17 are free.

Firmware file: **`bin/Green_ESP32SDR_v3.0_TFT18_38pin_full.bin`**

## 2b. Wiring — ESP32 DevKit V1 30-pin

![Wiring TFT 30 pin](../wiring/Green_ESP32SDR_wiring_TFT18_30pin.png)

| TFT module | ESP32 | | MAX98357A | ESP32 |
|---|---|---|---|---|
| GND / VCC | GND / **3V3** | | LRC / BCLK / DIN | D26 / D27 / D14 |
| SCL / SDA | D15 / D2 | | GAIN / SD | leave unconnected |
| RES / DC / CS | D4 / RX2 (GPIO16) / TX2 (GPIO17) | | GND / VIN | GND / VIN (5V) |
| BLK | D5 | | | |
| A / B / PUSH / K0 | D18 / D19 / D21 / D22 | | | |

Firmware file: **`bin/Green_ESP32SDR_v3.0_TFT18_30pin_full.bin`**

## 2c. Audio option: PCM5102A instead of MAX98357A

Use this for a 3.5 mm headphone or line output (recommended with the enclosure). It takes the same three I2S signals, so the firmware is the same. *This option has not been tested with this firmware yet.*

| PCM5102A | ESP32 38-pin | ESP32 30-pin |
|---|---|---|
| BCK | GPIO26 | D27 |
| LCK (LRCK) | GPIO25 | D26 |
| DIN | GPIO27 | D14 |
| VIN | 5V | VIN (5V) |
| GND | GND | GND |
| SCK | GND (or close the SCK solder bridge) | GND |

On the common purple PCM5102A board, set the solder pads to **FLT = L, DEMP = L, XSMT = H, FMT = L**. Most boards come like this. For the enclosure, wire the L / G / R output pads to a PJ-392 panel jack in the back plate.

## 3. Firmware

Easiest: flash the `full.bin` for your board at address `0x0`, as the [Flashing guide](FLASHING.md) shows.

Or compile it yourself:

1. Install **Arduino IDE 2**, add the board URL `https://espressif.github.io/arduino-esp32/package_esp32_index.json` and install **esp32 by Espressif Systems, version 2.0.17** (3.x does not work).
2. *Library Manager:* install **LovyanGFX** (by lovyan03).
3. Open `firmware/Green_ESP32SDR/Green_ESP32SDR.ino`.
4. In `config.h` set:
   ```c
   #define USE_TFT 1
   #define BOARD_38PIN 1    // 1 = DevKitC 38-pin, 0 = DevKit V1 30-pin
   ```
5. *Tools:* Board **ESP32 Dev Module**, Partition Scheme **No OTA (2MB APP/2MB SPIFFS)**.
6. **Upload.** If it stays at "Connecting…", hold the **BOOT** button until the upload starts.

With PlatformIO: `pio run -e tft18 -t upload` (38-pin) or `pio run -e tft18_30pin -t upload`.

## 4. First boot and screen calibration

1. The screen shows the boot animation in the theme color, then **MODE SETUP**.
2. Join the WiFi **`ESP32SDR-Setup`** (password **`esp32sdr`**), open **`192.168.4.1`**, tap **Pindai** (Scan), choose your WiFi, enter the password, tap **Sambungkan** (Connect).
3. After the restart, open the IP on the screen or **`http://esp32sdr.local`**.

1.8" ST7735 panels differ between batches. If the picture looks wrong, fix it from the web page, card **Tampilan → Kalibrasi layar** (Display → Screen calibration). It applies at once and is saved:

| Symptom | Setting |
|---|---|
| Picture upside down (knob on the wrong side) | **Putar 180°** (Rotate 180°) |
| Orange looks blue, the blue waterfall looks red | **Tukar merah / biru** (Swap red / blue), on by default |
| Edges cut off, or random lines at an edge | **Tipe panel** (Panel type) A (default), B or C: pick the one that fits |
| Inverted colors (white background) | `TFT_INVERT 1` in `config.h` |
| Noisy, broken picture | `TFT_SPI_HZ 20000000` in `config.h`, shorter wires |

Next: [User guide](USER_GUIDE.md) · [Enclosure](ENCLOSURE.md)
