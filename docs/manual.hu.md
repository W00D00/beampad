# BeamPad kézikönyv

🇬🇧 English: [manual.md](manual.md)

Verzió: 1.18.0. A telepítés és a bekötés a [README.hu.md](../README.hu.md) fájlban van.

**Tartalom**

1. [Első lépések](#1-első-lépések)
2. [Élő vezérlés](#2-élő-vezérlés)
3. [Gyorsgombok](#3-gyorsgombok)
4. [Effektek](#4-effektek)
5. [Paletták](#5-paletták)
6. [Csoportok](#6-csoportok)
7. [Legyező](#7-legyező)
8. [Jelenetek](#8-jelenetek)
9. [Show-k és a GO gomb](#9-show-k-és-a-go-gomb)
10. [Mi történjen bekapcsoláskor](#10-mi-történjen-bekapcsoláskor)
11. [Több lámpa](#11-több-lámpa)
12. [Lámpatípusok és lámpaprofilok](#12-lámpatípusok-és-lámpaprofilok)
13. [Biztonsági mentés](#13-biztonsági-mentés)
14. [Az ESP32 állapota](#14-az-esp32-állapota)
15. [QLC+ használata](#15-qlc-használata)
16. [Nyelv és fordítás](#16-nyelv-és-fordítás)
17. [Hibaelhárítás](#17-hibaelhárítás)
18. [Biztonság](#18-biztonság)

## 1. Első lépések

A BeamPad bármilyen telefon, tablet vagy számítógép böngészőjében működik: iPhone, iPad, Android, Windows, Mac vagy Linux. Ahol a kézikönyv telefont ír, ott tablet és számítógép is ugyanúgy használható. Számítógépen az ujjad helyett az egeret használd.

1. Dugd be az ESP32-t, és kapcsold be a lámpát. A lámpán a mód **d512** legyen, a cím pedig A001.
2. A telefon, tablet vagy számítógép WiFi-beállításaiban csatlakozz a **BeamPad** hálózathoz. A jelszó alapból **beampad123**. Ha azt írja, hogy nincs internet, maradj csatlakozva.
3. Nyisd meg a böngészőben: **http://192.168.4.1**
4. Hogy később gyorsan elérd: iPhone-on és iPaden Megosztás → **Főképernyőhöz adás**, Androidon a böngésző menüjéből add a kezdőképernyőhöz, számítógépen pedig mentsd el könyvjelzőnek.
5. Változtasd meg a jelszót a *Beállítások → WiFi* résznél, különben bárki vezérelheti a lámpát, aki ismeri az alap jelszót.

A bal felső pötty zöld, ha a telefon kapcsolatban van az ESP32-vel. Lent hat fül van: *Élő, Gombok, Effektek, Jelenetek, Show-k, Beállítások*.

## 2. Élő vezérlés

<img src="img/hu-live.jpg" width="250" alt="Élő vezérlés"> <img src="img/hu-colors.jpg" width="250" alt="Élő vezérlés">

Az **Élő** fülön minden azonnal a lámpára megy.

- **Pad:** húzd az ujjad, és a fej követi. A *Finom* bekapcsolásával lassabban, pontosabban mozog. A *Középre* gomb középre állítja.
- **Fényerő és színek:** egy színgomb azonnal színt vált. A csúszkákkal saját színt is keverhetsz.
- **Lézer:** egy nyomás be, még egy nyomás ki. A *Ki* és a *Sötét* a lézert is lekapcsolja.
- **Sötét** (fent): lekapcsolja a fényt, de a fejet nem mozdítja. Még egy nyomás visszahozza.
- **Stop** (fent): leállítja a show-t és az effekteket, a fény úgy marad, ahogy van.
- **Mentés jelenetként:** elteszi a mostani beállítást.

## 3. Gyorsgombok

<img src="img/hu-pads.jpg" width="250" alt="Gyorsgombok">

A *Gombok* fülön nagy gombok vannak, zene közbeni használatra. Nyomd meg az **Új gomb** gombot, és válaszd ki, mit indítson: jelenetet, show-t, mentett pozíciót vagy színt, mozgást, szín- vagy fényerőeffektet. Megadhatod a nevét, a színét, effektnél pedig mindent, amit az Effektek fülön is. Módosításhoz, áthelyezéshez vagy törléshez előbb a **Szerkesztés** gombot nyomd meg, így játék közben véletlenül semmi sem változik. Legfeljebb 48 gomb lehet, és a biztonsági mentésbe is bekerülnek.

- *Bekapcsolva marad*: az első koppintás bekapcsolja, a második ki. Jelenetnél és show-nál a kikapcsolás azt jelenti, hogy a fény (a lézer is) kialszik és az effektek leállnak, a fej pedig ott marad, ahol van. Az világít a gombok közül, ami éppen megy.
- *Nyomva tartva* (szaggatott keret): csak addig működik, amíg az ujjaddal vagy az egérgombbal nyomva tartod, utána minden megy tovább, ahogy előtte, a futó show is. A nyomva tartott jelenet a fényt váltja, de a fejet nem mozdítja, ezért egy fehér jelenetből jó villanógomb lesz. Ha a telefon elveszti a kapcsolatot, az ESP32 kb. 2 másodpercen belül magától elengedi a gombot.
- A mentett pozíció vagy szín addig marad, amíg mást nem választasz, a második koppintás nem kapcsolja ki.
- Egy mozgás, egy szín- és egy fényerőeffekt egyszerre is mehet, egy jelenet tetején. Előbb a jelenetet indítsd: a jelenet a saját effektjeit hozza, vagy leállítja őket, ha effekt nélkül mentetted.
- A nyomva tartós gombokkal gyorsan lehet villogtatni. A villogó fény fényérzékeny epilepsziásoknál rohamot válthat ki.

## 4. Effektek

<img src="img/hu-effects.jpg" width="250" alt="Effektek"> <img src="img/hu-lightfx.jpg" width="250" alt="Effektek">

Az *Effektek* fülön van minden, ami magától mozog vagy változik. Három fajtája van: *Mozgás*, *Színeffektek* és *Fényerőeffektek*. Mindegyikből egy futhat egyszerre, egymástól függetlenül, és mindegyik azokon a lámpákon fut, amelyek a gombja megnyomásakor ki voltak jelölve. Így a mozgófejes lámpák körözhetnek, miközben a PAR lámpákon szivárvány megy, és minden pulzál. A világító gombra újra koppintva csak az az effekt áll le.

- A *Mozgás* az Élő fül padján beállított pont körül mozgatja a fejet, így a pad húzásával az egész alakzat arrébb megy. A sebességet az adja meg, hány ütés egy kör. A kör és a nyolcas akkor a legsimább, ha a pad középen áll, és a lámpa egyenesen felfelé (vagy lefelé) néz. Ilyenkor a kör egyszer körbemegy, majd ugyanúgy visszafelé, mert a pan nem tud a végtelenségig forogni. A pontos alakzatokhoz add meg a lámpa pan és tilt tartományát a *Beállítások → Lámpák* résznél (az alap lámpánál 450° és 180°).
- A *Véletlen* a beállított ütésszámonként új, véletlen helyre viszi a fejet a pad pontja körül, majd ott megáll a következőig. A sebességét a *Sebesség: ennyi ütésenként új hely* sor adja meg: a 32 a leglassabb, a 2 a leggyorsabb. A *Tempó* és a *Fő sebesség* is hat rá. Gyorsgombnál a gomb szerkesztőjében állíthatod. A *Méret* adja meg, milyen messzire mehet. Több lámpánál mindegyik a saját útját járja.
- *Színeffektek*, RGB lámpákhoz: a *Szivárvány* végigmegy a színeken. A *Színléptetés* hat színen ugrik végig. A *Véletlen színek* mindig újat választ, lámpánként mást. A *Két szín váltva* az általad kiválasztott két színt cserélgeti, a szomszédos lámpák ellentétesen váltanak. Egy színgomb megnyomása leállítja a színeffektet.
- *Fényerőeffektek*: a *Pulzálás* elhalványul és felerősödik, az ütésre a legfényesebb. A *Futófény* egymás után gyújtja fel a lámpákat, a *Hullám* ugyanezt lágy átmenettel csinálja; ehhez a kettőhöz legalább két lámpa kell. A lézerhez egyik effekt sem nyúl.
- Az *Eltolás a lámpák között* több kijelölt lámpánál jelenik meg. 0°-nál mind egyszerre csinálja ugyanazt, 360°-nál egyenletesen oszlanak el egy teljes körön. A *Hullám* mindig végigfut a lámpákon, ezért annál nincs ilyen csúszka.
- A *Fordított irány* visszafelé futtatja az effektet: a kör a másik irányba forog, a futófény a másik végéről indul.
- *Tempó*: koppints a gombra legalább 4-szer a zenére (40–240 BPM). Az utolsó tempót kikapcsolás után is megjegyzi.
- A *Fő fényerő* az összes lámpa fényét szabályozza (a lézert is), a *Fő sebesség* az effektekét, az áttűnésekét és a show-két (10–200%). Kikapcsolás után mindkettő visszaáll 100%-ra, kivéve, ha az *Utolsó állapot* van beállítva induláskor.
- A *Mentés jelenetként* a futó effekteket is elmenti, az effekt nélkül mentett jelenet pedig leállítja őket. Az 1.9 előtt mentett jelenetek nem változtatnak a futó effekteken.
- A *Stop* gomb a show-t és az effekteket is leállítja. A gyors pulzálás fényérzékeny epilepsziásoknál rohamot válthat ki.

## 5. Paletták

A jelenet mindent elment, a paletta csak egy részét. Az *Élő* fülön a pad alatti **＋ Pozíció** azt menti el, hová néznek a kiválasztott lámpák, a színgombok alatti **＋ Szín** pedig a mostani színt.

- Koppints egy palettára, és a kiválasztott lámpák beállnak rá. Minden más marad, ahogy volt, a futó kör is.
- A pozíciót lámpánként külön tárolja, a szín bármelyik lámpán használható.
- Ha jelenet mentésekor egy paletta éppen használatban van (ki van emelve), a jelenet követni fogja. Ha a lámpa máshová kerül, állítsd be a padon az új helyet, nyomd meg a **⋯** gombot, majd a pozíció mellett a **Frissítés** gombot: minden vele készült jelenet az új helyre fog nézni. A korábban vagy paletta nélkül mentett jelenetek nem változnak.
- A **⋯** alatt átnevezni és törölni is tudod a palettákat. Törléskor a jelenetek megtartják a kinézetüket.
- Legfeljebb 64 paletta lehet, és a biztonsági mentésbe is bekerülnek.

## 6. Csoportok

Jelölj ki legalább két lámpát az Élő fül tetején, majd nyomd meg a **＋ Csoport** gombot. A csoport a *Mind* mellett jelenik meg, és egy koppintással pontosan azokat a lámpákat jelöli ki, az Effektek fülön és a gyorsgombok szerkesztőjében is. A **⋯** alatt módosíthatod, átnevezheted vagy törölheted (legfeljebb 20 csoport).

## 7. Legyező

Az Élő fülön jelenik meg, ha legalább két arra alkalmas lámpa van kijelölve. A lámpák listájának sorrendje dönti el, melyik lámpa melyik szélre kerül.

- A *Legyező oldalra* és a *Legyező fel-le* egyenletesen elfordítja a fejeket a padon beállított ponttól, a szám a két szélső lámpa szöge. A pad húzásával az egész legyező együtt mozog, a rá indított effekt pedig minden fejnél a saját iránya körül megy. A csúszka másik oldala tükrözi a legyezőt. Ha a lámpák egyenesen felfelé néznek, csak a *Legyező fel-le* látszik, mert ilyenkor a pan csak körbeforgatja a fényt.
- A *Színlegyező* egyik színtől a másikig fut végig a lámpákon: válassz egy készet, vagy állítsd be a két végét, és nyomd meg az **Alkalmaz** gombot.
- A jelenetek mindkét legyezőt megőrzik, a mentett pozíciók a pozíciólegyezőt.

Ha törölsz egy lámpát és mented a beállításokat, a többi lámpa jelenetei, palettái, gyorsgombjai és csoportjai maguktól átszámozódnak.

## 8. Jelenetek

<img src="img/hu-scenes.jpg" width="250" alt="Jelenetek">

A jelenet egy teljes beállítás: minden lámpa helyzete, színe, fényereje és a futó effektek.

- **Mentés:** az *Élő* fülön állítsd be a fényt, majd nyomd meg a **Mentés jelenetként** gombot.
- **Előhívás:** a *Jelenetek* fülön koppints rá. Fent megadhatod, hány másodperc alatt ússzon át (0–5).
- A **⋯** alatt átnevezheted, felülírhatod, áthelyezheted vagy törölheted.

## 9. Show-k és a GO gomb

<img src="img/hu-shows.jpg" width="250" alt="Show-k és a GO gomb"> <img src="img/hu-go.jpg" width="250" alt="Show-k és a GO gomb"> <img src="img/hu-show-editor.jpg" width="250" alt="Show-k és a GO gomb">

A show egymás után játssza le a jeleneteket. Telefon nélkül is fut.

1. *Show-k → Új show*. Add meg a nevét, és hogy a végén elölről kezdje-e.
2. Lépésenként válassz jelenetet. Az *Áttűnés* azt adja meg, hány másodperc alatt úszik át, a *Kitartás* azt, hogy utána meddig marad úgy.
3. Mentés, majd ▶.

**Léptetés gombbal** (például színdarabhoz): a *Show-k* listában nyomd meg a show melletti zöld **GO** gombot a ▶ helyett. Ilyenkor minden jelenet addig marad, amíg te tovább nem lépsz.

Ha azt szeretnéd, hogy csak egyes lépések várjanak rád, a show szerkesztőjében (✎) állítsd be: a **GO gombra vár** pipával a lépés addig marad, amíg meg nem nyomod a GO-t. A *Minden lépés a GO gombra várjon* egyszerre állítja be az összeset. A kétféle lépést keverheted is.

A léptetős show futásakor minden fülön, felül megjelenik a nagy **GO** gomb és a **Vissza**:

- A GO alatt látod, melyik jelenet következik.
- A gomb zöld, ha a show rád vár. Szürke, ha a lépés időre megy; ilyenkor a GO előbb továbbugrik.
- A véletlen dupla koppintás csak egynek számít (0,3 másodpercen belül).
- Az utolsó lépés utáni GO befejezi a show-t, a fény úgy marad. Ismétlődő show elölről kezdődik.
- Ha közben az *Élő* fülön átállítasz valamit, vagy jelenetet indítasz, a show leáll, és legközelebb az elejéről indul.

<img src="img/hu-show-fix.jpg" width="250" alt="Show-k és a GO gomb">

**Ha egy jelenetet töröltél:** a listában ⚠ jelzi, melyik show-ból hiányzik. Lejátszáskor ezek a lépések kimaradnak. A ✎ alatt sárga keret mutatja a hiányzó lépést: válassz helyette másik jelenetet, vagy a **Kiveszem** gombbal vedd ki az összeset, majd *Mentés*. Ha egy show minden jelenete hiányzik, nem indítható el. Jelenet törlése előtt a BeamPad kiírja, melyik show-k használják.

## 10. Mi történjen bekapcsoláskor

<img src="img/hu-startup.jpg" width="250" alt="Mi történjen bekapcsoláskor">

*Beállítások → Induláskor*, majd **Beállítások mentése**. Három lehetőség van:

- **Nincs:** az alapértékekkel indul.
- **Utolsó állapot:** ott folytatja, ahol kikapcsoláskor volt: helyzet, szín, fényerő, effektek, fő fényerő és fő sebesség. Ha a *Sötét* be volt kapcsolva, sötéten indul. A léptetős show ugyanannál a lépésnél folytatódik, az időre menő show elölről kezdődik.
- **Egy show:** magától elindul, telefon nélkül is.

Az utolsó állapot 3 másodperccel a változás után mentődik el, ezért az ennél frissebb változás elveszhet.

**Lézer:** az *Utolsó állapot* után a lézer nem kapcsol be magától. Akkor sem, ha a folytatott show-ban lenne lézer: addig sötét marad, amíg valaki a felületen meg nem nyom vagy el nem húz valamit. Ha viszont egy konkrét show-t választasz indulásra, az a lézert is használja, ha van benne.

## 11. Több lámpa

<img src="img/hu-fixtures.jpg" width="250" alt="Több lámpa">

*Beállítások → Lámpák → Új lámpa*, majd válaszd ki a típusát a listából. A következő szabad címet magától kiosztja (13 csatornás lámpáknál például 1, 14, 27…). Ugyanezt a címet állítsd be a lámpán is. Az Élő fül tetején választhatod ki, melyik lámpá(ka)t vezérled. A jelenetek mindig az összes lámpa állapotát mentik. A BeamPad legfeljebb 16 lámpát és 512 csatornát kezel.

**Irányfordítás és korlát**, minden pannel és tilttel rendelkező lámpánál:

<img src="img/hu-mount.jpg" width="250" alt="Irányfordítás és korlát"> <img src="img/hu-limit.jpg" width="250" alt="A korlát a padon">

- *Pan fordítva*, *Tilt fordítva*: ha a lámpa fejjel lefelé lóg, vagy a másik irányba néz. Így a pad húzásakor ugyanarra mozog, mint a többi.
- *Pan korlát*, *Tilt korlát*: a fej ezeken az értékeken kívülre nem fordul, effekt közben sem. Az Élő fülön húzd a padot oda, ameddig még mehet, olvasd le a sarkában a két számot, és itt írd be. A padon szaggatott keret mutatja a megengedett területet.
- Módosítás után nyomd meg a **Beállítások mentése** gombot. Egyik sem érvényes, amíg a QLC+ vezérli a lámpákat Art-Neten, és a legtöbb lámpa bekapcsoláskor magától is körbefordul. Biztonsági célra ezért ne hagyatkozz a korlátra.

## 12. Lámpatípusok és lámpaprofilok

<img src="img/hu-types.jpg" width="250" alt="Lámpatípusok"> <img src="img/hu-profile.jpg" width="250" alt="Lámpaprofil betöltése">

A listában vannak beépített típusok (13 csatornás mini mozgófejes lámpa, 7 csatornás RGB és 8 csatornás RGBW LED PAR, sima RGB, RGBW és dimmer). Ezek tipikus csatornasorrendek, ezért vesd össze őket a lámpa leírásával. Más lámpához vedd fel a legközelebbi típust, javítsd ki a *Csatornák* résznél, majd nyomd meg a **Mentés típusként**, utána a **Beállítások mentése** gombot. Ettől kezdve a *Saját típusok* között szerepel (legfeljebb 20 lehet), ott át is nevezheted vagy törölheted. A *Típus cseréje* egy meglévő lámpa kiosztását cseréli le. A saját típusok a biztonsági mentésbe is bekerülnek.

**Lámpaprofil betöltése:** a QLC+ nevű ingyenes program lámpafájljait (`.qxf`) a BeamPad is be tudja olvasni, így nem kell kézzel beírni a csatornákat. Több mint 1700 lámpához van ilyen.

1. Még internettel töltsd le a lámpád fájlját a telefonra: [QLC+ lámpák a GitHubon](https://github.com/mcallegari/qlcplus/tree/master/resources/fixtures). Válaszd ki a gyártót, majd a lámpát, és nyomd meg a *Download raw file* gombot.
2. Csatlakozz a BeamPadhez, és nyisd meg a *Beállítások → Lámpák → Új lámpa* listát.
3. **Lámpaprofil betöltése (.qxf)**, majd válaszd ki a fájlt.
4. Válaszd ki azt a módot, ami a lámpán is be van állítva. A csatornák számáról ismered fel.
5. Állítsd be a kezdőcímet, és nyomd meg a **Beállítások mentése** gombot.

A lámpa felkerül a listára, a típusa pedig a *Saját típusok* közé, ha van még hely (20). Jó tudni:

- Próbáld végig a csúszkákat, mert a profilokban lehet hiba. A *Csatornák* résznél mindent átírhatsz.
- 32 csatornánál nagyobb módot a BeamPad nem kezel.
- Több fejű vagy szegmensű lámpánál a pad és a színgombok csak az elsőt vezérlik, a többihez az *Összes csatorna* csúszkái kellenek.
- Ha a lámpának nincs fényerő- vagy színcsatornája, a fényt a *Strobo* csúszka nyitja ki, és a *Sötét* gomb nem tudja lekapcsolni.

## 13. Biztonsági mentés

*Beállítások → Letöltés*: egy fájlba menti az összes jelenetet, show-t, palettát, gombot, csoportot és beállítást. A *Visszatöltés* ezt állítja vissza. Nagyobb frissítés előtt érdemes letölteni.

## 14. Az ESP32 állapota

A *Beállítások* alján, pár másodpercenként frissül. A hőmérsékletet a chip belsejében méri, ezért magasabb annál, amit a panelen érzel; bekapcsolt WiFi mellett 40–60 °C a megszokott. 70 °C-tól sárga, 85 °C-tól piros. A régebbi, sima ESP32-n a mérés csak tájékoztató, az ESP32-S3-ban rendes érzékelő van. Az *Utolsó indulás* megmutatja, miért indult el legutóbb: az „alacsony tápfeszültség” gyenge töltőre vagy kábelre utal.

**Állapotjelző fény:** a panelen lévő kis fény mutatja, mit csinál éppen a BeamPad. A Beállítások alján kikapcsolható.

| ESP32-S3 | Jelentése |
|---|---|
| Zöld | Működik, nincs telefon csatlakozva |
| Kék | Telefon csatlakozik |
| Villogó lila | Show fut |
| Sárga | Az Art-Net (QLC+) vezérli a lámpákat |
| Piros | Tárhelyhiba, vagy a chip legalább 85 °C-os |

A sima ESP32-n egyetlen kék fény van: ha világít, telefon csatlakozik, ha villog, show fut. Azt a fény nem tudja jelezni, hogy a lámpa tényleg megkapja-e a DMX-jelet.

## 15. QLC+ használata

*Beállítások → Art-Net* bekapcsolása. A QLC+-ban az univerzum kimenetének válaszd az **Art-Net**-et azon a hálózaton, amelyen az ESP32 is van. Amíg érkezik Art-Net jel, az ESP32 azt adja ki, és a felületen sárga sáv jelzi ezt. Ha a jel 3 másodpercig nem jön, visszaáll a saját vezérlésre.

## 16. Nyelv és fordítás

<img src="img/hu-language.jpg" width="250" alt="Nyelv és fordítás">

A felület a telefon nyelvén indul, ha van ilyen fordítása, különben angolul. A nyelvet a *Beállítások → Nyelv* listában választhatod ki, minden telefonon külön. A magyar és az angol beépített.

**Új nyelv készítése**, programozás nélkül:

1. *Beállítások → Nyelv*: válaszd ki azt a nyelvet, amelyikből fordítasz, majd nyomd meg az **Ennek a nyelvnek a letöltése** gombot. Ezt számítógépen kényelmesebb megtenni.
2. Nyisd meg a letöltött `.json` fájlt egy szövegszerkesztőben (Jegyzettömb, TextEdit, VS Code). Word nem jó hozzá.
3. A `_code` legyen a nyelv kódja (pl. `de`, `fr`, `pt-BR`), a `_language` pedig a neve úgy, ahogy a listában látszódjon (pl. `Deutsch`).
4. Minden sorban csak a kettőspont utáni szöveget írd át, az előtte álló név maradjon.
5. Mentsd el, majd töltsd be a **Nyelvi fájl betöltése** gombbal. A felület azonnal átvált rá, és a többi telefonon is megjelenik a listában.

```json
 "fade": "Überblendung",
 "confirmDel": "{1} löschen?",
 "steps": {"one": "{1} Schritt", "other": "{1} Schritte"},
```

Tudnivalók a fájlhoz:

- A `{1}`, `{2}` helyére a program ír be nevet vagy számot. Ezek maradjanak benne, de a mondaton belül bárhova kerülhetnek.
- A `{"one": …, "other": …}` szöveg a számtól függ: `one` az egyes szám, `other` a többi. Ha a nyelvben több alak van, `few` és `many` is megadható (pl. lengyel). Ha csak egy alak van, elég egy sima szöveg.
- Az idézőjelek, a vesszők és a zárójelek maradjanak a helyükön. A szövegen belül `“ ”` vagy `\"` legyen az idézőjel. A `\n` új sort jelent. `<` jel nem lehet a szövegben.
- Ami hiányzik vagy hibás, az angolul jelenik meg, és a program kiírja, melyek ezek. Félkész fájlt is betölthetsz.
- Ha a `_code` egy beépített nyelvé (pl. `hu`), a fájl annak a szövegeit cseréli le. Így egy elírást is javíthatsz.
- Egyszerre egy betöltött nyelv lehet az ESP32-n. A program frissítése után is megmarad, az új verzió új szövegei angolul jelennek meg, amíg le nem fordítod őket. A biztonsági mentésben nincs benne, a gyári visszaállítás törli, ezért a fájlt őrizd meg.

**Beépítés mindenkinek:** a kész fájlt a kódja nevén (pl. `de.json`) tedd a projekt `lang` mappájába, futtasd a `python3 tools/embed.py` parancsot, majd fordítsd le a programot. A listában magától megjelenik, kódot nem kell módosítani. Több nyelv is beépíthető.

## 17. Hibaelhárítás

| Tünet | Mit nézz meg |
|-------|--------------|
| Nem jelenik meg a BeamPad WiFi | Kap-e áramot a panel? A Serial Monitorban látszik-e az „AP:” sor? |
| A felület betölt, de a lámpa nem reagál | EN/RXD/TXD feliratú modulon a GPIO17 az **RXD**-re menjen (ne a TXD-re); A és B felcserélése; a lámpa DMX címe egyezik-e a beállított kezdőcímmel; a lámpa DMX módban van-e (nem auto vagy zene módban) |
| Melegszik az ESP32 | Nézd meg a *Beállítások → ESP32 állapota* részt. 85 °C fölött vedd ki a zárt dobozból, vagy engedj hozzá több levegőt |
| Magától újraindul | Nézd meg az *Utolsó indulás* sort ugyanott; az „alacsony tápfeszültség” gyenge töltőre vagy USB-kábelre utal |
| A lámpa remeg, villódzik | 120 Ω lezáró a lánc végére; jó minőségű (DMX vagy mikrofon) kábel |
| Rossz csatorna mozdul | Javítsd a csatornakiosztást a Beállításokban |
| A fej az ellenkező irányba mozog | *Beállítások → Lámpák*: pipáld be a *Pan fordítva* vagy a *Tilt fordítva* jelölést |
| Az állapotjelző fény nem világít | Egyes ESP32-S3 paneleken előbb össze kell forrasztani az „RGB” feliratú pontot |
| Elfelejtett WiFi jelszó | A Serial Monitorban látszik a hálózat neve. Új feltöltés előtt az Arduino IDE-ben a *Tools → Erase All Flash: Enabled* opció mindent töröl, és visszaáll az alapértelmezett beampad123. |

## 18. Biztonság

- **Soha ne nézz a fénysugárba**, a lézerbe különösen ne, és ne irányítsd emberre vagy állatra.
- A gyors villogás fényérzékeny epilepsziásoknál rohamot válthat ki.
- A BeamPad nem biztonsági berendezés. Ha baj van, húzd ki a lámpát.
