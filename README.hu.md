# BeamPad – ESP32 alapú DMX fényvezérlő a böngésződben

🇬🇧 English: [README.md](README.md)

**Önálló DMX fényvezérlő néhány olcsó alkatrészből.** A jelenetek, a show-k és az effektek az ESP32-n futnak, akkor is, ha minden más eszköz ki van kapcsolva. Beállítani és élőben vezérelni böngészőből tudod, **telefonon, tableten vagy számítógépen** (iPhone, iPad, Android, Windows, Mac, Linux), az ESP32 saját WiFi hálózatán. Ezekre semmit nem kell telepíteni, és internet sem kell.

<img src="docs/img/hu-live.jpg" width="200" alt="Élő vezérlés"> <img src="docs/img/hu-pads.jpg" width="200" alt="Gyorsgombok"> <img src="docs/img/hu-effects.jpg" width="200" alt="Effektek"> <img src="docs/img/hu-shows.jpg" width="200" alt="Show-k">

Általános DMX vezérlő, legfeljebb 48 lámpához egy DMX univerzumon, és a mozgófejes lámpákkal a legerősebb.

## Mit tud

**Élő vezérlés**
- pan/tilt érintőpad (16 bites, ha a lámpának van finom csatornája), fényerő, színgombok, és minden csatorna külön csúszkán
- **gyorsgombok**: nagy, színes gombok jelenetekhez, show-khoz, effektekhez és palettákhoz; bekapcsolva maradnak, vagy csak nyomva tartva működnek
- **Highlight és Locate**: egy nyomásra a kijelölt lámpa fehéren világít, minden más elsötétül, a feje pedig középre áll; színpad beállításához
- **faderek**: jeleneteket úsztatsz át egymásba kézzel (az erősebb fény érvényesül, HTP), vagy egy lámpacsoport fényerejét szabályozod
- **paletták**: csak egy pozíciót, színt, gobót, fókuszt vagy prizmát mentesz el; a palettával készült jelenetek követik, ha megváltoztatod
- **csoportok és legyező**: egy koppintással több lámpát jelölsz ki, és egyenletesen szétnyitod a fényüket vagy a színeiket
- Sötét (a fej mozdítása nélkül), Stop, lézer gomb, fő fényerő és fő sebesség

**Effektek**, **tap tempo** vagy beállított BPM szerint
- mozgás: kör, nyolcas, háromszög, négyszög, ellipszis, hullám, pásztázás, véletlen
- szín: szivárvány, színléptetés, véletlen színek, két szín váltva
- fényerő: futófény, pulzálás, hullám
- egy mozgás, egy szín- és egy fényerőeffekt **egyszerre futhat**, mindegyik a saját lámpáin, állítható mérettel, sebességgel, iránnyal és a lámpák közötti eltolással
- **a lámpák sorrendje**: egymás után, középről kifelé tükrözve, páros és páratlan, vagy kettesével

**Jelenetek és show-k**
- jelenetek áttűnéssel (0–5 mp), a futó effekteket is megőrzik
- show-k: jelenetek sorba fűzve, áttűnési és kitartási idővel, ismétléssel
- **léptethető show**: a lépések egy nagy GO gombra várnak (például színdarabhoz)
- induláskor: egy kiválasztott show, vagy az **utolsó állapot**, áramszünet után is

**Lámpák**
- beépített típusok, saját típusok, vagy a több mint 1700 **QLC+ lámpaprofil** (`.qxf`) bármelyike
- **pan/tilt irányfordítás és korlát** lámpánként, ha a lámpa fejjel lefelé lóg, vagy valahová nem világíthat

**Rendszer**
- **Art-Net és sACN (E1.31) bemenet**: a QLC+, egy fénypult vagy más program is vezérelheti a lámpákat hálózaton
- programfrissítés WiFi-n, biztonsági mentés és visszatöltés (.json), több telefon, tablet és számítógép egyszerre
- állapotjelző fény a panelen, az ESP32 állapota a Beállításokban (hőmérséklet, WiFi jelerősség, memória)
- magyar és angol; **más nyelvhez csak egy nyelvi fájl kell** ([így fordíthatod le](docs/manual.hu.md#16-nyelv-és-fordítás))

**Amit nem tud:** nincs hangvezérlés (az ütemet te koppintod be), nincsenek fizikai gombok és tolópotméterek, nincs MIDI és OSC, egy DMX univerzumot kezel (512 csatorna), és legfeljebb 48 lámpát, lámpánként 32 csatornával.

**Minden funkció részletes leírása, képekkel: [kézikönyv](docs/manual.hu.md) ([PDF](docs/manual.hu.pdf)).**

## Az alapértelmezett lámpa

13 csatornás „super mini moving head” (gyári leírás szerint):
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

ESP32-S3 kell hozzá. A sima ESP32-t csak az 1.18.0-s verzióig támogatja.

**Izolált modul (nem kötelező):** a fenti modul közvetlenül köti össze az ESP32-t a DMX vonallal, ezért egy hibás lámpa vagy két konnektor közti feszültségkülönbség tönkreteheti az ESP32-t. Egy galvanikusan leválasztott modul ettől megvédi. Több lámpánál, hosszú kábelnél vagy idegen helyszínen érdemes, egy otthoni lámpához nem szükséges. Ilyen a [TTL-RS485-ISO-M-3.3V](https://www.hestore.hu/prod_10043939.html). Ezen automatikus az adásirány, így a GPIO4-et nem kell bekötni. A BeamPaddel még nincs kipróbálva; a DMX-hez 250 kbit/s sebességet kell bírnia, ezt a termékoldala nem írja.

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

**DMX lánc:** ESP32 doboz → DMX kábel → 1. lámpa DMX IN → 1. lámpa DMX OUT → 2. lámpa DMX IN → … A lánc utolsó lámpájának DMX OUT aljzatába mehet a 120 Ω-os lezáró (egy XLR apa dugóban a 2-es és 3-as tű közé forrasztva). Egy lámpánál, rövid kábellel általában nem kell. A BeamPad legfeljebb 48 lámpát kezel, de egy DMX vonalra csak 32 eszköz köthető: ennél többhöz DMX splitter kell.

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
1. Töltsd le a zipet a [legújabb kiadásból](https://github.com/W00D00/beampad/releases/latest), és csomagold ki (Windowson: jobb klikk → „Az összes kibontása”).
2. **File → Open…**, és nyisd meg a `beampad/beampad.ino` fájlt.
   Felül három fül jelenik meg: `beampad.ino`, `index_html.h`, `main.cpp`.

### 3.5 A panel beállítása (Tools menü)

| Beállítás | ESP32-S3 (N16R8) |
|-----------|------------------|
| Board | **ESP32S3 Dev Module** |
| Flash Size | **16MB (128Mb)** |
| PSRAM | **OPI PSRAM** |
| Partition Scheme | **Minimal SPIFFS (1.9MB APP with OTA/190KB SPIFFS)** |
| USB CDC On Boot | **Disabled** |
| Minden más | alapértelmezett |

⚠️ A **Partition Scheme** fontos: e nélkül a jelenetek és a beállítások nem mentődnek el.

**Sok lámpád van?** A *Minimal SPIFFS* tárhelyén 48 darab 10 csatornás lámpával nagyjából 30 jelenet fér el, néhány lámpával több száz. Nagyobb rendszerhez válaszd helyette ezt: **8M with spiffs (3MB APP/1.5MB SPIFFS)**, ebben körülbelül tízszer annyi hely van. A partíció csak USB-n cserélhető, és **minden mentett adat elvész vele**, ezért előtte tölts le biztonsági mentést a Beállításokban, utána pedig töltsd vissza. A WiFi-s frissítés mindkettővel működik, és nem változtat a partíción.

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

Csak egy böngésző kell hozzá, telefonon, tableten vagy számítógépen. Kábel és Arduino IDE nem kell. Ha 1.7.0-nál régebbi verzió fut az ESP32-n, először egyszer USB-n kell frissíteni (3.4–3.6).

1. **Töltsd le a fájlt** a [legújabb kiadásból](https://github.com/W00D00/beampad/releases/latest), amíg van interneted. A `beampad-X.Y.Z-esp32s3.bin` kell. A zipben is benne van, a `firmware` mappában. Magát a `.bin` fájlt ne csomagold ki és ne nyisd meg. A számítógépen a *Letöltések* mappába kerül, iPhone-on a *Fájlok → Letöltések* mappába.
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
| „Ez a fájl … laphoz való” | A BeamPad fájljai az 1.19.0-s verziótól ESP32-S3-ra készülnek. A sima ESP32 az 1.18.0-n marad. |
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

## 4. Első használat

1. A telefonon, tableten vagy számítógépen csatlakozz a **BeamPad** WiFi-hálózathoz. Jelszó: **beampad123**. Ha azt jelzi, hogy „nincs internet”, nyugodtan maradj csatlakozva.
2. Nyisd meg a böngészőben: **http://192.168.4.1**
3. Hogy később gyorsan elérd: iPhone-on és iPaden Megosztás → **„Főképernyőhöz adás”**, Androidon a böngésző menüjéből add a kezdőképernyőhöz, számítógépen pedig mentsd el könyvjelzőnek.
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
| „Nincs mentve: betelt az ESP32 tárhelye” | Törölj felesleges jeleneteket, vagy válassz nagyobb partíciót (3.5) |
| Melegszik az ESP32 | Nézd meg a *Beállítások → ESP32 állapota* részt. 85 °C fölött vedd ki a zárt dobozból, vagy engedj hozzá több levegőt |
| Magától újraindul | Nézd meg az *Utolsó indulás* sort ugyanott; az „alacsony tápfeszültség” gyenge töltőre vagy USB-kábelre utal |
| A lámpa remeg, villódzik | 120 Ω lezáró a lánc végére; jó minőségű (DMX vagy mikrofon) kábel |
| Rossz csatorna mozdul | Javítsd a csatornakiosztást a Beállításokban |
| A fej az ellenkező irányba mozog | *Beállítások → Lámpák*: pipáld be a *Pan fordítva* vagy a *Tilt fordítva* jelölést |
| Az állapotjelző fény nem világít | Egyes ESP32-S3 paneleken előbb össze kell forrasztani az „RGB” feliratú pontot |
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
