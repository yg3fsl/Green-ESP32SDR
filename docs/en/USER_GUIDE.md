# User guide

🇮🇩 [Versi Bahasa Indonesia](../id/USER_GUIDE.md) · [← Back to README](../../README.md)

The texts on the screen and on the web page are in Indonesian. Where it helps, this guide gives the Indonesian word first and the English meaning in brackets.

## How it works

Green ESP32SDR does not receive radio signals itself. It is an **IP SDR monitor**: it logs on to a KiwiSDR receiver on the internet (or in your local network) the same way a web browser does, over a WebSocket on port 8073, asks for audio at the frequency and mode you choose, and plays that audio. The TFT version also asks the same KiwiSDR for its waterfall data. To the KiwiSDR it counts as one listener.

Public KiwiSDR receivers are listed on **http://rx.linkfanel.net** and **http://kiwisdr.com/public/**. Please respect each owner's time limits and number of channels.

## First boot (WiFi setup)

1. With no saved WiFi, the radio starts in **MODE SETUP** and opens the hotspot **`ESP32SDR-Setup`** (password **`esp32sdr`**).
2. Join it with a phone or laptop and open **`192.168.4.1`** (most phones open it by themselves).
3. **Pindai** (Scan) lists nearby networks with their signal. Pick yours, enter the password, tap **Sambungkan** (Connect).
4. The radio tests the connection. If it works, it saves it and restarts. If it fails, it says why: wrong password, network not found, no IP address from the router, and so on.
5. After the restart the screen shows the web address for a few seconds: the IP and **`esp32sdr.local`**.

To get back into setup mode later: **hold the encoder button while powering on**.

## Adding KiwiSDR servers

On the web page, card **Server KiwiSDR**: enter the host or IP (for example `kiwi.example.com`), port (usually `8073`), an optional display name and the password if the receiver has one. Up to 10 servers are saved. **Pakai** (Use) connects to a server, **Hapus** (Delete) removes it. You can also choose servers from the knob (see below).

Only `ws://` KiwiSDR addresses work (no TLS / `https`).

## Controls

| Action | Function |
|---|---|
| Turn the knob | Changes the active function (frequency by default) |
| Click the knob | Next function: **Frequency → Step → Mode → Volume → Band → Server → Frequency** |
| Click while on Server | Connects to the selected server |
| Long press (0.6 s) | Back to frequency tuning (on Server: cancel) |
| Very long press (2 s) | Shows the web address |
| **K0 click** (TFT version) | **Next band** |
| **K0 hold 0.7 s** (TFT version) | **Mute / unmute** (the volume box turns red "MUTE") |

After 6 seconds without touching the knob it goes back to frequency tuning.

- **Steps:** 10 Hz, 100 Hz, 1 kHz, 5 kHz, 10 kHz
- **Modes:** LSB, USB, AM, CW, FM (NBFM)
- **Bands:** 160 m, 80 m, 40 m, WWV 10 MHz, 30 m, 20 m, 17 m, 15 m, 12 m, 11 m AM (27.185), 11 m USB (27.555), 10 m

## The screen

**Version 1 (OLED):** top line with mode, step and volume (the active one is highlighted), WiFi signal; the frequency in large digits; S-meter scale S1…S9 / +20…+60 with bar and peak hold; bottom line with S value, server name and dBm. When Band or Server is active, the bottom line turns into a ◂ ▸ selector.

**Version 2 (TFT):** top bar with RX, mode, step, volume, waterfall state, Kiwi state and WiFi signal; 7-segment dial with band, S value and dBm on the right; S-meter with the +dB zone in red; waterfall; bottom bar with server name and UTC clock. Two layouts, chosen on the web page:

- **Dengan waterfall** (With waterfall, default)
- **Full (dial besar)**: big dial, thick S-meter and big S / dBm readout, no waterfall

Two themes for screen and web page: **Oranye** (orange phosphor, default) and **Hijau** (green phosphor).

## Waterfall (TFT version)

- Comes from a second connection to the same KiwiSDR (`/kiwi/<id>/W/F`), with the same ID as the audio, so it counts as one listener.
- **Width** (web page): ±3.6 kHz (default), ±7, ±15, ±30, ±60 up to ±117 kHz (about a whole 40 m band). The kHz scale adapts. A wider view does not cost more RAM or WiFi: the Kiwi always sends 1024 points per line, only the kHz per pixel change.
- **Speed** (web page): Lambat / Sedang / **Cepat** (default) / Maks (slow / medium / fast / max). Faster is smoother but needs more data (max ≈ 23 lines/s, about 24 KB/s). Lower it if the audio drops out.
- **Colors** are standard SDR colors in both themes: dark blue = noise → blue / cyan = weak → green / yellow = medium → orange / red = strong → white = very strong.
- The dotted line in the middle is the tuned frequency, the bar above it is the passband of the mode.
- **WF tidak tersedia** (WF not available): the KiwiSDR refuses or sends no waterfall data (limited by its owner, or an old KiwiSDR firmware). Audio keeps playing.
- **WF dijeda** (WF paused): the audio dropped out 3 times in 60 s, so the waterfall stops for 2 minutes to give the audio priority.

## Web page

Open the IP on the screen or **`http://esp32sdr.local`** in a browser on the same network.

![Web page on a computer](../images/web_desktop.png)

| Card | What it does |
|---|---|
| **Kontrol Radio** (Radio control) | Frequency, S-meter, − / + / **Tala** (Tune), mode, step, volume, band. Mouse wheel or arrow keys tune. |
| **Audio & Buffer** | Buffer fill, dropouts, minimum buffer, automatic buffer, ADPCM. |
| **Tampilan** (Display) | Theme, TFT layout, waterfall on/off, speed and width, brightness, mute, **Kalibrasi layar** (Screen calibration). |
| **Server KiwiSDR** | Use, delete and add servers. |
| **Jaringan WiFi** (WiFi network) | Status, reason of the last failure, scan and connect. |
| **Diagnostik** (Diagnostics) | Causes of audio dropouts, restart. |

## Troubleshooting

| Symptom | What to do |
|---|---|
| **WIFI GAGAL** (WiFi failed) on the screen | The reason is shown under it. Check the password, use a 2.4 GHz network (the ESP32 has no 5 GHz). |
| "Menyambung Kiwi…" (Connecting to Kiwi) for a long time | The KiwiSDR may be full, offline or limited. Choose another server. |
| Audio drops out | Choose a KiwiSDR closer to you, lower the waterfall speed, or turn **Buffer otomatis** (automatic buffer) on. |
| No sound but the S-meter moves | Volume, mute (K0 hold), audio wiring. |
| Frequency moves the wrong way | Swap the encoder A and B wires. |
| TFT colors or orientation wrong | See [screen calibration](BUILD_TFT18.md#4-first-boot-and-screen-calibration). |

Serial monitor at 115200 baud shows log messages (`[wf]` for the waterfall).

## Protocol notes

- Audio: `/kiwi/<id>/SND`. Waterfall: `/kiwi/<id>/W/F` (16-byte header + 1024 bins, dBm = value − 255).
- Login: `SET auth t=kiwi p=<password>` (`#` = no password).
