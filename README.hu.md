# BeamPad – ESP32 alapú lámpavezérlő iPhone-ról

🇬🇧 English: [README.md](README.md)

Az ESP32 saját WiFi hálózatot hoz létre. Erre csatlakozik az iPhone, és egy böngészős felületről vezérli a DMX lámpá(ka)t. A jelenetek és a show-k az ESP32-n tárolódnak, így a show telefon nélkül is fut, akár bekapcsoláskor magától is elindulhat.

**Tudás:**
- élő vezérlés: pan/tilt egy érintőpaddal (16 bites finom mozgással), fényerő, színgombok, és minden csatorna külön csúszkán
- **több lámpa**, mindegyik saját DMX címmel és csatornakiosztással. Egyenként vagy egyszerre („Mind”) vezérelhetők.
- **csoportok és legyező**: egy koppintással több lámpát jelölsz ki, és egy csúszkával egyenletesen szétnyitod a fényüket vagy a színeiket
- **lámpatípusok**: új lámpánál listából választhatsz a beépített típusok közül, és a saját csatornakiosztásaidat is elmentheted elnevezett típusként
- **lámpaprofilok betöltése**: a QLC+ több mint 1700 lámpafájlja (`.qxf`) közvetlenül beolvasható
- jelenetek mentése, előhívás áttűnéssel (0–5 mp)
- show-k: jelenetek sorba fűzve, lépésenként áttűnési és kitartási idővel, ismétléssel
- **paletták**: csak egy pozíciót vagy csak egy színt mentesz el, és szabadon kevered őket; a palettával készült jelenetek követik, ha megváltoztatod
- **gyorsgombok**: nagy, színes gombok a kedvenc jeleneteidhez, show-idhoz, effektjeidhez és palettáidhoz; mindegyik bekapcsolva marad, vagy csak nyomva tartva működik
- mozgáseffektek (kör, nyolcas, hullám, pásztázás, véletlen) és színeffektek (szivárvány, futófény, pulzálás) állítható mérettel és sebességgel, jelenetbe is menthetők
- fő fényerő és fő sebesség, amelyek mindenre egyszerre hatnak
- tap tempo: koppints a zenére, és az effektek követik az ütemet
- **léptethető jelenetlista**: a show lépései időre mennek, vagy a nagy GO gombra várnak (például színdarabhoz); bármelyik show elindítható léptetve is
- jelzi, ha egy show törölt jelenetet használ, és segít kijavítani
- induláskor: egy kiválasztott show, vagy az **utolsó állapot** áramszünet után is
- lézer gomb a színek között, ha a lámpának van „Lézer” típusú csatornája: egy nyomás be, még egy nyomás ki. A színektől független, de a „Ki” és a „Sötét” a lézert is lekapcsolja. Soha ne nézz a fénysugárba!
- „Sötét” gomb (blackout), Stop gomb
- Art-Net bemenet: ha kell, a QLC+ is tudja vezérelni WiFi-n keresztül
- programfrissítés WiFi-n, a felületről vagy az Arduino IDE-ből (kábel nélkül)
- az ESP32 állapota a Beállításokban: chip hőmérséklete, WiFi jelerősség, csatlakozott telefonok, memória, működési idő
- biztonsági mentés letöltése és visszatöltése (.json)
- több telefon egyszerre: amit az egyiken elmentesz, megjelenik a többin is
- magyar és angol felület, a telefon nyelvéhez igazodik, a Beállításokban váltható. **Más nyelv nyelvi fájllal adható hozzá**, a kód módosítása nélkül ([így fordíthatod le](docs/manual.hu.md#16-nyelv-és-fordítás))

**Alapértelmezett lámpa:** 13 csatornás „super mini moving head” (gyári leírás szerint):
1 Pan · 2 Tilt · 3 Mozgás sebesség · 4 Fényerő · 5 Strobo · 6 Piros · 7 Zöld · 8 Kék · 9 Fehér · 10 Lézer · 11 Fénygyűrű effekt · 12 Fénygyűrű sebesség · 13 Makró/mód.
Más lámpához a Beállításokban szabadon átírható a csatornakiosztás. A lámpán a mód legyen **d512**, a cím pedig egyezzen a beállított kezdőcímmel.

---

## 1. Alkatrészek (hestore.hu)

Az árak nettók, 2026. decemberi állapot szerint.

| # | Alkatrész | Link | kb. ár |
|---|-----------|------|--------|
| 1 | ESP32-S3-DEV-N16R8 fejlesztőpanel (16 MB flash, 8 MB PSRAM) | [prod_10048179](https://www.hestore.hu/prod_10048179.html) | 3 500 Ft |
| 2 | MAX3485 TTL-RS485 modul, 3,3 V | [prod_10051919](https://www.hestore.hu/prod_10051919.html) | 660 Ft |
| 3 | XLR aljzat, anya, 3 pólusú (Neutrik NC3FD-L-1) | [prod_10049035](https://www.hestore.hu/prod_10049035.html) | 2 140 Ft |
| 4 | 120 Ω ellenállás, 0,25 W (bármilyen tűrésű) + egy XLR **apa** dugó (csak lezárónak, ha kell) | – | ~100 Ft + dugó |
| 5 | Táp: USB-C telefontöltő (5 V, min. 1 A), *vagy* beépíthető [HLK-5M05](https://www.hestore.hu/prod_10044995.html) / [HLK-10M05](https://www.hestore.hu/prod_10044998.html) | – | 0–1 800 Ft |
| 6 | Műanyag doboz, vezetékek, csavarok | – | – |

A sima ESP32 (WROOM-32 DevKit) is jó, ugyanezekkel a lábakkal.

Opcionálisan használható helyette a [TTL-RS485-ISO-M-3.3V](https://www.hestore.hu/prod_10043939.html) izolált modul is. Ezen automatikus az adásirány, így a GPIO4-et nem kell bekötni.

---

## 2. Bekötés

Lásd: **wiring.hu.svg**

| ESP32 láb | → | MAX3485 modul |
|-----------|---|---------------|
| 3V3 | → | VCC |
| GND | → | GND |
| GPIO17 | → | DI (EN/RXD/TXD feliratú modulon: **RXD**) |
| GPIO4 | → | DE **és** RE (a modulon a kettőt kösd össze; EN/RXD/TXD feliratú modulon: **EN**) |
| – | | RO: nem kell bekötni |

| MAX3485 modul | → | XLR aljzat (anya) |
|---------------|---|-------------------|
| A | → | 3-as tű (Data+) |
| B | → | 2-es tű (Data−) |
| GND | → | 1-es tű (föld) |

**A lábak az ESP32-S3-DevKitC-1 panelen:** fogd úgy a panelt, hogy az antenna felül, a két USB-C alul legyen. A **bal oldali** sorban felülről számolva: 1 = 3V3, 2 = 3V3, 3 = RST, **4 = GPIO4**, 5 = GPIO5, 6 = GPIO6, 7 = GPIO7, 8 = GPIO15, 9 = GPIO16, **10 = GPIO17**. GND a bal sor alján vagy a jobb sor tetején van.

**Tápellátás:**
- **USB-töltővel (javasolt):** a töltő kábelét az S3 **„COM”** (vagy „UART”) feliratú USB-C aljzatába dugd.
- **Beépített HLK tápmodullal:** a modul +5V kimenete az ESP32 **5V** lábára megy, a −V kimenete a **GND**-re. A 230 V-os oldalt a dobozban jól szigeteld el, tegyél bele kábelrögzítőt és egy kis biztosítékot (pl. 0,5 A lassú). Közben ne dugd az USB-t a számítógépbe, amíg a 230 V is rá van kötve.

**DMX lánc:** ESP32 doboz → DMX kábel → 1. lámpa DMX IN → 1. lámpa DMX OUT → 2. lámpa DMX IN → … A lánc utolsó lámpájának DMX OUT aljzatába mehet a 120 Ω-os lezáró (egy XLR apa dugóban a 2-es és 3-as tű közé forrasztva). Egy lámpánál, rövid kábellel általában nem kell.

> Ha a lámpa egyáltalán nem reagál, **cseréld fel az A és B vezetéket**. A modulgyártók nem egységesen jelölik őket.

---

## 3. Telepítés: Arduino IDE beállítása és feltöltés az ESP32-re

Ez az út Windowson és Macen is ki van próbálva (Arduino IDE 2.3, esp32 core 3.3.x).

### Függőségek – összefoglaló

| Mi | Verzió | Hol |
|----|--------|-----|
| Arduino IDE | 2.x | arduino.cc/en/software |
| esp32 by Espressif Systems (alaplap-csomag) | 3.x (tesztelve: 3.0.7, 3.3.13) | Boards Manager (3.2) |
| ArduinoJson by Benoit Blanchon | 7.x | Library Manager (3.3) |
| Async TCP by ESP32Async | 3.x | Library Manager (3.3) |
| ESP Async WebServer by ESP32Async | 3.x | Library Manager (3.3) |
| Silicon Labs CP210x USB driver | – | csak ha nem jelenik meg a port (3.6) |
| Python 3 | – | csak ha a web felületet (web/index.html) módosítod: `python3 tools/embed.py` |

A beépített könyvtárak (WiFi, LittleFS, ESPmDNS) az esp32 csomaggal együtt érkeznek, ezekkel nincs teendő.

### 3.1 Arduino IDE telepítése
Töltsd le és telepítsd az **Arduino IDE 2**-t: https://www.arduino.cc/en/software

### 3.2 ESP32 támogatás hozzáadása (egyszer kell)
1. **File → Preferences…** (magyarul: Fájl → Beállítások…)
2. Az **„Additional boards manager URLs”** mezőbe írd be:
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
   majd nyomd meg az **OK**-t.
3. A bal oldali sávban kattints a **Boards Manager**-re (második ikon), és keress rá: `esp32`
4. Az **„esp32 by Espressif Systems”** kártyán a verzióválasztóban válaszd a **legújabb 3.x** verziót (pl. 3.3.13), és nyomd meg az **INSTALL**-t. Ez pár percig tart.
   ⚠️ A 4.x-et ne válaszd, mert azzal még nincs kipróbálva.

### 3.3 Könyvtárak telepítése (egyszer kell)
A bal oldali sávban kattints a **Library Manager**-re (harmadik, könyves ikon), és telepítsd ezt a hármat:

| Keresés | Pontos név és készítő |
|---------|-----------------------|
| `ArduinoJson` | **ArduinoJson** by Benoit Blanchon (7.x) |
| `Async TCP` | **Async TCP** by **ESP32Async** |
| `ESP Async WebServer` | **ESP Async WebServer** by **ESP32Async** |

⚠️ Több hasonló nevű könyvtár is van (pl. *me-no-dev* vagy *lacamera* készítőtől). Mindig az **ESP32Async** készítőjűt válaszd. Ha rákérdez a függőségekre, nyomd meg az **INSTALL ALL**-t.

### 3.4 A program megnyitása
1. Csomagold ki a zip-et (Windowson: jobb klikk → „Az összes kibontása”).
2. **File → Open…**, és nyisd meg a `beampad/beampad.ino` fájlt.
   Felül három fül jelenik meg: `beampad.ino`, `index_html.h`, `main.cpp`.

### 3.5 A panel beállítása (Tools menü)

| Beállítás | ESP32-S3 (N16R8) | Sima ESP32 (WROOM-32) |
|-----------|------------------|-----------------------|
| Board | **ESP32S3 Dev Module** | **ESP32 Dev Module** |
| Flash Size | **16MB (128Mb)** | 4MB (alapértelmezett) |
| PSRAM | **OPI PSRAM** | – |
| Partition Scheme | **Minimal SPIFFS (1.9MB APP with OTA/190KB SPIFFS)** | **Minimal SPIFFS (1.9MB APP with OTA/190KB SPIFFS)** |
| USB CDC On Boot | **Disabled** | – |
| Minden más | alapértelmezett | alapértelmezett |

⚠️ A **Partition Scheme** fontos: e nélkül a jelenetek és a beállítások nem mentődnek el.

### 3.6 Feltöltés
1. Ha az ESP32-nek külső 5 V-os tápja is van, azt **húzd ki** a feltöltés idejére.
2. Dugd be a panelt **adatkábellel** a gépbe. Az S3-nál a **„COM”** feliratú USB-C aljzatot használd (a CP2102 chip melletti; a másik, natív „USB” aljzat nem kell).
3. **Tools → Port**: válaszd ki a megjelenő portot (Windowson `COM3`, `COM5` stb., Macen `/dev/cu.usbserial-…` vagy `/dev/cu.SLAB_USBtoUART`). Az ablak jobb alsó sarkában ilyenkor ez látszik: *„ESP32S3 Dev Module on COMx”*.
   - Ha nincs port: telepítsd a Silicon Labs **CP210x** drivert (silabs.com → „CP210x Universal Windows Driver” / „CP210x VCP Mac OSX Driver”), húzd ki és dugd vissza a panelt, és próbálj másik kábelt is (sok USB-C kábel csak tölt, adatot nem visz).
4. Kattints a bal felső **→ (Upload)** gombra.
   - Az **első fordítás lassú**, 3–5 perc is lehet („Compiling sketch…”). Ne szakítsd meg.
   - Ezután a „Connecting…” felirat jön, majd a százalékok.
   - Ha a „Connecting…” után elakad: tartsd nyomva a panel **BOOT** gombját, amíg el nem indulnak a százalékok.
5. Akkor kész, ha ezt látod: **„Hash of data verified.”** és **„Hard resetting via RTS pin…”**
6. Ellenőrzés (opcionális): **Tools → Serial Monitor** (115200 baud), majd nyomd meg a panel **RST** gombját. Ezt kell látnod: `AP: BeamPad -> http://192.168.4.1`

### 3.7 Frissítés új verzióra
**A `.bin` fájl feltöltése WiFi-n, böngészőből (az 1.7.0-s verziótól):**

Csak egy böngésző kell hozzá, számítógépen vagy telefonon. Kábel és Arduino IDE nem kell. Ha 1.7.0-nál régebbi verzió fut az ESP32-n, először egyszer USB-n kell frissíteni (3.4–3.6).

1. **Töltsd le a fájlt**, amíg van interneted. ESP32-S3-hoz a `beampad-X.Y.Z-esp32s3.bin`, sima ESP32-höz a `beampad-X.Y.Z-esp32.bin` kell. A zipben is benne vannak, a `firmware` mappában. Magát a `.bin` fájlt ne csomagold ki és ne nyisd meg. A számítógépen a *Letöltések* mappába kerül, iPhone-on a *Fájlok → Letöltések* mappába.
2. **Csatlakozz a `BeamPad` WiFi-re** (alapból `beampad123` a jelszava). Ha azt írja, hogy nincs internet, maradj csatlakozva. Ha az ESP32 az otthoni WiFi-n is rajta van, maradhatsz azon is.
3. **Nyisd meg a felületet** a böngészőben: **http://192.168.4.1** (otthoni WiFi-n: **http://beampad.local**).
4. Menj a **Beállítások** fülre, és görgess le a **Program frissítése** részhez.
5. Nyomd meg a **.bin fájl kiválasztása** gombot, és válaszd ki a letöltött fájlt.
6. A kérdés megmutatja a régi és az új verziót (például `1.7.0 → 1.9.0`). Nyomd meg az **OK**-t.
7. Várd meg a feltöltést és az újraindulást, ez kb. egy perc. **Közben ne húzd ki az ESP32-t**, és ne zárd be az oldalt. A fény ilyenkor megállhat.
8. Akkor kész, ha ezt látod: **„Kész, a … verzió fut”**. Ha közben a telefon vagy a gép lecsatlakozott a BeamPad WiFi-ről, csatlakozz újra, és töltsd újra az oldalt. A futó verziót a Beállítások alján, a *Firmware* sorban is megnézheted.

| Üzenet | Mit tegyél |
|--------|------------|
| „Ez nem BeamPad frissítés (.bin)” | Nem a jó fájlt választottad, például a zipet. A `.bin` fájl kell. |
| „Ez a fájl … laphoz való” | A másik `.bin` fájl kell (`esp32s3` helyett `esp32`, vagy fordítva). |
| „Az ESP32 nem válaszol” | Csatlakozz újra a BeamPad WiFi-re, és töltsd újra az oldalt. |
| Nincs *Program frissítése* rész | 1.7.0-nál régebbi verzió fut: egyszer USB-n kell frissíteni. |

**WiFi-n, az Arduino IDE-ből (az 1.7.0-s verziótól):**
1. A számítógép csatlakozzon a BeamPad WiFi-re, vagy az otthoni WiFi-re, ha az ESP32 is rajta van.
2. *Tools → Port → Network ports*: válaszd a **beampad** portot. Egy percbe is telhet, mire megjelenik. Nézd meg, hogy a Tools beállításai (3.5) jók-e.
3. Nyomd meg a **→ (Upload)** gombot. Az IDE jelszót kér: ez a BeamPad WiFi jelszava (alapból `beampad123`).
   - Ha a Windows rákérdez, engedélyezd a hálózati hozzáférést (Python vagy espota néven is kérdezheti). Az ESP32 csatlakozik vissza a géphez, ezért ha a tűzfal ezt tiltja, a feltöltés nem sikerül.
   - A Serial Monitor hálózati porton nem működik.

Ha az IDE az „Authenticating… OK” után azt írja, hogy **„No response from device”**, a Windows tűzfala nem engedi vissza az ESP32-t. Futtasd le ezt egyszer a PowerShellben, rendszergazdaként (a `3.3.13` helyére a te esp32 csomagod verziója kell):
```
$p="$env:LOCALAPPDATA\Arduino15\packages\esp32\hardware\esp32\3.3.13\tools\espota.exe"
netsh advfirewall firewall delete rule name=all program="$p"
New-NetFirewallRule -DisplayName "BeamPad OTA" -Direction Inbound -Program $p -Protocol TCP -RemoteAddress LocalSubnet -Action Allow
```

Ha a feltöltés megszakad, a régi verzió fut tovább. Ha az új verzió nem indul el rendesen, az ESP32 a következő újrainduláskor visszaáll az előzőre. A programot bárki frissítheti, aki eléri a felületet, ezért változtasd meg az alap WiFi jelszót.

Ha magad készítenél `.bin` fájlt: *Sketch → Export Compiled Binary*, majd a `build` mappából a sima `beampad.ino.bin` kell (nem a `merged` vagy a `bootloader`).

**USB-n:** ugyanígy töltsd fel az új verziót (3.4–3.6). Az Arduino IDE mappánként jegyzi meg a Tools beállításait, ezért az új fájlokat mindig ugyanabba a `beampad` mappába másold, a régiek helyére. **A jelenetek, a show-k és a beállítások megmaradnak**, mert ezeket a feltöltés nem törli. Ha mindent törölni szeretnél, előtte állítsd be a *Tools → Erase All Flash Before Sketch Upload: Enabled* opciót, vagy használd a felületen a Beállítások → Gyári visszaállítás gombot.

**PlatformIO-val** (haladóknak): a mappában van egy `platformio.ini` is (`pio run -e esp32s3 -t upload`). Ez az út nincs kipróbálva, az Arduino IDE-s út az ellenőrzött.

---

## 4. Első használat iPhone-ról

1. *Beállítások → WiFi*: csatlakozz a **BeamPad** hálózathoz. Jelszó: **beampad123**. Ha az iPhone jelzi, hogy „nincs internet”, nyugodtan maradj csatlakozva.
2. Nyisd meg Safariban: **http://192.168.4.1**
3. Megosztás gomb → **„Főképernyőhöz adás”**. Ettől kezdve alkalmazásként, ikonról indul.
4. A **Beállítások** fülön:
   - ellenőrizd a lámpa **kezdőcímét**. Ennek meg kell egyeznie a lámpán beállított DMX címmel, például A001 = 1.
   - ha a lámpa csatornái máshogy működnek, mint a listában, itt átírhatod a nevüket és a típusukat. A gyári leírás szerint a kiosztás csak „tipikus”, ezért érdemes egyenként végigpróbálni a csúszkákkal.
   - ha van **otthoni WiFi**, add meg. Ilyenkor az ESP32 a saját hálózata mellett arra is felcsatlakozik, és otthonról a **http://beampad.local** címen is elérhető.
   - érdemes megváltoztatni a BeamPad hálózat jelszavát.
5. **Élő** fül: állítsd be a fényt, majd nyomd meg a **„Mentés jelenetként”** gombot.
6. **Show-k** fül → **Új show** → állítsd be a jeleneteket, az áttűnési és a kitartási időket → Mentés → ▶
7. Ha bekapcsoláskor magától el kell indulnia: *Beállítások → Induláskor*. Itt választhatod az utolsó állapotot is.

**Minden funkció részletes leírása, képekkel: [kézikönyv](docs/manual.hu.md) ([PDF](docs/manual.hu.pdf)).**

---

## 5. Hibaelhárítás

| Tünet | Mit nézz meg |
|-------|--------------|
| Nem jelenik meg a BeamPad WiFi | Kap-e áramot a panel? A Serial Monitorban látszik-e az „AP:” sor? |
| A felület betölt, de a lámpa nem reagál | EN/RXD/TXD feliratú modulon a GPIO17 az **RXD**-re menjen (ne a TXD-re); A és B felcserélése; a lámpa DMX címe egyezik-e a beállított kezdőcímmel; a lámpa DMX módban van-e (nem auto vagy zene módban) |
| Melegszik az ESP32 | Nézd meg a *Beállítások → ESP32 állapota* részt. 85 °C fölött vedd ki a zárt dobozból, vagy engedj hozzá több levegőt |
| Magától újraindul | Nézd meg az *Utolsó indulás* sort ugyanott; az „alacsony tápfeszültség” gyenge töltőre vagy USB-kábelre utal |
| A lámpa remeg, villódzik | 120 Ω lezáró a lánc végére; jó minőségű (DMX vagy mikrofon) kábel |
| Rossz csatorna mozdul | Javítsd a csatornakiosztást a Beállításokban |
| Elfelejtett WiFi jelszó | A Serial Monitorban látszik a hálózat neve. Új feltöltés előtt az Arduino IDE-ben a *Tools → Erase All Flash: Enabled* opció mindent töröl, és visszaáll az alapértelmezett beampad123. |

---

## Fájlok

- `beampad/main.cpp`: a firmware
- `docs/`: kézikönyv magyarul és angolul, PDF-ben is
- `beampad/index_html.h`: a web felület, a `web/index.html`-ből és a `lang` mappából generálva
- `web/index.html`: a web felület forrása
- `lang/`: a web felület szövegei, nyelvenként egy fájl ([így fordíthatod le](docs/manual.hu.md#16-nyelv-és-fordítás))
- `tools/embed.py`: a felületet és a nyelveket az `index_html.h`-ba teszi. Ha bármelyiket módosítod, futtasd a `python3 tools/embed.py` parancsot. A hiányzó vagy hibás szövegeket is kiírja.
- `wiring.hu.svg`: bekötési rajz (angolul: `wiring.svg`)
- `platformio.ini`: PlatformIO alternatíva
