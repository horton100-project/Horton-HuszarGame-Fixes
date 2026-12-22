# Horton-HuszarGame-Fixes

## 1848, Pro Libertate és Hunyadi hadai – Windows 10/11 javítás

Nem hivatalos javítás a Huszár Games (Hussar Games) ingyenes, körökre osztott stratégiai játékához, hogy újra játszhatók legyenek Windows 10 és Windows 11 alatt:

- **1848** (2006) – az 1848–49-es forradalom és szabadságharc; a Matrix Games / Battlefront ingyenes kiadása, v1.3
- **Pro Libertate** (2006) – a Rákóczi-szabadságharc (1703–1711) és az amerikai függetlenségi háború; Huszár Games, v1.2, v1.50 és v1.70
- **Hunyadi hadai** (2008) – Hunyadi János háborúi; Huszár Games, v1.00

> **Fontos:** ez a tároló **nem tartalmazza a játékokat** és semmilyen részét (exe, grafika, szövegek). A játék a jogtulajdonosok (Huszár Games) tulajdona. A javítás a már telepített, eredeti játékot igazítja a mai Windowshoz.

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

## Telepítés

1. Telepítsd az eredeti játékot (mind ingyenes):
   - **1848** – Matrix Games / Battlefront kiadás, v1.3 (`1848-Freedownload.exe`): <https://archive.org/search?query=creator%3A%22Huszar+Games%22>
   - **Pro Libertate** – v1.2 (`PLInstall12.exe`): <https://letoltokozpont.hu/letoltes_programok_reszletes.php?a=1149&k=23>
   - **Pro Libertate** – v1.50 (`PLInstall150.exe`) és a hivatalos 1.70-es javítócsomag (`PL170javito.zip`, a 1.50-re kell rámásolni), valamint **Hunyadi hadai** v1.00: az Index Fórum „1848 magyar stratégiai játék” témájában (bulldozerecske hozzászólásai): <https://indexforum.hu/Article/showArticle?la=55944833&t=9119130>
2. Töltsd le a **Releases** oldalról a legfrissebb **`Horton-HuszarGame-Fixes-Telepito.exe`**-t, és indítsd el. A telepítő megkeresi a játékokat; ha valamelyiket nem találja, a **Tallózás...** gombbal mutasd meg a mappáját.
3. Indítsd a játékot az új asztali parancsikonnal (vagy a Start menü „Huszár Games javítás” mappájából). Az 1848 indításkor megkérdezi a nyelvet.

> **„A Windows megvédte a számítógépét”** – a telepítő nincs digitálisan aláírva, ezért a Windows SmartScreen figyelmeztethet. Ha innen, a Releases oldalról töltötted le: **További információ → Futtatás mindenképpen**.

A telepítő ellenőrzi, hogy az eredeti exe a várt verzió-e (MD5), az eredetihez nem nyúl, hanem egy javított másolatot készít. Eltávolítás: Windows **Gépház → Alkalmazások** → „Huszár Games játékok – Windows 10/11 javítás”; ez az 1848 eredeti angol szövegeit is visszaállítja.

### Telepítés PowerShellből (haladóknak)

A `Horton-HuszarGame-Fixes.zip` kicsomagolása után, a játék mappáját megadva:

```powershell
powershell -ExecutionPolicy Bypass -File .\telepites.ps1 -JatekMappa "C:\Matrix Games\1848"
```

Indítás: `1848_inditas.exe` (1848), `Libertate_ablakos.exe` (Pro Libertate), `Hunyadi_ablakos.exe` (Hunyadi hadai).

## Magyar fordítás

A Matrix Games kiadás szövegeinek egy része angol (oktató hadjárat, hadjárat-bevezetők, győzelmi és vereség-levelek, terep-, egység- és képességnevek). Ezek magyar fordítását (`nyelv/hu`) mi készítettük, és a telepítő feltelepíti. Az indítóban a **Magyar** / **English** gombbal lehet váltani, az eredeti angol fájlokat az indító első váltáskor elmenti.

A fordítások a játék eredeti szövegein alapulnak, ezek a **Huszár Games** (és a Matrix Games kiadás) munkái. A Huszár Games saját, eredeti magyar szövegeit (pl. az első hadjárat bevezetője) **nem tesszük közzé, amíg engedélyt nem kapunk a felhasználásukra** – ezeket a telepítő a felhasználó saját, telepített példányából veszi. Ha az engedély megérkezik, a teljes magyarítás bekerül a tárolóba. Ha a jogtulajdonos bármely rész eltávolítását kéri, azonnal eltávolítjuk.

## Felépítés

- `src/v1848fx/` – a javító DLL (C, MIT licenc): monitor- és ablakkezelés, térkép-nézet mérete, átlátszóság, magyar szövegek
- `src/launcher/` – nyelvválasztó indító (C, MIT licenc)
- `nyelv/hu/` – saját magyar fordítások (a játék szövegei alapján)
- `src/d3drm/` – a Wine `d3drm` fordításához szükséges kiegészítők (LGPL-2.1)
- `build.sh` – minden bináris fordítása MinGW-vel (Linux / WSL)
- `src/telepito/` – ablakos telepítő (NSIS + C, MIT licenc)
- `telepites.ps1` – parancssoros telepítő
- `.github/workflows/release.yml` – automatikus build és kiadás tag-re

## Fordítás

```bash
sudo apt install gcc-mingw-w64-i686 nsis git zip
./build.sh
```

---

# 1848, Pro Libertate & Hunyadi hadai – Windows 10/11 fix (English)

Unofficial compatibility fix for **1848**, **Pro Libertate** and **Hunyadi hadai** (Hussar Games, 2006–2008, freeware turn-based strategy games) so they run on Windows 10/11 again. This repository contains **no game files**; it patches your existing installation (1848: Matrix Games / Battlefront freeware edition v1.3; Pro Libertate v1.2, v1.50 or v1.70; Hunyadi hadai v1.00).

Fixes: missing `D3DRM.dll` (built from Wine), no 16-bit fullscreen mode, failing map surface creation, multi-monitor window placement, full-screen game window with correct map scrolling, colour-key transparency of 16-bit sprites, Hungarian strings left in English, language selector launcher.

Hungarian translation of the English texts is included (our own work, based on the game's texts); Hussar Games' original Hungarian texts are not published until we receive permission and are taken from your own installation.

Download the original games (all freeware):
- **1848** – Matrix Games / Battlefront edition, v1.3 (`1848-Freedownload.exe`): <https://archive.org/search?query=creator%3A%22Huszar+Games%22>
- **Pro Libertate** – v1.2 (`PLInstall12.exe`): <https://letoltokozpont.hu/letoltes_programok_reszletes.php?a=1149&k=23>
- **Pro Libertate** v1.50 (`PLInstall150.exe`) with the official 1.70 patch (`PL170javito.zip`, copy it over 1.50), and **Hunyadi hadai** v1.00: posts by bulldozerecske in the Index Fórum topic: <https://indexforum.hu/Article/showArticle?la=55944833&t=9119130>

Install: download **`Horton-HuszarGame-Fixes-Telepito.exe`** from **Releases** and run it; it finds the installed games, creates shortcuts and can be uninstalled from Windows Settings. The installer is not code-signed, so SmartScreen may warn you (**More info → Run anyway**).

Command line alternative: download `Horton-HuszarGame-Fixes.zip`, unpack it, run `telepites.ps1 -JatekMappa "<game folder>"` in PowerShell (the game is detected automatically), then start `1848_inditas.exe` (1848), `Libertate_ablakos.exe` (Pro Libertate) or `Hunyadi_ablakos.exe` (Hunyadi hadai).

Licenses: own code MIT; `d3drm.dll` LGPL-2.1 (Wine). The game itself belongs to its rights holders.

*Made with the help of Claude (Anthropic).*
