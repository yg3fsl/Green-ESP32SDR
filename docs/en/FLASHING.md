# Flashing guide

🇮🇩 [Versi Bahasa Indonesia](../id/FLASHING.md) · [← Back to README](../../README.md)

## Which file?

All files are in the [`bin/`](../../bin/) folder.

| Your build | First install (address `0x0`) | Update, keeps settings (address `0x10000`) |
|---|---|---|
| Version 1 — OLED 1.3" | `Green_ESP32SDR_v3.0_OLED13_full.bin` | `Green_ESP32SDR_v3.0_OLED13_app.bin` |
| Version 2 — TFT 1.8", DevKitC 38-pin | `Green_ESP32SDR_v3.0_TFT18_38pin_full.bin` | `Green_ESP32SDR_v3.0_TFT18_38pin_app.bin` |
| Version 2 — TFT 1.8", DevKit V1 30-pin | `Green_ESP32SDR_v3.0_TFT18_30pin_full.bin` | `Green_ESP32SDR_v3.0_TFT18_30pin_app.bin` |

- **`full.bin`** contains bootloader, partition table and firmware. Write it at **`0x0`**. It also **erases the saved WiFi, servers and settings**.
- **`app.bin`** is only the firmware. Write it at **`0x10000`** to update an ESP32 that already runs Green ESP32SDR and keep its settings.

All files are for a 4 MB ESP32 (WROOM-32 / 32D), DIO, 80 MHz. Check a download with [`SHA256SUMS.txt`](../../bin/SHA256SUMS.txt): `sha256sum FILE` (Linux/macOS) or `certutil -hashfile FILE SHA256` (Windows).

Your computer needs the USB driver of the board: **CP210x** or **CH340**, depending on the chip next to the USB socket.

## Method A — in the browser (easiest)

Works in Chrome or Edge on a computer.

1. Open Espressif's web flasher: **https://espressif.github.io/esptool-js/**
2. Baudrate **921600**, click **Connect** and choose the ESP32's serial port.
3. *Flash Address* **`0x0`**, choose the `full.bin` file.
4. Click **Program** and wait until it reaches 100 %.
5. Press the **EN / RST** button on the ESP32.

If it does not connect, hold **BOOT** while clicking Connect, or try a lower baudrate (460800).

## Method B — esptool (Windows, macOS, Linux)

```bash
pip install esptool
# first install (also wipes old settings)
esptool.py --chip esp32 --port COM5 --baud 921600 write_flash 0x0 Green_ESP32SDR_v3.0_TFT18_38pin_full.bin
# update, keeps settings
esptool.py --chip esp32 --port COM5 --baud 921600 write_flash 0x10000 Green_ESP32SDR_v3.0_TFT18_38pin_app.bin
```

Replace `COM5` with your port (`/dev/ttyUSB0` on Linux, `/dev/cu.usbserial-…` on macOS). If the ESP32 behaves strangely after flashing, run `esptool.py --chip esp32 erase_flash` once and flash the `full.bin` again.

## Method C — Espressif Flash Download Tool (Windows)

1. Download the *Flash Download Tools* from Espressif's website and start it.
2. ChipType **ESP32**, WorkMode **Develop**, LoadMode **UART**.
3. First line: tick it, choose the `full.bin`, address **`0x0`**.
4. SPI SPEED **80MHz**, SPI MODE **DIO**, tick **DoNotChgBin**.
5. Choose the COM port, BAUD 921600, click **START**.

## Compiling yourself

See the build guides: [Version 1](BUILD_OLED13.md#3-firmware) · [Version 2](BUILD_TFT18.md#3-firmware). The repository also has a [PlatformIO](../../platformio.ini) setup and a GitHub Actions workflow that builds all three files.
