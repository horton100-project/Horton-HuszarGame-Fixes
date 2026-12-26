# Horton-HuszarGame-Fixes

## 1848, Pro Libertate és Hunyadi hadai – Windows 10/11 javítás

🐧 **Újdonság: Linuxon is!** Kísérleti csomag Ubuntuhoz és Linux Minthez: [Telepítés Linuxra](#telepítés-linuxra-ubuntu-linux-mint)

Nem hivatalos javítás a Huszár Games (Hussar Games) ingyenes, körökre osztott stratégiai játékához, hogy újra játszhatók legyenek Windows 10 és Windows 11 alatt:

- **1848** (2005, nemzetközi kiadás: 2006) – az 1848–49-es forradalom és szabadságharc; az eredeti magyar kiadás és a Matrix Games / Battlefront ingyenes nemzetközi kiadása, v1.3
- **Pro Libertate** (2006) – a Rákóczi-szabadságharc (1703–1711) és az amerikai függetlenségi háború; Huszár Games, v1.2, v1.50 és v1.70
- **Hunyadi hadai** (2008) – Hunyadi János háborúi; Huszár Games, v1.00

📣 **Hírek és új verziók a Facebookon:** [Horton 100 Gaming Tech](https://www.facebook.com/profile.php?id=61552259891042) – kövesd az oldalt, ha elsőként szeretnél értesülni az új hadjáratokról és frissítésekről!

> **Fontos:** ez a tároló **nem tartalmazza a játékokat** és semmilyen részét (exe, grafika, szövegek). A játék a jogtulajdonosok (Huszár Games) tulajdona. A javítás a már telepített, eredeti játékot igazítja a mai Windowshoz. A Halifax-javítás is csak a változás leírását tartalmazza, a telepítő a felhasználó saját térképfájljaira alkalmazza.

## Mit javít?

| Probléma Windows 11 alatt | Megoldás |
|---|---|
| Hiányzó `D3DRM.dll` (a Windows Vista óta nincs a rendszerben) | `d3drm.dll` a Wine projekt nyílt forrásából fordítva |
| „Display mode cannot be changed (1024x768 16bit)” – nincs 16 bites teljes képernyős mód | a javított exe ablakos DirectDraw-módban fut |
| „Surface cannot be made” – a 3992×2594-es térképfelület nem jön létre | felületek a rendszermemóriában, 4 GB-os címtér (LAA) |
| Több monitoron szétcsúszó, félbevágott ablakok | a játék csak a fő monitort látja |
| A játékablak csak 1024×768, mögötte kilátszik a menü | a játékablak a teljes fő monitort kitölti, a térkép a monitor méretéhez igazodik |
| Pro Libertate, Hunyadi hadai: a taktikai csatatér csak 1024×768-as | a csatatér is a teljes monitort kitölti |
| Kék háttér az egységek körül (16 bites sprite-ok 32 bites felületen) | átlátszó szín (color key) javítása |
| A magyar módban angolul maradt menüpontok és üzenetek | magyar szövegek, nyelvválasztó indító |

## Új hadjárat: Bécsi októberi felkelés

A 0.10.0-s verziótól az 1848 hadjáratainak listájában van egy új sor. Az első új hadjárat a **bécsi októberi felkelés** (németül *Wiener Oktoberaufstand*), 1848 októberének 2. hetétől december elejéig. Mindkét oldallal és mindkét 1848-kiadással játszható, a telepítő magától felteszi. Ha több saját hadjáratod van, ez a sor **Saját hadjáratok** néven szerepel, és rákattintva egy listából választhatsz. Sajátot is készíthetsz, lásd: [Saját hadjárat készítése](#saját-hadjárat-készítése-1848).

- **A helyzet:** Bem a felkelőkkel Bécset védi, Móga és Görgei serege Parndorfnál áll. Jellasics és Auersperg a város alatt táboroz, Windisch-Grätz Brünn és Olmütz felől közeledik, Simunich Trencsén felé tart.
- **Mennyire korhű?** A fő seregek létszáma és helye közölt adatokra épül (Wikipedia, Wien Geschichte Wiki), de ahol nincs pontos adat, ott becslés. A Délvidék és Erdély nagyjából a gyári őszi hadjárat felállásában maradt. Ha pontosabb adatod van, írd meg az [Issues](https://github.com/horton100-project/Horton-HuszarGame-Fixes/issues) oldalon.
- **Mi van a csomagban?** Csak a változtatások listája (`src/hadjarat/becs.txt`) és a saját leírásunk. A hadjáratot a telepítő a te játékod gyári őszi hadjáratából állítja össze. Ha azt átírtad, előbb állítsd vissza az eredetit, és futtasd újra a telepítőt.
- A gyári hadjáratok és a mentések nem változnak. A javítás eltávolítása a bécsi hadjáratot is törli, a benne mentett állások ezután nem tölthetők be. Ha a szerkesztőben átírtad, akkor megmarad, és a telepítő sem írja felül.

## Kiegészítők

A telepítő „Kiegészítők” oldalán három dolog választható. Egyik sem szükséges a játékhoz, alapból nincsenek bejelölve. A Halifax-javítás és a toborzás meglévő seregbe csak a Pro Libertatéhoz tartozik, a mentésszerkesztő (a 0.6.0-s verziótól) mindhárom játékhoz.

### Halifax-javítás

Az eredeti játék amerikai térképén Halifaxet nem lehet megtámadni, mert minden oldalról tenger veszi körül. A javítás partot tesz a város alá, így Halifax tenger felől elfoglalható.

- **Hogyan juthatsz oda?** Egy kikötőben álló seregen jobb gomb → **Tengeri szállítás**, majd jobb gomb a Halifax alatti parton. Partraszállás után jelöld ki a sereget, és kattints jobb gombbal Halifaxre.
- A megkezdett hadjáratokban is működik.
- A játék négy térképfájlját módosítja (`DXG\palya30.jpg`, `palya31.jpg`, `palya32.jpg` és `Data\Terep3.dat`). Az eredetiekről másolat készül a játék `Halifax-mentes` mappájába. Ha a térképfájlok eltérnek az eredetitől, a telepítő nem nyúl hozzájuk.
- **Visszavonás:** futtasd újra a telepítőt, és vedd ki a pipát, vagy távolítsd el a javítást. Mindkét esetben az eredeti térkép áll vissza.
- **Mennyire kipróbált?** Gépi ellenféllel 67 héten át hiba nélkül futott. Halifax ostroma, vagyis hogy az angolok visszatámadják a várost, a próbák alatt nem fordult elő. Ha ilyet látsz, vagy hibát találsz, írd meg az [Issues](https://github.com/horton100-project/Horton-HuszarGame-Fixes/issues) oldalon.

### Toborzás meglévő seregbe (Pro Libertate)

Az eredeti játékban a toborzott egységekből mindig új sereg lesz saját tábornokkal, amit utána a Hadszervezésben kell összevonni a régivel. A 0.8.0-s verziótól ez választható: ha a városban saját sereg áll, az első egység toborzásakor a játék megkérdezi, **melyik seregbe kerüljön**. Választható bármelyik ott álló sereg vagy az **Új sereg**.

- A választás addig érvényes, amíg a toborzó ablak nyitva van; a következő megnyitáskor újra kérdez.
- Az egységek ára ugyanannyi, mint eddig. Az újoncok kevés tapasztalattal és alacsony készenléttel érkeznek, ezért lehúzzák a sereg átlagát. Ha előbb külön képeznéd ki őket, válaszd az új sereget.
- 50 egységnél nagyobbra így nem tölthető fel egy sereg, ez a játék saját határa.
- Meglévő seregnél a toborzó ablak **Csere** gombja nem használható, ott a Hadszervezésben cserélhető a tábornok.
- Hálózati játékban nem működik, ott marad az eredeti toborzás.
- A megkezdett játékokban is működik, mindhárom verzióban (v1.2, v1.50, v1.70). **Kikapcsolás:** futtasd újra a telepítőt, és vedd ki a pipát.

### Mentésszerkesztő

Külön ablakos program (**Huszár Games mentésszerkesztő**, `Huszar-mentesszerkeszto.exe`), amellyel a kimentett játékokat lehet átírni, próbához vagy csak a játék kedvéért. A 0.6.0-s verziótól mindhárom játék mentéseit ismeri:

| | 1848 | Pro Libertate | Hunyadi hadai |
|---|---|---|---|
| Seregek morálja, készenléte, tapasztalata, ellátmánya, teljes létszám | ✔ | ✔ | ✔ |
| Pénz, újonc, befolyás, lelkesedés | csak lelkesedés | ✔ (és puska, ló, ágyú) | ✔ |
| Térképes nézet, seregek áthelyezése | ✔ | ✔ | ✔ |
| Új sereg, új egységek, tábornok cseréje, sereg törlése | ✔ | ✔ | ✔ |
| Városok gazdája és készlete | saját hadjáratban a gazdája | ✔ | – |
| Új, saját hadjárat készítése és megosztása | ✔ | – | – |

A játékokat magától megkeresi, a **Tallózás…** gombbal kézzel is megadható a játék mappája. Felülírás előtt mindig másolatot készít, az **Előző változat visszaállítása** gombbal lépésenként vissza lehet térni. Az 1848-nál az eredeti magyar és a nemzetközi kiadás mentéseit is ismeri, a Pro Libertaténál a v1.2, v1.50 és v1.70 mentéseit. Csata közben készült mentést nem nyit meg.

**Térkép** (a 0.7.0-s verziótól): a **Térkép** fülön a játék saját térképén látszanak a városok és a seregek, a két oldal külön színnel.

- Egy seregre kattintva megjelennek az adatai, és az alatta lévő gombokkal ott helyben átírhatók. Ha egy mezőn több sereg áll, újabb kattintásra a következő kerül sorra.
- A sereg **egérrel áthúzható**. Húzás közben zöld keret jelzi, hogy a mezőre letehető, piros keret és felirat, hogy miért nem (víz, magas hegy, ellenséges sereg, idegen város). Az áthelyezett sereg régi és új helyét sárga vonal köti össze.
- Nagyítás a görgővel vagy a **–** és **+** gombbal, a térkép üres helyen húzva mozgatható. A várőrségek a jobb felső jelölővel kapcsolhatók be, ezeket nem lehet elmozdítani.
- A térképet a program a telepített játékból olvassa be, a javítás nem tartalmazza.

**Új sereg** (a 0.7.0-s verziótól): az **Új sereg…** gomb után a térképen kell kiválasztani a mezőt, utána az oldalt, a tábornokot és az egységeket. Így egy valós csata hiányzó serege is felvehető.

- A tábornokok listájában a játék névsorából azok szerepelnek, akik éppen nem vezetnek sereget. Külön jelzi, ha valaki az adott időpontban még nem érkezett meg, vagy már elesett; így is választható.
- Az egységek fajtája azok közül választható, amelyek az adott oldalon a játék valamelyik hadjáratában előfordulnak, darabszámmal és létszámmal. A Pro Libertatéban és a Hunyadi hadaiban az új egységek a játék ezredkatalógusából kapnak nevet.
- A **Szerkesztés…** (vagy dupla kattintás a seregre) megnyitja a sereg egységlistáját: itt más tábornok állítható az élére, egységenként átírható a létszám, a morál, a készenlét, a tapasztalat és az ellátmány, és ki is vehető egy-egy egység.
- Az **Egység hozzáadása…** egy meglévő sereget erősít meg, a **Törlés** eltávolítja a kijelölt sereget. Várőrség nem törölhető, és a parancsnoka nem cserélhető.
- Egy seregben legfeljebb 40 egység lehet. A játékok oldalanként 250 sereget és 800 egységet bírnak el, a szerkesztő valamivel ez alatt megáll.
- Saját nevű tábornok nem adható meg.

**Kampányok átírása** (a 0.7.0-s verziótól): a **Mentett játékok / Kampányok** kapcsolóval a játékok saját hadjáratai is megnyithatók, a Pro Libertaténál a hivatalos kampányszerkesztővel készült saját kampányok is. Amit itt átírsz, az új játékok kezdőállása lesz, a már megkezdett játékokat nem érinti.

- Ugyanazok az adatok írhatók át, mint a mentéseknél. Kivétel az 1848 lelkesedése: azt új játéknál maga a játék állítja be.
- A Pro Libertate a gyári hadjáratok befolyását induláskor megduplázza, ezért ott a mező neve „Befolyás ×2”.
- Az átírt hadjáratok mellett a listában „átírva” áll. Az eredetihez az **Előző változat visszaállítása** gombbal lehet visszatérni (annyiszor kell megnyomni, ahányszor mentettél).
- A javítás eltávolítása az átírt kampányokat nem állítja vissza, ezt előtte tedd meg a szerkesztőben.

#### Saját hadjárat készítése (1848)

A 0.10.0-s verziótól a mentésszerkesztővel új hadjáratot is lehet készíteni az 1848-hoz, a gyáriak átírása nélkül. Kapcsolj a **Kampányok** nézetre, a gombok bal oldalon jelennek meg.

1. **Új hadjárat…** – válaszd ki, melyik meglévő hadjáratból indulsz ki (a bécsi is lehet), és adj neki nevet, kezdő és záró dátumot, képet, valamint leírást a két oldalhoz.
2. A **Térkép** fülön rakd a helyükre a seregeket, vegyél fel újakat, vagy törölj. Egy városra **jobb gombbal** kattintva megadhatod, melyik oldalé legyen. Ugyanez a **Városok** fülön több városra egyszerre is megy.
3. **Mentés**, és a játék következő indításakor ott lesz a hadjáratok listájában.

- **Megosztás:** az **Exportálás fájlba…** egyetlen kis `.hadjarat` fájlt készít, amit bárkinek elküldhetsz. Ő az **Importálás fájlból…** gombbal adja hozzá a sajátjához. A fájlban csak az eltérések és a te szövegeid vannak, a játék fájljai nem, ezért a fogadónak is kell a játék. Az eredeti magyar és a nemzetközi kiadás között is cserélhető.
- Az a vár, amelynek várőrsége van (Komárom, Buda, Arad stb.), nem adható át. Olyan hadjáratból indulj ki, amelyben már a kívánt oldalé.
- A hadjárat 1848 szeptembere és 1850 januárja közé eshet. A térkép, a tábornokok és az egységfajták a játékéi.
- Legfeljebb 32 saját hadjárat lehet. A saját készítésűek a javítás eltávolítása után is megmaradnak a játék `Data` mappájában.

### Pro Libertate kampányszerkesztő

A Pro Libertate v1.70-hez a Huszár Games saját kampányszerkesztőt is adott (`Libertate Editor.exe`), amely ugyanúgy nem indult el Windows 10/11 alatt, mint a játék. A 0.7.0-s verziótól a telepítő ezt is javítja, ha a játék mappájában megtalálja: javított másolat készül róla (`Kampanyszerkeszto_ablakos.exe`), és a Start menübe kerül **Pro Libertate kampányszerkesztő** néven. Az eredeti fájl érintetlen marad.

- A térképen az **Editor** gombbal nyílik meg. A kampány neve, kezdete és vége, a két oldal készletei, az időjárás és a seregek állíthatók be, a felülete angol.
- Az elmentett kampány a játékban a **Felhasználói kampányok** között jelenik meg.
- Leírása a játék mappájában van: `PL SZERKESZTO KEZIKONYV.pdf`.

## Támogatott kiadások és letöltésük

Ezekkel a kiadásokkal működik a javítás. Mindegyik játék ingyenes.

| Játék és verzió | Nyelv | Letöltendő fájl | Honnan |
|---|---|---|---|
| **1848 v1.3** – eredeti magyar kiadás | magyar | `1848install13.exe` | [a régi sulinet.hu oldal archívuma](https://web.archive.org/web/20070815131229/http://www.48.sulinet.hu/install13/1848install13.exe) |
| **1848 v1.3** – nemzetközi kiadás (Matrix Games / Battlefront) | angol, a javítással magyar is | `1848.rar`, benne az `1848-Freedownload.exe` | [archive.org](https://archive.org/details/1848_game) |
| **Pro Libertate v1.2** | magyar | `PLInstall12.exe` | [letoltokozpont.hu](https://letoltokozpont.hu/letoltes_programok_reszletes.php?a=1149&k=23) |
| **Pro Libertate v1.50** | magyar | `PLInstall150.exe` | [Index Fórum](https://indexforum.hu/Article/showArticle?la=55944833&t=9119130), 648-as hozzászólás |
| **Pro Libertate v1.70** | magyar | `PL170javito.zip`, az 1.50-re kell rámásolni | [Index Fórum](https://indexforum.hu/Article/showArticle?la=55944833&t=9119130), 648-as hozzászólás |
| **Hunyadi hadai v1.00** | magyar | `Hunyadi_install_x.0..exe` | [Index Fórum](https://indexforum.hu/Article/showArticle?la=55944833&t=9119130), 649-es hozzászólás |

- **Melyik 1848-at válaszd?** Ha magyarul játszanál, az eredeti magyar kiadás a legegyszerűbb. Ennek a programfájlja nem `1848.exe`, hanem `SzHarc.exe`; a telepítő ezt is felismeri (a 0.4.1-es verziótól).
- Az Index Fórumon található régebbi, nem hivatalos Windows 10-es javítócsomagokat **ne telepítsd** ezzel együtt: módosíthatják a játék programfájlját, és akkor a telepítő nem tudja javítani.
- Más kiadásod van? A telepítő figyelmeztet, ha azzal még nem volt kipróbálva a javítás. Ha megírod az [Issues](https://github.com/horton100-project/Horton-HuszarGame-Fixes/issues) oldalon, honnan van meg a játék, az is felkerülhet a listára.

## Telepítés

1. Telepítsd az eredeti játékot a fenti táblázatból.
2. Töltsd le a **Releases** oldalról a legfrissebb **`Horton-HuszarGame-Fixes-Telepito.exe`**-t, és indítsd el. A telepítő megkeresi a játékokat; ha valamelyiket nem találja, a **Tallózás...** gombbal mutasd meg a mappáját. A következő oldalon választhatod ki a [kiegészítőket](#kiegészítők).
3. Indítsd a játékot az új asztali parancsikonnal (vagy a Start menü „Huszár Games javítás” mappájából). Az 1848 nemzetközi kiadása indításkor megkérdezi a nyelvet.

> **„A Windows megvédte a számítógépét”** – a telepítő nincs digitálisan aláírva, ezért a Windows SmartScreen figyelmeztethet. Ha innen, a Releases oldalról töltötted le: **További információ → Futtatás mindenképpen**.

A telepítő felismeri, melyik kiadás van a gépen (MD5), az eredetihez nem nyúl, hanem egy javított másolatot készít. Ha a kiadás eltér az eddig kipróbáltaktól, de a javítás alkalmazható rá, figyelmeztetés után az is feltelepíthető. Eltávolítás: Windows **Gépház → Alkalmazások** → „Huszár Games játékok – Windows 10/11 javítás”; ez az 1848 eredeti angol szövegeit és a Pro Libertate eredeti térképét is visszaállítja.

### Telepítés Linuxra (Ubuntu, Linux Mint)

A 0.11.0-s verziótól van linuxos csomag is. A [Wine](https://www.winehq.org/) segítségével futtatja a játékokat, és mindent magától beállít.

> **Kísérleti változat:** Ubuntu 26.04-en, virtuális gépen próbáltuk, mindhárom játékkal több kört játszva. Ubuntu 24.04-en, amelyre a Linux Mint 22 épül, a telepítést és az indítást ellenőriztük. **Várjuk a visszajelzéseket**, főleg valódi gépekről és Linux Mintről, az [Issues](https://github.com/horton100-project/Horton-HuszarGame-Fixes/issues) oldalon.

1. Töltsd le az eredeti játékot a [fenti táblázatból](#támogatott-kiadások-és-letöltésük). Ne indítsd el, csak hagyd a Letöltések mappában.
2. Töltsd le a **Releases** oldalról a legfrissebb **`huszar-games_…_all.deb`** fájlt, és dupla kattintással telepítsd. Az első alkalommal a Wine is települ, ez több percig tarthat, és közben úgy tűnhet, mintha semmi sem történne. Ha a grafikus telepítő elakad, nyiss terminált a Letöltések mappában, és írd be: `sudo apt install ./huszar-games_*_all.deb`
3. Indítsd el a **Huszár Games** programot az alkalmazások közül, válaszd a **Már letöltöttem a játékot, telepítsük** sort, és mutasd meg a letöltött fájlt. A többi magától megy, 1-3 perc alatt.
4. A játék ezután a program listájából, az alkalmazások közül vagy az asztalról indítható.

- **Pro Libertate v1.70:** előbb a `PLInstall150.exe`, utána ugyanígy a `PL170javito.zip` fájlt add hozzá.
- A nemzetközi 1848 (`1848.rar`) telepítője megjelenik, mert a licencét neked kell elfogadnod. Kattints rajta végig.
- Ha valami nem működik, a program **Hibajelentés készítése** sora egy fájlt tesz az asztalra. Csatold az [Issues](https://github.com/horton100-project/Horton-HuszarGame-Fixes/issues) oldalon.
- **Eltávolítás:** előbb a programban a **Minden játék törlése…** (ez a mentéseidet is törli), utána `sudo apt remove huszar-games`.
- Csak a szokásos, Intel/AMD processzoros gépeken működik. Más disztribúcióhoz még nincs csomag.

### Telepítés PowerShellből (haladóknak)

A `Horton-HuszarGame-Fixes.zip` kicsomagolása után, a játék mappáját megadva:

```powershell
powershell -ExecutionPolicy Bypass -File .\telepites.ps1 -JatekMappa "C:\Matrix Games\1848"
```

Indítás: `1848_inditas.exe` (1848, nemzetközi kiadás), `1848_ablakos.exe` (1848, eredeti magyar kiadás), `Libertate_ablakos.exe` (Pro Libertate), `Hunyadi_ablakos.exe` (Hunyadi hadai). A Pro Libertate v1.70 kampányszerkesztőjéből `Kampanyszerkeszto_ablakos.exe` készül. A mentésszerkesztő is a csomagban van; a Halifax-javítást csak az ablakos telepítő tudja feltenni. A toborzás meglévő seregbe a `-ToborzasSeregbe` kapcsolóval kérhető.

## Magyar fordítás

A Matrix Games kiadás szövegeinek egy része angol (oktató hadjárat, hadjárat-bevezetők, győzelmi és vereség-levelek, terep-, egység- és képességnevek). Ezek magyar fordítását (`nyelv/hu`) mi készítettük, és a telepítő feltelepíti. Az indítóban a **Magyar** / **English** gombbal lehet váltani, az eredeti angol fájlokat az indító első váltáskor elmenti.

A fordítások a játék eredeti szövegein alapulnak, ezek a **Huszár Games** (és a Matrix Games kiadás) munkái. A Huszár Games saját, eredeti magyar szövegeit (pl. az első hadjárat bevezetője) **nem tesszük közzé, amíg engedélyt nem kapunk a felhasználásukra** – ezeket a telepítő a felhasználó saját, telepített példányából veszi. Ha az engedély megérkezik, a teljes magyarítás bekerül a tárolóba. Ha a jogtulajdonos bármely rész eltávolítását kéri, azonnal eltávolítjuk.

## Felépítés

- `src/v1848fx/` – a javító DLL (C, MIT licenc): monitor- és ablakkezelés, térkép-nézet mérete, átlátszóság, magyar szövegek, a Pro Libertate toborzása meglévő seregbe (`toborzas.h`)
- `src/launcher/` – nyelvválasztó indító (C, MIT licenc)
- `nyelv/hu/` – saját magyar fordítások (a játék szövegei alapján)
- `src/d3drm/` – a Wine `d3drm` fordításához szükséges kiegészítők (LGPL-2.1)
- `build.sh` – minden bináris fordítása MinGW-vel (Linux / WSL)
- `src/telepito/` – ablakos telepítő (NSIS + C, MIT licenc)
- `src/halifax/` – a Halifax-javítás (C, MIT licenc); a képek veszteségmentes módosításához a [libjpeg-turbo](https://github.com/libjpeg-turbo/libjpeg-turbo) könyvtárat használja
- `src/hadjarat/` – az új 1848-hadjárat összeállítása a gyári hadjáratból (C, MIT licenc) a bécsi felkelés leírása és a megosztható hadjáratfájl (`csomag.c`)
- `src/szerkeszto/` – Huszár Games mentésszerkesztő (C, MIT licenc)
- `src/linux/` – a linuxos csomag (bash + zenity, C, MIT licenc)
- `telepites.ps1` – parancssoros telepítő
- `.github/workflows/release.yml` – automatikus build és kiadás tag-re

## Fordítás

```bash
sudo apt install gcc-mingw-w64-i686 nsis git zip cmake make dpkg
./build.sh
```

---

# 1848, Pro Libertate & Hunyadi hadai – Windows 10/11 fix (English)

Unofficial compatibility fix for **1848**, **Pro Libertate** and **Hunyadi hadai** (Hussar Games, 2005–2008, freeware turn-based strategy games) so they run on Windows 10/11 again. This repository contains **no game files**; it patches your existing installation (1848 v1.3: Matrix Games / Battlefront freeware edition or the original Hungarian edition; Pro Libertate v1.2, v1.50 or v1.70; Hunyadi hadai v1.00).

📣 **News and updates on Facebook** (in Hungarian): [Horton 100 Gaming Tech](https://www.facebook.com/profile.php?id=61552259891042)

Fixes: missing `D3DRM.dll` (built from Wine), no 16-bit fullscreen mode, failing map surface creation, multi-monitor window placement, full-screen game window with correct map scrolling, colour-key transparency of 16-bit sprites, Hungarian strings left in English, language selector launcher.

Hungarian translation of the English texts is included (our own work, based on the game's texts); Hussar Games' original Hungarian texts are not published until we receive permission and are taken from your own installation.

**New campaign for 1848: Vienna Uprising (since 0.10.0)** – a new line appears in the campaign list. October to December 1848, playable on both sides and with both editions: Bem defends Vienna, the Hungarian army stands at Parndorf, and Windisch-Grätz is closing in. Only the list of changes and our own texts are included; the installer builds the campaign from the factory autumn campaign of your own game. Troop numbers follow published figures where available and are estimates elsewhere.

**Optional extras** (not ticked by default in the installer):
- **Halifax fix** (Pro Libertate, since 0.5.0) – in the original American map Halifax is surrounded by sea and cannot be attacked. The fix adds a shore below the town so it can be captured from the sea. It changes four map files of your own installation; the originals are backed up and restored on uninstall.
- **Recruit into existing armies** (Pro Libertate, since 0.8.0) – in the original game recruited units always form a new army that has to be merged by hand. With this extra the game asks which of your armies in the town they should join, or whether to form a new one. Not available in network games. Command line: `-ToborzasSeregbe`.
- **Hussar Games saved game editor** (Hungarian interface; all three games since 0.6.0) – change morale, readiness, experience, supply and strength of armies in your saved games, plus money and resources in Pro Libertate and Hunyadi hadai, and towns in Pro Libertate. Since 0.7.0 it shows the armies on the game's own map (read from your installation), where they can be moved with the mouse, new armies can be created with any idle general of the game, and existing ones can be edited unit by unit or given to another general. It backs up every save it overwrites. Since 0.7.0 it can also edit the starting positions of the built-in campaigns of all three games and of your own Pro Libertate campaigns.
  - **Make your own 1848 campaigns (since 0.10.0)** – start from any existing campaign, set its name, dates, picture and briefings, place the armies and choose the owner of the towns on the map. Export it to a small `.hadjarat` file (only your changes and texts, no game files) that others can import, in either edition of the game. With more than one custom campaign, click *Custom campaigns* in the campaign list to choose. The editor itself is in Hungarian.

Since 0.7.0 the installer also fixes the official **Pro Libertate v1.70 campaign editor** (`Libertate Editor.exe`, English interface) if it is in the game folder: a patched copy named `Kampanyszerkeszto_ablakos.exe` and a Start menu shortcut are created, the original file is left untouched.

Download the original games (all freeware):
- **1848** – Matrix Games / Battlefront edition, v1.3 (English; `1848.rar` containing `1848-Freedownload.exe`): <https://archive.org/details/1848_game>
- **1848** – original Hungarian edition, v1.3 (`1848install13.exe`): <https://web.archive.org/web/20070815131229/http://www.48.sulinet.hu/install13/1848install13.exe>
- **Pro Libertate** – v1.2 (`PLInstall12.exe`): <https://letoltokozpont.hu/letoltes_programok_reszletes.php?a=1149&k=23>
- **Pro Libertate** v1.50 (`PLInstall150.exe`) with the official 1.70 patch (`PL170javito.zip`, copy it over 1.50), and **Hunyadi hadai** v1.00: posts by bulldozerecske in the Index Fórum topic: <https://indexforum.hu/Article/showArticle?la=55944833&t=9119130>

Install: download **`Horton-HuszarGame-Fixes-Telepito.exe`** from **Releases** and run it; it finds the installed games, creates shortcuts and can be uninstalled from Windows Settings. The installer is not code-signed, so SmartScreen may warn you (**More info → Run anyway**).

**Linux (experimental, since 0.11.0):** download the original game and **`huszar-games_…_all.deb`** from **Releases**, install the package (`sudo apt install ./huszar-games_*_all.deb`; Wine is installed with it, which may take several minutes), start **Huszár Games** from your applications and choose the downloaded game file. Everything else is set up automatically. Tested on Ubuntu 26.04 in a virtual machine; installation and start-up also checked on Ubuntu 24.04, the base of Linux Mint 22. Feedback is welcome on the Issues page.

Command line alternative: download `Horton-HuszarGame-Fixes.zip`, unpack it, run `telepites.ps1 -JatekMappa "<game folder>"` in PowerShell (the game is detected automatically), then start `1848_inditas.exe` (1848, international edition), `1848_ablakos.exe` (1848, original Hungarian edition), `Libertate_ablakos.exe` (Pro Libertate) or `Hunyadi_ablakos.exe` (Hunyadi hadai).

Licenses: own code MIT; `d3drm.dll` LGPL-2.1 (Wine); libjpeg-turbo IJG/BSD licence (this software is based in part on the work of the Independent JPEG Group). The game itself belongs to its rights holders.

*Made with the help of Claude (Anthropic).*
