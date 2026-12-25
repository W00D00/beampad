# BeamPad – ESP32 DMX controller in your browser

🇭🇺 Magyarul: [README.hu.md](README.hu.md)

**A standalone DMX light controller for a few cheap parts.** Scenes, shows and effects run on an ESP32, even with every other device switched off. You set everything up and play it live in a web browser on a **phone, tablet or computer** (iPhone, iPad, Android, Windows, Mac, Linux), over the ESP32's own WiFi. Nothing to install on them, no internet.

<img src="docs/img/en-live.jpg" width="200" alt="Live control"> <img src="docs/img/en-pads.jpg" width="200" alt="Pads"> <img src="docs/img/en-effects.jpg" width="200" alt="Effects"> <img src="docs/img/en-shows.jpg" width="200" alt="Shows">

It is a general DMX controller for up to 48 fixtures on one DMX universe, and at its best with moving heads.

## What it can do

**Live control**
- Pan/tilt touch pad (16-bit if the fixture has fine channels), dimmer, color buttons and a slider for every channel
- **Pads**: big colored buttons for scenes, shows, effects and palettes; they stay on, or work only while you hold them
- **Highlight and Locate**: one tap turns the selected lamp white and everything else dark, and brings its head to the middle; made for setting up a stage
- **Faders**: blend scenes into each other by hand (the brighter one wins, HTP), or dim a group of lamps
- **Palettes**: save just a position, a color, a gobo, a focus or a prism; scenes made with a palette follow it when you change it
- **Groups and fans**: select several fixtures with one tap, and spread their beams or colors evenly
- Blackout (without moving the head), Stop, laser button, master dimmer and master speed

**Effects**, timed by **tap tempo** or a BPM you set
- Movement: circle, figure 8, triangle, square, ellipse, wave, sweep, random
- Color: rainbow, color steps, random colors, two colors swapping
- Brightness: chase, pulse, wave
- A movement, a color and a brightness effect **run side by side**, each on its own fixtures, with adjustable size, speed, direction and delay between the fixtures
- **Order of the lamps**: one after another, mirrored from the middle outwards, odd and even, or in pairs

**Scenes and shows**
- Scenes with fade (0–5 s); they store the running effects too
- Shows: scenes chained together with fade and hold times, looping
- **Stepped shows**: steps wait for a big GO button (for a play, for example)
- On power-up: a chosen show, or the **last state**, after a power cut too

**Fixtures**
- Built-in types, your own types, or any of the 1700+ **QLC+ fixture profiles** (`.qxf`)
- **Reverse and limit pan/tilt** per fixture, for lamps that hang upside down or must not point somewhere

**System**
- **Art-Net and sACN (E1.31) input**: QLC+, a lighting desk or other software can control the fixtures over the network
- Firmware update over WiFi, backup and restore (.json), several phones, tablets and computers at once
- Status light on the board, ESP32 status in Settings (temperature, WiFi signal, memory)
- English and Hungarian; **other languages need only a language file** ([how to translate](docs/manual.md#16-language-and-translation))

**What it does not do:** no sound-to-light (you tap the tempo), no physical buttons or faders, no MIDI or OSC, one DMX universe (512 channels), at most 48 fixtures with 32 channels each.

**Every feature in detail, with pictures: [user manual](docs/manual.md) ([PDF](docs/manual.pdf)).**

## The default fixture

13-channel “super mini moving head” (per its manual):
1 Pan · 2 Tilt · 3 Movement speed · 4 Dimmer · 5 Strobe · 6 Red · 7 Green · 8 Blue · 9 White · 10 Laser · 11 Light ring effect · 12 Light ring speed · 13 Macro/mode.
The channel map can be edited freely in Settings for other fixtures. Set the fixture to **d512** (DMX mode) and its address to the configured start address.

---

## 1. Parts

| # | Part | Notes |
|---|------|-------|
| 1 | **ESP32-S3-DevKitC-1 N16R8** (16 MB flash, 8 MB PSRAM) | It must be an ESP32-S3. The classic ESP32 is supported only up to version 1.18.0 |
| 2 | **MAX3485 TTL-to-RS485 module, 3.3 V** | Must be a 3.3 V part. The 5 V MAX485 modules are not reliable at 3.3 V |
| 3 | **XLR socket, female, 3-pin** (e.g. Neutrik NC3FD-L-1) | 5-pin XLR also works, pins 1–3 are the same |
| 4 | 120 Ω resistor, 0.25 W (any tolerance) + a **male** XLR plug | Terminator, only if needed |
| 5 | Power: USB-C phone charger (5 V, ≥ 1 A), *or* a built-in 5 V AC-DC module (e.g. Hi-Link HLK-5M05 / HLK-10M05) | |
| 6 | Enclosure, wires, screws | |

**Isolated module (optional):** the module above connects the ESP32 directly to the DMX line, so a faulty lamp or a voltage difference between power outlets can damage the ESP32. A galvanically isolated 3.3 V RS485 module protects it. This is worth it with several lamps, long cables or at venues you do not know; for one lamp at home it is not necessary. It must handle 250 kbit/s. Modules that switch direction automatically do not need GPIO4. BeamPad has not been tested with an isolated module yet.

---

## 2. Wiring

See **[wiring.svg](wiring.svg)**.

| ESP32 pin | → | RS485 module |
|-----------|---|--------------|
| 3V3 | → | VCC |
| GND | → | GND |
| GPIO17 | → | DI (on modules labelled EN/RXD/TXD: **RXD**) |
| GPIO4 | → | DE **and** RE tied together (on EN/RXD/TXD modules: **EN**) |
| – | | RO: not needed |

| RS485 module | → | XLR socket (female) |
|--------------|---|---------------------|
| A | → | pin 3 (Data+) |
| B | → | pin 2 (Data−) |
| GND | → | pin 1 (ground/shield) |

**Finding the pins on the ESP32-S3-DevKitC-1:** hold the board with the antenna up and the USB-C ports down. In the **left** pin row, counting from the top: 1 = 3V3, 2 = 3V3, 3 = RST, **4 = GPIO4**, 5 = GPIO5, 6 = GPIO6, 7 = GPIO7, 8 = GPIO15, 9 = GPIO16, **10 = GPIO17**. GND is at the bottom of the left row or the top of the right row.

**Power**
- **USB charger (recommended):** plug the charger into the S3's **“COM”** (UART) USB-C port.
- **External 5 V:** +5 V → the **5Vin** pin, GND → **GND**. Never connect 5 V to the 3V3 pin. Disconnect the external supply while the board is plugged into a computer.
- **Built-in AC-DC module:** insulate the mains side properly, use strain relief and a small fuse (e.g. 0.5 A slow).

**DMX chain:** BeamPad → DMX cable → fixture 1 DMX IN → fixture 1 DMX OUT → fixture 2 DMX IN → … BeamPad handles up to 48 fixtures, but one DMX line can carry only 32 devices: with more, use a DMX splitter. A 120 Ω terminator (soldered between pins 2 and 3 of a male XLR plug) goes into the DMX OUT of the last fixture. With one fixture and a short cable it is usually not needed.

> If the fixture does not respond: on EN/RXD/TXD modules make sure GPIO17 goes to **RXD**, then try **swapping A and B**. Module makers do not label these consistently.

---

## 3. Installation: Arduino IDE setup and flashing the ESP32

Tested on Windows and macOS with Arduino IDE 2.3 and the esp32 core 3.x.

### Dependencies – summary

| What | Version | Where |
|------|---------|-------|
| Arduino IDE | 2.x | arduino.cc/en/software |
| esp32 by Espressif Systems (board package) | 3.x (tested: 3.0.7, 3.3.13) | Boards Manager (3.2) |
| ArduinoJson by Benoit Blanchon | 7.x | Library Manager (3.3) |
| Async TCP by ESP32Async | 3.x | Library Manager (3.3) |
| ESP Async WebServer by ESP32Async | 3.x | Library Manager (3.3) |
| Silicon Labs CP210x USB driver | – | only if no port shows up (3.6) |
| Python 3 | – | only if you modify the web UI (web/index.html): `python3 tools/embed.py` |

The built-in libraries (WiFi, LittleFS, ESPmDNS) come with the esp32 package.

### 3.1 Install the Arduino IDE
Download and install **Arduino IDE 2** from https://www.arduino.cc/en/software

### 3.2 Add ESP32 support (once)
1. **File → Preferences…**
2. In **“Additional boards manager URLs”** enter
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
   and click **OK**.
3. Open the **Boards Manager** (second icon in the left sidebar) and search for `esp32`.
4. On the **“esp32 by Espressif Systems”** card pick the **latest 3.x** version (e.g. 3.3.13) and click **INSTALL**. This takes a few minutes.
   ⚠️ Do not pick 4.x – it has not been tested.

### 3.3 Install the libraries (once)
Open the **Library Manager** (third icon, books) and install these three:

| Search for | Exact name and author |
|------------|-----------------------|
| `ArduinoJson` | **ArduinoJson** by Benoit Blanchon (7.x) |
| `Async TCP` | **Async TCP** by **ESP32Async** |
| `ESP Async WebServer` | **ESP Async WebServer** by **ESP32Async** |

⚠️ There are several similarly named libraries (e.g. by *me-no-dev* or *lacamera*). Always pick the one by **ESP32Async**. If asked about dependencies, click **INSTALL ALL**.

### 3.4 Open the project
1. Download the zip from the [latest release](https://github.com/W00D00/beampad/releases/latest) and unzip it.
2. **File → Open…** and open `beampad/beampad.ino`.
   Three tabs appear: `beampad.ino`, `index_html.h`, `main.cpp`.

### 3.5 Board settings (Tools menu)

| Setting | ESP32-S3 (N16R8) |
|---------|------------------|
| Board | **ESP32S3 Dev Module** |
| Flash Size | **16MB (128Mb)** |
| PSRAM | **OPI PSRAM** |
| Partition Scheme | **Minimal SPIFFS (1.9MB APP with OTA/190KB SPIFFS)** |
| USB CDC On Boot | **Disabled** |
| Everything else | default |

⚠️ The **Partition Scheme** matters: without it scenes and settings are not saved.

**Many fixtures?** *Minimal SPIFFS* has room for roughly 30 scenes with 48 fixtures of 10 channels, or for hundreds with a few fixtures. For a big rig choose **8M with spiffs (3MB APP/1.5MB SPIFFS)** instead, which holds about ten times as much. Changing the partition scheme works only over USB and **erases everything saved**, so download a backup in Settings first and restore it afterwards. Updates over WiFi work with both and do not change the scheme.

### 3.6 Upload
1. If the ESP32 has an external 5 V supply, **disconnect it** while uploading.
2. Connect the board with a **data** cable. On the S3 use the **“COM”** USB-C port (next to the CP2102 chip), not the native “USB” port.
3. **Tools → Port**: select the port that appears (Windows: `COM3`, `COM5`…, macOS: `/dev/cu.usbserial-…` or `/dev/cu.SLAB_USBtoUART`). The bottom-right corner should then show *“ESP32S3 Dev Module on COMx”*.
   - No port? Install the Silicon Labs **CP210x** driver (silabs.com → “CP210x Universal Windows Driver” / “CP210x VCP Mac OSX Driver”), replug the board, and try another cable (many USB-C cables are charge-only).
4. Click **→ (Upload)**.
   - The **first build is slow** (3–5 minutes, “Compiling sketch…”). Do not cancel.
   - Then “Connecting…” appears, followed by percentages.
   - If it hangs at “Connecting…”: hold the board's **BOOT** button until the percentages start.
5. Done when you see **“Hash of data verified.”** and **“Hard resetting via RTS pin…”**
6. Optional check: **Tools → Serial Monitor** (115200 baud), press **RST** on the board. You should see `AP: BeamPad -> http://192.168.4.1`

### 3.7 Updating to a new version

**Uploading a `.bin` file over WiFi, from the browser (from version 1.7.0 on):**

All you need is a browser on a phone, tablet or computer, no cable and no Arduino IDE. If the ESP32 runs a version older than 1.7.0, update it once over USB first (3.4–3.6).

1. **Download the file** while you have internet, from the [latest release](https://github.com/W00D00/beampad/releases/latest): `beampad-X.Y.Z-esp32s3.bin`. It is also in the zip, in the `firmware` folder. Do not unpack or open the `.bin` itself. On a computer it goes to the *Downloads* folder, on an iPhone to *Files → Downloads*.
2. **Join the `BeamPad` WiFi** (default password `beampad123`). If it says there is no internet, stay connected. If the ESP32 is on your home WiFi too, you can stay on that instead.
3. **Open the web app** in the browser: **http://192.168.4.1** (on the home WiFi: **http://beampad.local**).
4. Go to the **Settings** tab and scroll down to **Firmware update**.
5. Tap **Choose .bin file** and pick the downloaded file.
6. The question shows the old and the new version (e.g. `1.7.0` to `1.9.0`). Tap **OK**.
7. Wait for the upload and the restart, about a minute. **Do not unplug the ESP32** or close the page. The light may freeze meanwhile.
8. It is finished when you see **“Done, version … is running”**. If the phone or computer left the BeamPad WiFi, connect again and reload the page. The running version is also shown at the bottom of Settings, in the *Firmware* line.

| Message | What to do |
|---------|------------|
| “This is not a BeamPad firmware file (.bin)” | You picked another file, such as the zip. Choose the `.bin` file. |
| “This file is for …, but your board is …” | BeamPad files are made for the ESP32-S3 from version 1.19.0 on. A classic ESP32 stays on 1.18.0. |
| “The ESP32 does not answer” | Join the BeamPad WiFi again and reload the page. |
| There is no *Firmware update* section | A version older than 1.7.0 is running: update once over USB. |

**Over WiFi from the Arduino IDE (from version 1.7.0 on):**
1. Connect the computer to the BeamPad WiFi, or to the home WiFi if the ESP32 is on it too.
2. *Tools → Port → Network ports*: choose **beampad**. It can take a minute to show up. Check that the Tools settings (3.5) are still right.
3. Click **→ (Upload)**. The IDE asks for a password: enter the password of the BeamPad WiFi (default `beampad123`).
   - If Windows asks, allow network access (it may name Python or espota). The ESP32 connects back to the computer, so a firewall that blocks this makes the upload fail.
   - The Serial Monitor does not work over the network port.

If the IDE says **“No response from device”** after “Authenticating… OK”, the Windows firewall blocks the ESP32 from connecting back. Run this once in PowerShell as administrator (change `3.3.13` to your esp32 package version):
```
$p="$env:LOCALAPPDATA\Arduino15\packages\esp32\hardware\esp32\3.3.13\tools\espota.exe"
netsh advfirewall firewall delete rule name=all program="$p"
New-NetFirewallRule -DisplayName "BeamPad OTA" -Direction Inbound -Program $p -Protocol TCP -RemoteAddress LocalSubnet -Action Allow
```

If the upload breaks off, the old version keeps running. If the new version does not start properly, the ESP32 goes back to the previous one at its next restart. Anyone who can reach the web app can update the firmware, so change the default WiFi password.

To make the `.bin` files yourself: *Sketch → Export Compiled Binary*, then use the plain `beampad.ino.bin` from the `build` folder (not `merged` or `bootloader`).

**Over USB:** upload the new version the same way (3.4–3.6). The Arduino IDE remembers the Tools settings per folder, so always copy the new files over the old ones in the same `beampad` folder. **Scenes, shows and settings are kept** – uploading does not erase them. To wipe everything, enable *Tools → Erase All Flash Before Sketch Upload* first, or use Settings → Factory reset in the app.

**PlatformIO** (advanced): a `platformio.ini` is included (`pio run -e esp32s3 -t upload`). This path is untested; the Arduino IDE path is the verified one.

---

## 4. First use

1. On your phone, tablet or computer, join the **BeamPad** WiFi network. Password: **beampad123**. If it says “No internet connection”, stay connected anyway.
2. Open **http://192.168.4.1** in the browser.
3. For quick access later: on an iPhone or iPad, Share → **“Add to Home Screen”**; on Android, add it to the home screen from the browser menu; on a computer, bookmark it.
4. In **Settings**:
   - check the fixture's **start address**; it must match the DMX address set on the fixture (e.g. A001 = 1).
   - if a channel behaves differently than listed, fix its name and type here.
   - optionally enter your **home WiFi**. The ESP32 then joins it as well (while keeping its own network), and you can reach it at **http://beampad.local** (or the IP shown in Settings) with internet on the phone at the same time.
   - change the BeamPad network password.
5. **Live** tab: set up the light, then tap **“Save as scene”**.
6. **Shows** tab → **New show** → pick scenes, fade and hold times → Save → ▶
7. To start a show automatically on power-up, or to go on with the last state: *Settings → On startup*.

**Every feature in detail, with pictures: [user manual](docs/manual.md) ([PDF](docs/manual.pdf)).**

---

## 5. Troubleshooting

| Symptom | What to check |
|---------|---------------|
| No BeamPad WiFi | Is the board powered? Does the Serial Monitor show the “AP:” line? |
| UI works but the fixture does not react | On EN/RXD/TXD modules GPIO17 must go to **RXD**; swap A and B; does the fixture's DMX address match the start address; is the fixture in DMX mode (d512, not auto/sound) |
| The ESP32 is hot | Check *Settings → ESP32 status*. Above 85 °C take it out of its closed box or give it more air |
| It restarts by itself | See *Last start* in *Settings → ESP32 status*; “low voltage” means a weak charger or USB cable |
| “Not saved: the storage of the ESP32 is full” | Delete scenes you do not need, or choose a larger partition scheme (3.5) |
| Fixture flickers | 120 Ω terminator at the end of the chain; use proper DMX or microphone cable |
| Wrong channel moves | Fix the channel map in Settings |
| The head moves the wrong way | *Settings → Fixtures*: tick *Reverse pan* or *Reverse tilt* |
| The status light stays dark | Some ESP32-S3 boards have a solder pad marked “RGB” that must be bridged first |
| Forgotten WiFi password | Re-upload with *Tools → Erase All Flash Before Sketch Upload: Enabled*; this wipes everything and restores the default beampad123 |

---

## Files

- `beampad/main.cpp` – the firmware
- `docs/` – user manual in English and Hungarian, also as PDF
- `beampad/index_html.h` – the web UI, generated from `web/index.html` and `lang/`
- `web/index.html` – web UI source
- `lang/` – the texts of the web UI, one file per language ([how to translate](docs/manual.md#16-language-and-translation))
- `tools/embed.py` – puts the web UI and the languages into `index_html.h`. Run `python3 tools/embed.py` after editing either of them. It also lists missing or faulty texts.
- `wiring.svg` / `wiring.hu.svg` – wiring diagram (English / Hungarian)
- `platformio.ini` – PlatformIO alternative

## License

MIT – see [LICENSE](LICENSE).
