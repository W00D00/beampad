# BeamPad user manual

🇭🇺 Magyarul: [manual.hu.md](manual.hu.md)

Version: 1.19.0. Wiring and installation are in the [README](../README.md).

**Contents**

1. [First steps](#1-first-steps)
2. [Live control](#2-live-control)
3. [Pads](#3-pads)
4. [Effects](#4-effects)
5. [Palettes](#5-palettes)
6. [Groups](#6-groups)
7. [Fans](#7-fans)
8. [Scenes](#8-scenes)
9. [Shows and the GO button](#9-shows-and-the-go-button)
10. [What happens on power-up](#10-what-happens-on-power-up)
11. [Multiple fixtures](#11-multiple-fixtures)
12. [Fixture types and profiles](#12-fixture-types-and-profiles)
13. [Backup](#13-backup)
14. [ESP32 status](#14-esp32-status)
15. [Network control: Art-Net and sACN](#15-network-control-art-net-and-sacn)
16. [Language and translation](#16-language-and-translation)
17. [Troubleshooting](#17-troubleshooting)
18. [Safety](#18-safety)

## 1. First steps

BeamPad works in the web browser of any phone, tablet or computer: iPhone, iPad, Android, Windows, Mac or Linux. Where this manual says phone, a tablet or a computer works the same way; there you use the mouse instead of your finger.

1. Plug in the ESP32 and switch on the fixture. Set the fixture to **d512** mode and address A001.
2. In the WiFi settings of your phone, tablet or computer, join **BeamPad**. The default password is **beampad123**. If it says there is no internet, stay connected.
3. Open **http://192.168.4.1** in the browser.
4. For quick access later: on an iPhone or iPad, Share → **Add to Home Screen**; on Android, add it to the home screen from the browser menu; on a computer, bookmark it.
5. Change the password under *Settings → WiFi*, otherwise anyone who knows the default one can control the lights.

The dot in the top left corner is green while the browser is connected to the ESP32. There are six tabs at the bottom: *Live, Pads, Effects, Scenes, Shows, Settings*.

## 2. Live control

<img src="img/en-live.jpg" width="250" alt="Live control"> <img src="img/en-colors.jpg" width="250" alt="Live control">

Everything on the **Live** tab goes to the fixture at once.

- **Pad:** drag your finger and the head follows. With *Fine* on it moves slower and more precisely. *Center* moves it to the middle.
- **Dimmer and colors:** a color button changes the color at once. Use the sliders to mix your own.
- **Laser:** tap for on, tap again for off. *Off* and *Blackout* turn the laser off too.
- **Blackout** (top): turns the light off without moving the head. Tap again to bring it back.
- **Stop** (top): stops the show and the effects, the light stays as it is.
- **Save as scene:** keeps the current look.

**Highlight and Locate** help you find and aim lamps on a big stage:

<img src="img/en-highlight.jpg" width="250" alt="Highlight">

- *Highlight*: the selected lamps shine white with an open shutter and without gobo or prism, all the others go dark. The head stays where it points, and an effect moving it pauses.
- *Locate* does the same and also turns the head to the middle. From there you can aim it with the pad.
- ◀ and ▶ step to the previous or the next lamp, so you can go through them one by one.
- A second tap on the lit button, or *Off* in the yellow bar at the top, ends it, and everything goes on as before. Starting a scene, a show or a pad ends it too.
- It never switches the laser on. The master dimmer does not dim it, but *Blackout* does turn it off. All connected devices see the yellow bar.
- If you aimed a lamp meanwhile, the new direction stays and you can save it as a position or in a scene.

## 3. Pads

<img src="img/en-pads.jpg" width="250" alt="Pads">

The *Pads* tab holds big buttons for live use. Tap **New pad** and choose what it starts: a scene, a show, a palette, a movement, a color or a brightness effect. You can also set its name, color and, for effects, everything the Effects tab offers. To change, move or delete a pad, tap **Edit** first, so nothing changes by accident while playing. Up to 48 pads; they are part of the backup file.

- *Stays on*: the first tap turns the pad on, the second one turns it off. For a scene or a show “off” means that the light (the laser too) goes out and the effects stop, while the head stays where it is. Lit pads show what is on.
- *While held* (dashed border): works only while you hold it with your finger or the mouse button, then everything carries on as before, even a running show. A held scene changes the light but does not move the head, so a white scene makes a good flash button. If the connection is lost, the ESP32 lets go of the pad within about 2 seconds.
- A palette stays until you choose something else; a second tap does not turn it off.
- A movement, a color and a brightness effect can run together, on top of a scene. Start the scene first: a scene brings its own effects, or stops them if it was saved without any.
- Held pads can flash quickly. Flashing light can trigger seizures in people with photosensitive epilepsy.

**Faders** are on the same tab, below the pads. Tap **New fader** and choose what it controls:

<img src="img/en-faders.jpg" width="250" alt="Faders">

- *A scene*: pushing the fader up brings in the light of the scene gradually, on top of whatever is on. Where several lights meet, the brighter one wins (HTP, highest takes precedence), so you can blend two scenes: pull one down while you push the other up. The heads do not move, and the scene's effects do not start. Gobo, color wheel and similar channels follow whichever is brighter at that moment.
- *Brightness of lamps*: dims the chosen lamps, whatever they are doing. All the way up it changes nothing.
- With *Edit* on, ✎ next to a fader changes, moves or deletes it. Up to 16 faders; they are part of the backup file.
- The top line lists the faders that change something. *Defaults* on the Live tab brings them all back, *Stop* leaves them alone. After power-on they come back only with *Last state*.
- If the light does not go out although a scene has ended, look for a fader that is still up.

## 4. Effects

<img src="img/en-effects.jpg" width="250" alt="Effects"> <img src="img/en-lightfx.jpg" width="250" alt="Effects">

The *Effects* tab has everything that runs by itself. There are three kinds, *Movement*, *Color effects* and *Brightness effects*. One of each can run at the same time, independently, and each one runs on the fixtures that were selected when you tapped its button. So the moving heads can circle while the PAR lamps go through the rainbow and everything pulses. Tapping the lit button again stops only that effect.

- *Movement* moves the head around the spot set on the Live tab's pad, so dragging the pad moves the whole shape. Speed is set in beats per round. The circle and the figure 8 are smoothest when the pad is centered and the lamp points straight up (or down). The circle then goes around once and comes back the same way, because the pan range is limited. The *Triangle* and the *Square* rest for a moment in every corner, the *Ellipse* is twice as wide as it is high. For correct shapes, enter the fixture's pan and tilt range in *Settings → Fixtures* (450° and 180° for the default fixture).
- *Random* moves the head to a new random spot around the point on the pad every time the set number of beats has passed, then rests there until the next one. Its speed is set under *beats until the next spot*: 32 is the slowest, 2 the fastest. *Tempo* and *Master speed* change it too. For a pad, set it in the pad's editor. *Size* sets how far it may go. With several fixtures, each one goes its own way.
- *Color effects*, for RGB fixtures: *Rainbow* cycles through the hues. *Color steps* jumps through six colors. *Random colors* picks a new one each time, a different one for every fixture. *Two colors* swaps the two colors you choose; neighboring fixtures have the opposite ones. Picking a color button ends the color effect.
- *Brightness effects*: *Pulse* fades in and out and is brightest on the beat. *Chase* lights one fixture after another, *Wave* does the same with soft transitions; these two need at least two fixtures. No effect touches the laser.
- *Delay between the lamps* appears when several fixtures are selected. At 0° they all do the same thing together, at 360° they are spread evenly over a whole round. *Wave* always runs along the fixtures, so it has no such slider.
- *Order of the lamps* decides who follows whom; you can set it for all three kinds of effect separately. The order of the fixture list counts, so arrange that the way the lamps stand.
  - *One after another*: 1, 2, 3, 4…
  - *Mirrored, from the middle outwards*: the two middle lamps start and the outermost ones finish. The two sides also move in mirror image, so the beams open and close together. With *Reverse direction* it runs from the outside in.
  - *Odd and even*: lamps 1, 3, 5… against 2, 4, 6…
  - *In pairs*: 1 and 2, then 3 and 4…
  - You can see it with a delay of more than 0°, and with a chase, a wave, random or two colors. *Mirrored* changes a movement even without a delay. The setting appears with at least three selected lamps, for movements with two.
- *Reverse direction* runs the effect backwards: the circle turns the other way, the chase starts from the other end.
- *Tempo*: tap the button at least 4 times to the music (40–240 BPM). The last tempo is remembered after power-off.
- *Master dimmer* scales the light of all fixtures (the laser too), *Master speed* scales effects, fades and shows (10–200%). Both return to 100% after power-off, unless *On startup* is set to *Last state*.
- *Save as scene* stores the running effects too, and a scene saved without effects stops them. Scenes saved before version 1.9 do not change the running effects.
- The *Stop* button stops the show and the effects. Fast pulsing can trigger seizures in people with photosensitive epilepsy.

## 5. Palettes

A scene stores everything, a palette only a part of it. On the *Live* tab, **＋ Position** under the pad saves where the selected fixtures point, and **＋ Color** under the color buttons saves the current color.

<img src="img/en-beam.jpg" width="250" alt="Gobo, focus and prism palettes">

Fixtures with more functions get another card, *Gobo, prism and others*. It has separate palettes for **gobo** (with its rotation), **focus** (with zoom and iris), **prism** (with its rotation and frost) and **other** channels (strobe, functions, speed). Set the sliders under *All channels*, then save them here with **＋**. Only the rows your fixtures can use are shown.


- Tap a palette to set it on the selected fixtures. Everything else stays as it is, a running circle too.
- A position is stored separately for each fixture; a color works on any fixture. Gobo, focus, prism and other palettes also work on every fixture that has the same channels in the same order as the one you saved them with.
- If a palette is in use (highlighted) when you save a scene, the scene follows it. When the lamp moves to another place, set the new spot on the pad, tap **⋯** and then **Update** next to the position: every scene made with it now goes to the new spot. Scenes saved earlier, or without a palette, do not change.
- Under **⋯** you can also rename or delete palettes. Scenes keep their look when a palette is deleted.
- Up to 128 palettes; they are part of the backup file.

## 6. Groups

Select two or more fixtures at the top of the Live tab, then tap **＋ Group**. The group appears next to *All*; tapping it selects exactly those fixtures, on the Effects tab and in the pad editor too. Under **⋯** you can change, rename or delete groups (up to 20).

## 7. Fans

Fans appear on the Live tab when at least two suitable fixtures are selected. The order of the fixture list decides who is on which side.

- *Fan sideways* and *Fan up and down* turn the heads evenly away from the spot on the pad; the number is the angle of the outermost ones. Dragging the pad moves the whole fan, and an effect started on top runs around each head's own direction. The other end of the slider mirrors the fan. If the lamps point straight up, only *Fan up and down* is visible, because pan then just spins the beam.
- *Color fan* runs from one color to another across the fixtures: pick a ready-made one, or set the two ends and tap **Apply**.
- Scenes keep both kinds of fan, saved positions keep the position fan.

When you delete a fixture and save the settings, the scenes, palettes, pads and groups of the other fixtures are renumbered automatically.

## 8. Scenes

<img src="img/en-scenes.jpg" width="250" alt="Scenes">

A scene is a complete look: position, color and brightness of every fixture, and the running effects.

- **Save:** set up the light on the *Live* tab, then tap **Save as scene**.
- **Recall:** tap it on the *Scenes* tab. At the top you can set how many seconds the fade takes (0–5).
- Under **⋯** you can rename, overwrite, move or delete it.

## 9. Shows and the GO button

<img src="img/en-shows.jpg" width="250" alt="Shows and the GO button"> <img src="img/en-go.jpg" width="250" alt="Shows and the GO button"> <img src="img/en-show-editor.jpg" width="250" alt="Shows and the GO button">

A show plays scenes one after another. It runs without a phone, too.

1. *Shows → New show*. Set its name and whether it starts over at the end.
2. Pick a scene for every step. *Fade* is how many seconds it takes to blend in, *Hold* is how long it stays afterwards.
3. Save, then ▶.

**Stepping by hand** (for a play, for example): in the *Shows* list tap the green **GO** button next to the show instead of ▶. Every scene then stays until you move on.

If only some of the steps should wait for you, set that in the show's editor (✎): a step with **Waits for GO** ticked stays until you press GO. *Every step waits for the GO button* sets all of them at once. You can mix the two kinds of steps.

While a stepped show runs, a big **GO** button and a **Back** button appear at the top of every tab:

- Under GO you can see which scene comes next.
- The button is green while the show waits for you. It is gray while a timed step runs; GO then jumps ahead early.
- An accidental double tap counts as one (within 0.3 seconds).
- GO after the last step ends the show and the light stays as it is. A looping show starts over.
- If you change something on the *Live* tab or start a scene meanwhile, the show stops, and starts from the beginning next time.

<img src="img/en-show-fix.jpg" width="250" alt="Shows and the GO button">

**If you deleted a scene:** ⚠ in the list shows which show misses it. These steps are left out while playing. Under ✎ a yellow frame marks the missing step: pick another scene for it, or tap **Remove** to take all of them out, then *Save*. A show whose scenes are all gone cannot be started. Before deleting a scene, BeamPad tells you which shows use it.

## 10. What happens on power-up

<img src="img/en-startup.jpg" width="250" alt="What happens on power-up">

*Settings → On startup*, then **Save settings**. There are three choices:

- **None:** starts with the default values.
- **Last state:** goes on where it was when switched off: position, color, brightness, effects, master dimmer and master speed. If *Blackout* was on, it starts dark. A stepped show continues at the same step, a timed show starts from the beginning.
- **A show:** starts by itself, without a phone.

The last state is saved 3 seconds after a change, so a more recent change can be lost.

**Laser:** after *Last state* the laser does not come on by itself, not even if the continued show uses it: it stays dark until someone taps or drags something in the app. If you choose a particular show for startup, that show does use the laser if its scenes have it.

## 11. Multiple fixtures

<img src="img/en-fixtures.jpg" width="250" alt="Multiple fixtures">

*Settings → Fixtures → New fixture*, then pick its type from the list. The next free address is assigned automatically (e.g. 1, 14, 27… with 13-channel fixtures); set the same address on the fixture. Choose which fixture(s) to control at the top of the Live tab. Scenes always store the state of all fixtures. BeamPad handles up to 48 fixtures and 512 channels. One DMX line can carry 32 devices; with more, use a DMX splitter.

**Reverse and limits**, for every fixture that has pan and tilt:

<img src="img/en-mount.jpg" width="250" alt="Reverse and limits"> <img src="img/en-limit.jpg" width="250" alt="The limit on the pad">

- *Reverse pan*, *Reverse tilt*: for a lamp that hangs upside down or faces the other way. It then moves the same way as the others when you drag the pad.
- *Pan limit*, *Tilt limit*: the head does not turn outside these values, not even during an effect. Drag the pad on the Live tab to where it may still go, read the two numbers in its corner, and enter them here. A dashed frame on the pad shows the allowed area.
- After a change tap **Save settings**. Neither applies while another program controls the lamps over the network, and most lamps also turn all the way around by themselves when switched on. So do not rely on the limit for safety.

## 12. Fixture types and profiles

<img src="img/en-types.jpg" width="250" alt="Fixture types"> <img src="img/en-profile.jpg" width="250" alt="Loading a fixture profile">

The list has built-in types (13-channel mini moving head, 7-channel RGB and 8-channel RGBW LED PAR, plain RGB, RGBW and dimmer). These are typical channel orders, so check them against the fixture's manual. For anything else, add the closest type, correct it under *Channels*, then tap **Save as type** and **Save settings**. From then on it appears under *My types* (up to 20), where you can also rename or delete it. *Change type* replaces the channel map of an existing fixture. Your own types are part of the backup file.

**Channel types** tell BeamPad what a channel does. Besides pan, tilt, dimmer and colors there are *Gobo, Gobo rotation, Focus, Zoom, Iris, Prism, Prism rotation, Frost, Color wheel, Strobe, Speed, Function* and *Laser*. The palettes, *Highlight* and *Blackout* rely on them, so set them right if you enter a fixture by hand. *Highlight* sets a *Strobe* channel to its default value, so that value should mean “open”.

**Loading a fixture profile:** BeamPad can read the fixture files (`.qxf`) of the free program QLC+, so you do not have to type in the channels. There are more than 1700 of them.

1. While you still have internet, download your fixture's file: [QLC+ fixtures on GitHub](https://github.com/mcallegari/qlcplus/tree/master/resources/fixtures). Pick the maker, then the fixture, and tap *Download raw file*.
2. Connect to BeamPad and open *Settings → Fixtures → New fixture*.
3. Tap **Load a fixture profile (.qxf)** and pick the file.
4. Pick the mode that is set on the fixture. You can tell it by the number of channels.
5. Set the start address and tap **Save settings**.

The fixture is added to the list, and its type to *My types* if there is room (20). Good to know:

- Try every slider, as profiles can contain mistakes. You can change everything under *Channels*.
- BeamPad cannot use modes with more than 32 channels.
- On fixtures with several heads or segments the pad and the color buttons control only the first one; use the sliders under *All channels* for the others.
- If a fixture has no dimmer or color channel, the *Strobe* slider opens the light, and *Blackout* cannot turn it off.

## 13. Backup

*Settings → Download* saves all scenes, shows, palettes, pads, faders, groups and settings into one file. *Restore* loads it back. It is a good idea before a bigger update.

## 14. ESP32 status

Near the bottom of *Settings*, refreshed every few seconds. The temperature is measured inside the chip, so it is higher than what you feel on the board; with the WiFi on, 40–60 °C is usual. It turns yellow from 70 °C and red from 85 °C. *Last start* tells why the ESP32 last started: “low voltage” means a weak charger or cable.

**Status light:** the small light on the board shows what BeamPad is doing. You can switch it off at the bottom of Settings.

| Light | Meaning |
|---|---|
| Green | Ready, nobody is connected |
| Blue | A phone, tablet or computer is connected |
| Blinking purple | A show is running |
| Yellow | Another program controls the lamps (Art-Net or sACN) |
| Red | Storage error, or the chip is 85 °C or hotter |

The light cannot tell whether the lamp really receives the DMX signal.

## 15. Network control: Art-Net and sACN

<img src="img/en-network.jpg" width="250" alt="Network control">

QLC+, a lighting desk or other software can control the lamps through BeamPad. Connect the ESP32 to the same network (*Settings → WiFi*), then turn on the protocol under *Settings → Network control* and tap **Save settings**.

- **Art-Net:** universes are counted from 0. In QLC+ set the output of the universe to *Art-Net* on the network the ESP32 is on.
- **sACN (E1.31):** universes are numbered 1–63999. In QLC+ this output is called *E1.31*. BeamPad accepts both multicast and data sent straight to its IP address (unicast); over WiFi unicast is more reliable. If several desks send the same universe, the one with the higher priority controls the lamps.

While data arrives, the ESP32 passes on all 512 channels unchanged and a yellow bar shows who is in control. About 3 seconds after the data stops, BeamPad goes on with its own light. If both protocols are on, whichever arrives first controls the lamps until it stops.

## 16. Language and translation

<img src="img/en-language.jpg" width="250" alt="Language and translation">

The app starts in the language of your device if there is a translation for it, otherwise in English. Choose another one under *Settings → Language*, on each device separately. English and Hungarian are built in.

**Making a new language**, without programming:

1. *Settings → Language*: pick the language you translate from, then tap **Download this language**. A computer is more convenient for this.
2. Open the downloaded `.json` file in a text editor (Notepad, TextEdit, VS Code). Word is not suitable.
3. Set `_code` to the code of the language (e.g. `de`, `fr`, `pt-BR`), and `_language` to its name as it should appear in the list (e.g. `Deutsch`).
4. In each line change only the text after the colon, keep the name before it.
5. Save it, then load it with **Load language file**. The app switches to it at once, and it appears in the list on the other devices too.

```json
 "fade": "Überblendung",
 "confirmDel": "{1} löschen?",
 "steps": {"one": "{1} Schritt", "other": "{1} Schritte"},
```

About the file:

- BeamPad puts a name or a number in place of `{1}`, `{2}`. Keep them, but they can go anywhere in the sentence.
- A `{"one": …, "other": …}` text depends on the number: `one` is the singular, `other` the rest. If the language has more forms, you can add `few` and `many` (e.g. Polish). If it has only one form, a plain text is enough.
- Keep the quotes, commas and brackets in place. For a quote inside a text use `“ ”` or `\"`. `\n` is a line break. A text cannot contain `<`.
- Whatever is missing or faulty appears in English, and the app tells you which ones these are. You can load a half-finished file too.
- If `_code` is that of a built-in language (e.g. `en`), the file replaces the texts of that one. You can fix a typo this way.
- The ESP32 holds one loaded language at a time. It stays there after a firmware update; new texts of the new version are in English until you translate them. It is not part of the backup file and a factory reset deletes it, so keep the file.

**Building it in for everyone:** put the finished file into the project's `lang` folder, named after its code (e.g. `de.json`), run `python3 tools/embed.py`, then compile the firmware. It appears in the list by itself, no code has to be changed. You can build in several languages.

## 17. Troubleshooting

| Symptom | What to check |
|---------|---------------|
| No BeamPad WiFi | Is the board powered? Does the Serial Monitor show the “AP:” line? |
| UI works but the fixture does not react | On EN/RXD/TXD modules GPIO17 must go to **RXD**; swap A and B; does the fixture's DMX address match the start address; is the fixture in DMX mode (d512, not auto/sound) |
| The ESP32 is hot | Check *Settings → ESP32 status*. Above 85 °C take it out of its closed box or give it more air |
| It restarts by itself | See *Last start* in *Settings → ESP32 status*; “low voltage” means a weak charger or USB cable |
| “Not saved: the storage of the ESP32 is full” | Delete scenes you do not need, or choose a larger partition scheme ([README](../README.md), 3.5) |
| A light does not go out | Look on the *Pads* tab for a fader that is still up |
| Other lamps stay dark | *Highlight* is on: tap *Off* in the yellow bar at the top |
| No sACN light over WiFi | Check the universe number. Many WiFi routers drop multicast: send it to the IP address of the ESP32 (unicast) instead |
| Fixture flickers | 120 Ω terminator at the end of the chain; use proper DMX or microphone cable |
| Wrong channel moves | Fix the channel map in Settings |
| The head moves the wrong way | *Settings → Fixtures*: tick *Reverse pan* or *Reverse tilt* |
| The status light stays dark | Some ESP32-S3 boards have a solder pad marked “RGB” that must be bridged first |
| Forgotten WiFi password | Re-upload with *Tools → Erase All Flash Before Sketch Upload: Enabled*; this wipes everything and restores the default beampad123 |

## 18. Safety

- **Never look into the beam**, least of all the laser, and do not point it at people or animals.
- Fast flashing can trigger seizures in people with photosensitive epilepsy.
- BeamPad is not a safety device. If something goes wrong, unplug the fixture.
