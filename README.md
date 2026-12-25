# BeamPad – ESP32 DMX controller for your phone

🇭🇺 Magyarul: [README.hu.md](README.hu.md)

BeamPad turns an ESP32 and a cheap RS485 module into a DMX512 controller. The ESP32 creates its own WiFi network; your phone connects to it and controls the DMX fixture(s) from a web app (no app store needed – add it to the home screen). Scenes and shows are stored on the ESP32, so a show can run without a phone and even start automatically on power-up.

**Features**
- Live control: pan/tilt touch pad (16-bit if the fixture has fine channels), dimmer, color buttons and a slider for every channel
- **Multiple fixtures**, each with its own DMX address and channel map; control them one by one or together (“All”)
- **Groups and fans**: select several fixtures with one tap, and spread their beams or colors evenly with a slider
- **Fixture types**: pick a new fixture from a list of built-in types, or save your own channel maps as named types
- Scenes with fade (0–5 s)
- Shows: scenes chained together with per-step fade and hold times, looping
- **Palettes**: save just a position or just a color and mix them freely; scenes made with a palette follow it when you change it
- **Pads**: big colored buttons for your favorite scenes, shows, effects and palettes; each one stays on, or works only while you hold it
- Movement effects (circle, figure 8, wave, sweep) and color effects (rainbow, chase, pulse) with adjustable size and speed; they can be saved in scenes
- Master dimmer and master speed for everything at once
- Tap tempo: tap to the music and the effects follow the beat
- Autoplay: a chosen show starts on power-up
- Laser button among the colors, shown for fixtures with a channel of type “Laser”: tap for on, tap again for off. It is independent of the colors, but “Off” and Blackout also turn the laser off. Never look into the beam.
- Blackout (turns the light off without moving the head) and Stop buttons
- Art-Net input: QLC+ can still control the fixtures over WiFi
- Firmware update over WiFi from the web app or the Arduino IDE (no cable)
- ESP32 status in Settings: chip temperature, WiFi signal, connected phones, memory, uptime
- Backup download / restore (.json)
- Several phones at once: a change saved on one shows up on the others
- Bilingual UI (English / Hungarian), follows the phone's language, switchable in Settings

**Default fixture:** 13-channel “super mini moving head” (per its manual):
1 Pan · 2 Tilt · 3 Movement speed · 4 Dimmer · 5 Strobe · 6 Red · 7 Green · 8 Blue · 9 White · 10 Laser · 11 Light ring effect · 12 Light ring speed · 13 Macro/mode.
The channel map can be edited freely in Settings for other fixtures. Set the fixture to **d512** (DMX mode) and its address to the configured start address.

---

## 1. Parts

| # | Part | Notes |
|---|------|-------|
| 1 | **ESP32-S3-DevKitC-1 N16R8** (16 MB flash, 8 MB PSRAM) | A classic ESP32 (WROOM-32 DevKit) also works with the same pins |
| 2 | **MAX3485 TTL-to-RS485 module, 3.3 V** | Must be a 3.3 V part. The 5 V MAX485 modules are not reliable at 3.3 V |
| 3 | **XLR socket, female, 3-pin** (e.g. Neutrik NC3FD-L-1) | 5-pin XLR also works, pins 1–3 are the same |
| 4 | 120 Ω resistor, 0.25 W (any tolerance) + a **male** XLR plug | Terminator, only if needed |
| 5 | Power: USB-C phone charger (5 V, ≥ 1 A), *or* a built-in 5 V AC-DC module (e.g. Hi-Link HLK-5M05 / HLK-10M05) | |
| 6 | Enclosure, wires, screws | |

Optional: an isolated 3.3 V RS485 module with automatic direction control. With it, GPIO4 is not needed.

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

**DMX chain:** BeamPad → DMX cable → fixture 1 DMX IN → fixture 1 DMX OUT → fixture 2 DMX IN → … Up to 32 fixtures. A 120 Ω terminator (soldered between pins 2 and 3 of a male XLR plug) goes into the DMX OUT of the last fixture. With one fixture and a short cable it is usually not needed.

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
1. Unzip the release zip.
2. **File → Open…** and open `beampad/beampad.ino`.
   Three tabs appear: `beampad.ino`, `index_html.h`, `main.cpp`.

### 3.5 Board settings (Tools menu)

| Setting | ESP32-S3 (N16R8) | Classic ESP32 (WROOM-32) |
|---------|------------------|--------------------------|
| Board | **ESP32S3 Dev Module** | **ESP32 Dev Module** |
| Flash Size | **16MB (128Mb)** | 4MB (default) |
| PSRAM | **OPI PSRAM** | – |
| Partition Scheme | **Minimal SPIFFS (1.9MB APP with OTA/190KB SPIFFS)** | **Minimal SPIFFS (1.9MB APP with OTA/190KB SPIFFS)** |
| USB CDC On Boot | **Disabled** | – |
| Everything else | default | default |

⚠️ The **Partition Scheme** matters: without it scenes and settings are not saved.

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

All you need is a browser on a computer or phone, no cable and no Arduino IDE. If the ESP32 runs a version older than 1.7.0, update it once over USB first (3.4–3.6).

1. **Download the file** while you have internet: `beampad-X.Y.Z-esp32s3.bin` for the ESP32-S3 or `beampad-X.Y.Z-esp32.bin` for the classic ESP32. Do not unpack or open it. On a computer it goes to the *Downloads* folder, on an iPhone to *Files → Downloads*.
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
| “This file is for …, but your board is …” | Use the other `.bin` file (`esp32` instead of `esp32s3`, or the other way round). |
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

## 4. First use from a phone

1. Join the **BeamPad** WiFi network. Password: **beampad123**. If the phone says “No internet connection”, stay connected anyway.
2. Open **http://192.168.4.1** in the browser.
3. iPhone: Share → **“Add to Home Screen”**. From then on it opens like an app.
4. In **Settings**:
   - check the fixture's **start address**; it must match the DMX address set on the fixture (e.g. A001 = 1).
   - if a channel behaves differently than listed, fix its name and type here.
   - optionally enter your **home WiFi**. The ESP32 then joins it as well (while keeping its own network), and you can reach it at **http://beampad.local** (or the IP shown in Settings) with internet on the phone at the same time.
   - change the BeamPad network password.
5. **Live** tab: set up the light, then tap **“Save as scene”**.
6. **Shows** tab → **New show** → pick scenes, fade and hold times → Save → ▶
7. To start a show automatically on power-up: *Settings → On startup*.

**ESP32 status:** near the bottom of *Settings*, refreshed every few seconds. The temperature is measured inside the chip, so it is higher than what you feel on the board; with the WiFi on, 40–60 °C is usual. It turns yellow from 70 °C and red from 85 °C. On the classic ESP32 the reading is only a rough guide, the ESP32-S3 has a proper sensor. *Last start* tells why the ESP32 last started: “low voltage” means a weak charger or cable.

**Multiple fixtures:** *Settings → Fixtures → New fixture*, then pick its type from the list. The next free address is assigned automatically (e.g. 1, 14, 27… with 13-channel fixtures); set the same address on the fixture. Choose which fixture(s) to control at the top of the Live tab. Scenes always store the state of all fixtures.

**Groups:** select two or more fixtures at the top of the Live tab, then tap **＋ Group**. The group appears next to *All*; tapping it selects exactly those fixtures, on the Effects tab and in the pad editor too. Under **⋯** you can change, rename or delete groups (up to 20).

**Fans** appear on the Live tab when at least two suitable fixtures are selected. The order of the fixture list decides who is on which side.
- *Fan sideways* and *Fan up and down* turn the heads evenly away from the spot on the pad; the number is the angle of the outermost ones. Dragging the pad moves the whole fan, and an effect started on top runs around each head's own direction. The other end of the slider mirrors the fan. If the lamps point straight up, only *Fan up and down* is visible, because pan then just spins the beam.
- *Color fan* runs from one color to another across the fixtures: pick a ready-made one, or set the two ends and tap **Apply**.
- Scenes keep both kinds of fan, saved positions keep the position fan.

When you delete a fixture and save the settings, the scenes, palettes, pads and groups of the other fixtures are renumbered automatically.

**Fixture types:** the list has built-in types (13-channel mini moving head, 7-channel RGB and 8-channel RGBW LED PAR, plain RGB, RGBW and dimmer). These are typical channel orders, so check them against the fixture's manual. For anything else, add the closest type, correct it under *Channels*, then tap **Save as type** and **Save settings**. From then on it appears under *My types* (up to 20), where you can also rename or delete it. *Change type* replaces the channel map of an existing fixture. Your own types are part of the backup file.

**Effects:** the *Effects* tab has everything that runs by itself.
- *Movement* moves the head around the spot set on the Live tab's pad, so dragging the pad moves the whole shape. Speed is set in beats per round. The circle and the figure 8 are smoothest when the pad is centered and the lamp points straight up (or down). The circle then goes around once and comes back the same way, because the pan range is limited. For correct shapes, enter the fixture's pan and tilt range in *Settings → Fixtures* (450° and 180° for the default fixture).
- *Color effects*: *Rainbow* cycles through the hues. *Chase* runs the light along several fixtures; on a single RGB fixture it steps through six colors. *Pulse* fades in and out and is brightest on the beat. They leave the laser alone. Picking a color button ends the rainbow.
- *Tempo*: tap the button at least 4 times to the music (40–240 BPM). The last tempo is remembered after power-off.
- *Master dimmer* scales the light of all fixtures (the laser too), *Master speed* scales effects, fades and shows (10–200%). Both return to 100% after power-off.
- Effects run on the fixtures selected when you tapped the effect button. *Save as scene* stores the running effects too, and a scene saved without effects stops them. Scenes saved before version 1.9 do not change the running effects.
- The *Stop* button stops the show and the effects. Fast pulsing can trigger seizures in people with photosensitive epilepsy.

**Palettes:** a scene stores everything, a palette only a part of it. On the *Live* tab, **＋ Position** under the pad saves where the selected fixtures point, and **＋ Color** under the color buttons saves the current color.
- Tap a palette to set it on the selected fixtures. Everything else stays as it is, a running circle too.
- A position is stored separately for each fixture; a color works on any fixture.
- If a palette is in use (highlighted) when you save a scene, the scene follows it. When the lamp moves to another place, set the new spot on the pad, tap **⋯** and then **Update** next to the position: every scene made with it now goes to the new spot. Scenes saved earlier, or without a palette, do not change.
- Under **⋯** you can also rename or delete palettes. Scenes keep their look when a palette is deleted.
- Up to 64 palettes; they are part of the backup file.

**Pads:** the *Pads* tab holds big buttons for live use. Tap **New pad** and choose what it starts: a scene, a show, a saved position or color, a movement or a color effect. You can also set its name, color and, for effects, the size and speed. To change, move or delete a pad, tap **Edit** first, so nothing changes by accident while playing. Up to 48 pads; they are part of the backup file.
- *Stays on*: the first tap turns the pad on, the second one turns it off. For a scene or a show “off” means that the light (the laser too) goes out and the effects stop, while the head stays where it is. Lit pads show what is on.
- *While held* (dashed border): works only while your finger is on it, then everything carries on as before, even a running show. A held scene changes the light but does not move the head, so a white scene makes a good flash button. If the phone loses the connection, the ESP32 lets go of the pad within about 2 seconds.
- A saved position or color stays until you choose something else; a second tap does not turn it off.
- A movement and a color effect can run together, on top of a scene. Start the scene first: a scene brings its own effects, or stops them if it was saved without any.
- Held pads can flash quickly. Flashing light can trigger seizures in people with photosensitive epilepsy.

**Using QLC+:** enable *Settings → Art-Net*. In QLC+ set the universe output to **Art-Net** on the network the ESP32 is on. While Art-Net data arrives, the ESP32 outputs it (a yellow banner shows this); after 3 seconds without data it returns to its own control.

---

## 5. Troubleshooting

| Symptom | What to check |
|---------|---------------|
| No BeamPad WiFi | Is the board powered? Does the Serial Monitor show the “AP:” line? |
| UI works but the fixture does not react | On EN/RXD/TXD modules GPIO17 must go to **RXD**; swap A and B; does the fixture's DMX address match the start address; is the fixture in DMX mode (d512, not auto/sound) |
| The ESP32 is hot | Check *Settings → ESP32 status*. Above 85 °C take it out of its closed box or give it more air |
| It restarts by itself | See *Last start* in *Settings → ESP32 status*; “low voltage” means a weak charger or USB cable |
| Fixture flickers | 120 Ω terminator at the end of the chain; use proper DMX or microphone cable |
| Wrong channel moves | Fix the channel map in Settings |
| Forgotten WiFi password | Re-upload with *Tools → Erase All Flash Before Sketch Upload: Enabled*; this wipes everything and restores the default beampad123 |

---

## Files

- `beampad/main.cpp` – the firmware
- `beampad/index_html.h` – the web UI, generated from `web/index.html`
- `web/index.html` – web UI source (English and Hungarian). After editing run `python3 tools/embed.py` to regenerate `index_html.h`.
- `wiring.svg` / `wiring.hu.svg` – wiring diagram (English / Hungarian)
- `platformio.ini` – PlatformIO alternative

## License

MIT – see [LICENSE](LICENSE).
