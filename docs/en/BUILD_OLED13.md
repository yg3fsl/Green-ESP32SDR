# Build guide — Version 1 (OLED 1.3")

🇮🇩 [Versi Bahasa Indonesia](../id/BUILD_OLED13.md) · [← Back to README](../../README.md)

▶ **Demo video:** [youtube.com/shorts/WT2fB7iHEDc](https://youtube.com/shorts/WT2fB7iHEDc)

![Wiring OLED 1.3"](../wiring/Green_ESP32SDR_wiring_OLED13.png)

Diagram as [PDF](../wiring/Green_ESP32SDR_wiring_OLED13.pdf) · [SVG](../wiring/Green_ESP32SDR_wiring_OLED13.svg)

## 1. Parts

ESP32 DevKit (WROOM-32/32D), OLED 1.3" SH1106 I2C, EC11 / KY-040 encoder module, MAX98357A, speaker 4–8 Ω. Full list: [BOM](BOM.md#version-1--oled-13).

## 2. Wiring

All GPIO numbers are the labels printed on the ESP32 board (D21 = GPIO21, and so on). The same GPIOs exist on the 30-pin and the 38-pin DevKit.

| Module | Pin | ESP32 |
|---|---|---|
| **OLED 1.3"** | VCC | **3V3** |
| | GND | GND |
| | SCL | GPIO22 |
| | SDA | GPIO21 |
| **Encoder EC11** | A (CLK) | GPIO32 |
| | B (DT) | GPIO33 |
| | SW | GPIO27 |
| | + | **3V3** (not 5 V) |
| | GND | GND |
| **MAX98357A** | BCLK | GPIO18 |
| | LRC | GPIO19 |
| | DIN | GPIO23 |
| | VIN | **VIN / 5V** |
| | GND | GND |
| | SD, GAIN | leave unconnected (on, 9 dB) |
| **Speaker** | + / − | OUT+ / OUT− of the MAX98357A |

Notes:

1. Connect all GNDs together.
2. The encoder "+" goes to 3V3, never 5 V: the ESP32 inputs are not 5 V tolerant.
3. The speaker goes only between OUT+ and OUT−. Neither side may touch GND (the MAX98357A output is bridged).
4. If the frequency moves the wrong way when you turn the knob, swap the A (CLK) and B (DT) wires.
5. Keep the I2S wires (BCLK, LRC, DIN) short, under about 15 cm.

## 3. Firmware

Easiest: flash **`bin/Green_ESP32SDR_v3.0_OLED13_full.bin`** at address `0x0`, as the [Flashing guide](FLASHING.md) shows.

Or compile it yourself:

1. Install **Arduino IDE 2**.
2. *File → Preferences → Additional boards manager URLs:* `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
3. *Boards Manager:* install **esp32 by Espressif Systems, version 2.0.17**. Version 3.x does not compile this sketch.
4. *Library Manager:* install **U8g2** (by oliver).
5. Open `firmware/Green_ESP32SDR/Green_ESP32SDR.ino`.
6. In `config.h` set:
   ```c
   #define USE_TFT 0        // OLED version
   #define OLED_SH1106 1    // 1 = SH1106 (1.3"), 0 = SSD1306 (0.96")
   ```
7. *Tools:* Board **ESP32 Dev Module**, Partition Scheme **No OTA (2MB APP/2MB SPIFFS)**, Upload Speed 921600.
8. Click **Upload**. If it stays at "Connecting…", hold the **BOOT** button on the ESP32 until the upload starts.

With PlatformIO: `pio run -e oled13 -t upload`.

## 4. First boot

1. The screen shows the boot animation and then **MODE SETUP**. (The screen and web texts are in Indonesian. The English words are given in brackets here.)
2. On your phone, join the WiFi **`ESP32SDR-Setup`** (password **`esp32sdr`**) and open **`192.168.4.1`**.
3. Tap **Pindai** (Scan), pick your home WiFi, type the password and tap **Sambungkan** (Connect). The radio tests the connection first, saves it and restarts. If it fails, the reason is shown.
4. Open the web page at the IP on the screen or at **`http://esp32sdr.local`** and add your favourite KiwiSDR servers.

Next: [User guide](USER_GUIDE.md).

## Checks if something is wrong

| Symptom | Check |
|---|---|
| Black OLED | VCC on 3V3, SDA/SCL not swapped, I2C address 0x3C. For an SSD1306 set `OLED_SH1106 0`. |
| Garbled OLED, shifted by 2 pixels | You have an SSD1306 but the firmware is set for SH1106, or the other way round. |
| No sound | MAX98357A VIN on 5 V, BCLK/LRC/DIN not swapped, speaker on OUT+ / OUT−. |
| Knob does nothing | Encoder "+" on 3V3 and GND connected. |
