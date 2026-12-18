# 1848 – Windows 10/11 javítás

Nem hivatalos javítás a Huszár Games (Hussar Games) **1848** című, 2006-os, ingyenes körökre osztott stratégiai játékához, hogy újra játszható legyen Windows 10 és Windows 11 alatt.

> **Fontos:** ez a tároló **nem tartalmazza a játékot** és semmilyen részét (exe, grafika, szövegek). A játék a jogtulajdonosok (Huszár Games) tulajdona. A javítás a már telepített, eredeti játékot igazítja a mai Windowshoz.

## Mit javít?

| Probléma Windows 11 alatt | Megoldás |
|---|---|
| Hiányzó `D3DRM.dll` (a Windows Vista óta nincs a rendszerben) | `d3drm.dll` a Wine projekt nyílt forrásából fordítva |
| „Display mode cannot be changed (1024x768 16bit)” – nincs 16 bites teljes képernyős mód | a javított exe ablakos DirectDraw-módban fut |
| „Surface cannot be made” – a 3992×2594-es térképfelület nem jön létre | felületek a rendszermemóriában, 4 GB-os címtér (LAA) |
| Több monitoron szétcsúszó, félbevágott ablakok | a játék csak a fő monitort látja |
| A játékablak csak 1024×768, mögötte kilátszik a menü | a játékablak a teljes fő monitort kitölti, a térkép a monitor méretéhez igazodik |
| Kék háttér az egységek körül (16 bites sprite-ok 32 bites felületen) | átlátszó szín (color key) javítása |
| A magyar módban angolul maradt menüpontok és üzenetek | magyar szövegek, nyelvválasztó indító |

## Telepítés

1. Telepítsd az eredeti játékot (ingyenes, Matrix Games / Battlefront kiadás, v1.3, pl. `1848-Freedownload.exe`).
2. Töltsd le a legfrissebb `1848-win11-fix.zip`-et a **Releases** oldalról, és csomagold ki.
3. PowerShellben futtasd (a játék mappáját add meg):
   ```powershell
   powershell -ExecutionPolicy Bypass -File .\telepites.ps1 -JatekMappa "C:\Matrix Games\1848"
   ```
4. Indítás: `1848_inditas.exe` a játék mappájában (nyelvválasztó: Magyar / English).

A telepítő ellenőrzi, hogy az eredeti `1848.exe` a várt verzió-e (MD5), az eredetihez nem nyúl, hanem egy javított másolatot készít (`1848_ablakos.exe`).

## Magyar fordítás

A Matrix Games kiadás szövegeinek egy része angol (oktató hadjárat, hadjárat-bevezetők, győzelmi és vereség-levelek, terep-, egység- és képességnevek). Ezek magyar fordítását (`nyelv/hu`) mi készítettük, és a telepítő feltelepíti. Az indítóban a **Magyar** / **English** gombbal lehet váltani, az eredeti angol fájlokat az indító első váltáskor elmenti.

A fordítások a játék eredeti szövegein alapulnak, ezek a **Huszár Games** (és a Matrix Games kiadás) munkái. A Huszár Games saját, eredeti magyar szövegeit (pl. az első hadjárat bevezetője) **nem tesszük közzé, amíg engedélyt nem kapunk a felhasználásukra** – ezeket a telepítő a felhasználó saját, telepített példányából veszi. Ha az engedély megérkezik, a teljes magyarítás bekerül a tárolóba. Ha a jogtulajdonos bármely rész eltávolítását kéri, azonnal eltávolítjuk.

## Felépítés

- `src/v1848fx/` – a javító DLL (C, MIT licenc): monitor- és ablakkezelés, térkép-nézet mérete, átlátszóság, magyar szövegek
- `src/launcher/` – nyelvválasztó indító (C, MIT licenc)
- `nyelv/hu/` – saját magyar fordítások (a játék szövegei alapján)
- `src/d3drm/` – a Wine `d3drm` fordításához szükséges kiegészítők (LGPL-2.1)
- `build.sh` – minden bináris fordítása MinGW-vel (Linux / WSL)
- `telepites.ps1` – telepítő
- `.github/workflows/release.yml` – automatikus build és kiadás tag-re

## Fordítás

```bash
sudo apt install gcc-mingw-w64-i686 git zip
./build.sh
```

---

# 1848 – Windows 10/11 fix (English)

Unofficial compatibility fix for **1848** (Hussar Games, 2006, freeware turn-based strategy) so it runs on Windows 10/11 again. This repository contains **no game files**; it patches your existing installation (Matrix Games / Battlefront freeware edition, v1.3).

Fixes: missing `D3DRM.dll` (built from Wine), no 16-bit fullscreen mode, failing map surface creation, multi-monitor window placement, full-screen game window with correct map scrolling, colour-key transparency of 16-bit sprites, Hungarian strings left in English, language selector launcher.

Hungarian translation of the English texts is included (our own work, based on the game's texts); Hussar Games' original Hungarian texts are not published until we receive permission and are taken from your own installation.

Install: run `telepites.ps1 -JatekMappa "<game folder>"`, then start `1848_inditas.exe`.

Licenses: own code MIT; `d3drm.dll` LGPL-2.1 (Wine). The game itself belongs to its rights holders.

*Made with the help of Claude (Anthropic).*
