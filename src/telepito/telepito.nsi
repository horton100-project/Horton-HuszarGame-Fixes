; Horton-HuszarGame-Fixes grafikus telepito - Copyright (c) 2026 Szilvasi David, MIT License.
; A build.sh forditja (makensis), a dist\ mappa tartalmabol:
;   makensis -DVERZIO=0.4.0 -DDIST=../../dist -DKI=../../Horton-HuszarGame-Fixes-Telepito.exe telepito.nsi
; A fajl UTF-8 BOM-mal van mentve, igy marad.
Unicode true
!ifndef VERZIO
  !define VERZIO "0.0.0"
!endif
!ifndef DIST
  !define DIST "../../dist"
!endif
!ifndef KI
  !define KI "../../Horton-HuszarGame-Fixes-Telepito.exe"
!endif

!define NEV     "Horton-HuszarGame-Fixes"
!define WEB     "https://github.com/horton100-project/Horton-HuszarGame-Fixes"
!define REGUN   "Software\Microsoft\Windows\CurrentVersion\Uninstall\${NEV}"
!define REG     "Software\${NEV}"
!define MENU    "$SMPROGRAMS\Huszár Games javítás"

!include MUI2.nsh
!include nsDialogs.nsh
!include LogicLib.nsh
!include WinMessages.nsh
!include StrFunc.nsh
${Using:StrFunc} StrLoc

Name "$(cim)"
Caption "$(cim) ${VERZIO}"
OutFile "${KI}"
InstallDir "$PROGRAMFILES32\${NEV}"
RequestExecutionLevel admin
SetCompressor /SOLID lzma
ManifestDPIAware true
ManifestSupportedOS all
BrandingText "${NEV} ${VERZIO}"
ShowInstDetails nevershow
ShowUninstDetails nevershow
!pragma warning disable 6010 ; nem hasznalt StrFunc-valtozatok

VIProductVersion "${VERZIO}.0"
VIAddVersionKey "ProductName"     "${NEV}"
VIAddVersionKey "FileDescription" "1848, Pro Libertate, Hunyadi hadai - Windows 10/11 fix"
VIAddVersionKey "FileVersion"     "${VERZIO}"
VIAddVersionKey "ProductVersion"  "${VERZIO}"
VIAddVersionKey "LegalCopyright"  "(c) 2026 Szilvasi David - MIT License"

; ---------------------------------------------------------------- valtozok
; Minden jatekhoz: Mappa, Allapot (0 nincs meg, 1 rendben, 2 nem javithato, 3 nem tesztelt kiadas), Kell (pipa), ablakelemek
!macro JatekValtozok N
  Var Mappa${N}
  Var Allapot${N}
  Var Kell${N}
  Var hPipa${N}
  Var hMappa${N}
  Var hAllapot${N}
!macroend
!insertmacro JatekValtozok 0
!insertmacro JatekValtozok 1
!insertmacro JatekValtozok 2
Var Kerestunk
Var AsztalKell
Var hAsztal
Var hBetu

; ---------------------------------------------------------------- oldalak
!define MUI_ICON   "ikon.ico"
!define MUI_UNICON "ikon.ico"
!define MUI_WELCOMEFINISHPAGE_BITMAP "oldal.bmp"
!define MUI_ABORTWARNING
!define MUI_LANGDLL_ALLLANGUAGES

!define MUI_WELCOMEPAGE_TITLE "$(udv_cim)"
!define MUI_WELCOMEPAGE_TEXT  "$(udv_szoveg)"
!insertmacro MUI_PAGE_WELCOME
Page custom JatekokOldal JatekokTovabb
!insertmacro MUI_PAGE_INSTFILES
!define MUI_FINISHPAGE_TITLE "$(kesz_cim)"
!define MUI_FINISHPAGE_TEXT  "$(kesz_szoveg)"
!define MUI_FINISHPAGE_LINK "$(kesz_link)"
!define MUI_FINISHPAGE_LINK_LOCATION "${WEB}"
!define MUI_FINISHPAGE_NOREBOOTSUPPORT
!insertmacro MUI_PAGE_FINISH

!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES

!insertmacro MUI_LANGUAGE "Hungarian"
!insertmacro MUI_LANGUAGE "English"
!insertmacro MUI_RESERVEFILE_LANGDLL

!macro Szoveg AZON HU EN
  LangString ${AZON} ${LANG_HUNGARIAN} "${HU}"
  LangString ${AZON} ${LANG_ENGLISH}   "${EN}"
!macroend
!define Szoveg "!insertmacro Szoveg"

${Szoveg} cim "Huszár Games játékok – Windows 10/11 javítás" "Hussar Games – Windows 10/11 fix"
${Szoveg} udv_cim "Játsszunk újra!" "Let's play again!"
${Szoveg} udv_szoveg \
  "Ez a program Windows 10 és Windows 11 alatt is játszhatóvá teszi a Huszár Games ingyenes játékait:$\r$\n$\r$\n    •  1848$\r$\n    •  Pro Libertate$\r$\n    •  Hunyadi hadai$\r$\n$\r$\nA játékokat nem tartalmazza: előbb telepítsd az eredeti játékot, utána futtasd ezt.$\r$\n$\r$\nAz eredeti játékprogramot nem módosítja, hanem javított másolatot készít mellé. Később a Windows beállításaiban, az alkalmazások között eltávolítható.$\r$\n$\r$\nA „Tovább” gombra kattintva megkeresem a gépen a játékokat." \
  "This program makes the freeware games of Hussar Games playable on Windows 10 and Windows 11:$\r$\n$\r$\n    •  1848$\r$\n    •  Pro Libertate$\r$\n    •  Hunyadi hadai$\r$\n$\r$\nThe games are not included: install the original game first, then run this program.$\r$\n$\r$\nThe original game program is left untouched; a fixed copy is created next to it. You can uninstall the fix later in Windows Settings, under Apps.$\r$\n$\r$\nClick Next to search for the games on this computer."
${Szoveg} j_cim "Melyik játékot javítsam?" "Which games should be fixed?"
${Szoveg} j_alcim "A megtalált játékok be vannak jelölve. Ha valamelyik hiányzik, mutasd meg a mappáját." "Games found are ticked. If one is missing, select its folder."
${Szoveg} kereses "Játékok keresése a gépen..." "Searching for the games..."
${Szoveg} tallozas "Tallózás..." "Browse..."
${Szoveg} valaszd "Válaszd ki a játék mappáját:" "Select the game's folder:"
${Szoveg} a_nincs "nem találom" "not found"
${Szoveg} a_nincsitt "ebben a mappában nincs meg" "not in this folder"
${Szoveg} a_jo "megvan:" "found:"
${Szoveg} a_mas "nem támogatott verzió" "unsupported version"
${Szoveg} a_ism "megvan, de nem tesztelt kiadás" "found, but untested edition"
${Szoveg} asztal "Parancsikon az asztalra" "Create desktop shortcuts"
${Szoveg} letoltes "Még nincs meg a játék? Innen letöltheted." "Don't have the game yet? Download it here."
${Szoveg} h_semmi "Nincs bejelölve egyetlen játék sem.$\r$\n$\r$\nHa a játék már telepítve van, a „Tallózás...” gombbal mutasd meg a mappáját. Ha még nincs, előbb telepítsd az eredeti játékot." "No game is ticked.$\r$\n$\r$\nIf the game is already installed, use Browse... to select its folder. If not, install the original game first."
${Szoveg} h_nincs "ebben a mappában nem található. Válaszd ki a játék mappáját a „Tallózás...” gombbal, vagy vedd ki előle a pipát." "was not found in this folder. Use Browse... to select the game's folder, or untick it."
${Szoveg} h_mas "megvan, de ezt a programfájlt nem tudom javítani. Lehet, hogy egy korábbi javítócsomag már módosította, vagy ismeretlen verzió.$\r$\n$\r$\nTámogatott verziók: 1848 v1.3 (magyar és Matrix Games), Pro Libertate v1.2 / v1.50 / v1.70, Hunyadi hadai v1.00.$\r$\n$\r$\nTelepítsd újra az eredeti játékot, vagy vedd ki előle a pipát." "was found, but its program file cannot be fixed. It may have been modified by an earlier patch, or it is an unknown version.$\r$\n$\r$\nSupported versions: 1848 v1.3 (Hungarian and Matrix Games), Pro Libertate v1.2 / v1.50 / v1.70, Hunyadi hadai v1.00.$\r$\n$\r$\nReinstall the original game, or untick it."
${Szoveg} h_ism \
  "ezzel a kiadással még nem próbáltam a javítást.$\r$\n$\r$\nA gépeden lévő játék eltér az eddig kipróbált változatoktól. Ettől még működhet, ezért ha szeretnéd, feltelepítheted. Az eredeti játékod nem változik, a javítás bármikor eltávolítható.$\r$\n$\r$\nHa hibát találsz, kérlek, jelezd, mit tapasztaltál, és honnan van meg a játék, hogy ehhez a kiadáshoz is hozzá tudjam igazítani.$\r$\n$\r$\nTelepítsem így is?" \
  "I have not tested the fix with this edition yet.$\r$\n$\r$\nThe game on your computer differs from the editions tested so far. It may still work, so you can install the fix if you like. Your original game is left untouched and the fix can be removed at any time.$\r$\n$\r$\nIf you find a problem, please tell me what happened and where you got the game, so I can adapt the fix to this edition too.$\r$\n$\r$\nInstall anyway?"
${Szoveg} h_olvas "Nem tudom beolvasni a játék programfájlját:" "Cannot read the game's program file:"
${Szoveg} h_iras "Nem tudom elkészíteni a javított programot. Ha fut a játék, lépj ki belőle, és próbáld újra.$\r$\n$\r$\nMappa:" "Cannot write the fixed program. If the game is running, close it and try again.$\r$\n$\r$\nFolder:"
${Szoveg} h_megszakadt "A telepítés megszakadt." "Installation aborted."
${Szoveg} m_javitas "Javítás:" "Fixing:"
${Szoveg} kesz_cim "Kész, indulhat a játék!" "Done, enjoy the game!"
${Szoveg} kesz_szoveg "A javítás elkészült.$\r$\n$\r$\nA játékot mostantól az asztali parancsikonnal vagy a Start menü „Huszár Games javítás” mappájából indítsd, ne a régi ikonnal.$\r$\n$\r$\nAz 1848 nemzetközi kiadása indításkor megkérdezi, hogy magyarul vagy angolul szeretnél játszani." "The fix has been installed.$\r$\n$\r$\nFrom now on, start the game with the new desktop shortcut or from the “Huszár Games javítás” folder in the Start menu, not with the old icon.$\r$\n$\r$\nThe international edition of 1848 asks whether you want to play in Hungarian or English."
${Szoveg} kesz_link "A javítás honlapja" "Project page"
${Szoveg} ablakos "(Windows 11 javítás)" "(Windows 11 fix)"
${Szoveg} u_fut "Fut a játék. Lépj ki belőle, és próbáld újra." "The game is running. Close it and try again."
${Szoveg} u_nyelv "Az eredeti angol szövegeket nem sikerült visszaállítani. A mentésük itt marad:" "The original English texts could not be restored. The backup is kept here:"

; ---------------------------------------------------------------- telepito: segedek

; KI<N>: javitott masolat (alapesetben ezt inditja a parancsikon)
!define KI0  "1848_ablakos.exe"
!define KI1  "Libertate_ablakos.exe"
!define KI2  "Hunyadi_ablakos.exe"
!define JNEV0 "1848"
!define JNEV1 "Pro Libertate"
!define JNEV2 "Hunyadi hadai"

!macro Ellenorzes N         ; -> $Allapot<N>, $R9: a felismert verzio neve
  Push $R0
  StrCpy $R0 $Mappa${N}
  System::Call '$PLUGINSDIR\javito.dll::Ellenoriz(i ${N}, w R0, w .R9) i .s'
  Pop $Allapot${N}
  Pop $R0
!macroend

!macro KorabbiMappa N       ; elozo telepiteskor hasznalt mappa, ha meg ott a jatek
  ReadRegStr $0 HKLM "${REG}" "Mappa${N}"
  ${If} $0 != ""
    StrCpy $Mappa${N} $0
    !insertmacro Ellenorzes ${N}
  ${EndIf}
  ${If} $Allapot${N} <> 1
  ${AndIf} $Allapot${N} <> 3
    StrCpy $Mappa${N} $R${N}
    !insertmacro Ellenorzes ${N}
  ${EndIf}
  ${If} $Allapot${N} = 1
    StrCpy $Kell${N} ${BST_CHECKED}
  ${ElseIf} $Allapot${N} = 3
  ${AndIfNot} ${Silent}                     ; csendes modban nincs kit megkerdezni
    StrCpy $Kell${N} ${BST_CHECKED}
  ${Else}
    StrCpy $Kell${N} ${BST_UNCHECKED}
  ${EndIf}
!macroend

Function Kereses
  ${If} $Kerestunk == 1
    Return
  ${EndIf}
  StrCpy $Kerestunk 1
  System::Call '$PLUGINSDIR\javito.dll::Keres(w .R0, w .R1, w .R2) i .r0'
  !insertmacro KorabbiMappa 0
  !insertmacro KorabbiMappa 1
  !insertmacro KorabbiMappa 2
FunctionEnd

Function .onInit
  !insertmacro MUI_LANGDLL_DISPLAY
  SetShellVarContext all
  InitPluginsDir
  File "/oname=$PLUGINSDIR\javito.dll" "${DIST}/../build/javito.dll"
  StrCpy $AsztalKell ${BST_CHECKED}
  ${If} ${Silent}
    Call Kereses
  ${EndIf}
FunctionEnd

; A segedkonyvtarat el kell engedni, kulonben az ideiglenes mappa nem torolheto
Function Elenged
  ${For} $1 1 20
    System::Call 'kernel32::GetModuleHandleW(w "$PLUGINSDIR\javito.dll") p .r0'
    ${If} $0 P= 0
      ${ExitFor}
    ${EndIf}
    System::Call 'kernel32::FreeLibrary(p r0)'
  ${Next}
FunctionEnd
Function .onGUIEnd
  Call Elenged
FunctionEnd

; ---------------------------------------------------------------- jatekvalaszto oldal

!macro AllapotKiir N
  !insertmacro Ellenorzes ${N}
  ${If} $Allapot${N} = 1
    ${NSD_SetText} $hAllapot${N} "$(a_jo) $R9"
    SetCtlColors $hAllapot${N} 0x1B7A34 transparent
  ${ElseIf} $Allapot${N} = 3
    ${NSD_SetText} $hAllapot${N} "$(a_ism)"
    SetCtlColors $hAllapot${N} 0x9A5B00 transparent
  ${ElseIf} $Allapot${N} = 2
    ${NSD_SetText} $hAllapot${N} "$(a_mas)"
    SetCtlColors $hAllapot${N} 0xB3261E transparent
  ${ElseIf} $Mappa${N} == ""
    ${NSD_SetText} $hAllapot${N} "$(a_nincs)"
    SetCtlColors $hAllapot${N} 0x666666 transparent
  ${Else}
    ${NSD_SetText} $hAllapot${N} "$(a_nincsitt)"
    SetCtlColors $hAllapot${N} 0xB3261E transparent
  ${EndIf}
  ShowWindow $hAllapot${N} ${SW_HIDE}      ; atlatszo hatterhez ujra kell rajzoltatni
  ShowWindow $hAllapot${N} ${SW_SHOW}
!macroend

!macro JatekFuggvenyek N
  Function MappaValtozott${N}
    Pop $0
    ${NSD_GetText} $hMappa${N} $Mappa${N}
    !insertmacro AllapotKiir ${N}
    ${If} $Allapot${N} = 1
    ${OrIf} $Allapot${N} = 3
      ${NSD_Check} $hPipa${N}
    ${Else}
      ${NSD_Uncheck} $hPipa${N}
    ${EndIf}
  FunctionEnd
  Function Talloz${N}
    Pop $0
    nsDialogs::SelectFolderDialog "$(valaszd) ${JNEV${N}}" "$Mappa${N}"
    Pop $0
    ${If} $0 != error
      ; ha egy szinttel feljebb mutatott, az almappaban is megkeressuk
      System::Call '$PLUGINSDIR\javito.dll::Pontosit(i ${N}, w r0, w .r1) i .r2'
      ${NSD_SetText} $hMappa${N} $1       ; ez meghivja a MappaValtozott-at
    ${EndIf}
  FunctionEnd
!macroend
!insertmacro JatekFuggvenyek 0
!insertmacro JatekFuggvenyek 1
!insertmacro JatekFuggvenyek 2

!macro JatekSor N Y1 Y2
  ${NSD_CreateCheckbox} 0 ${Y1}u 110u 11u "${JNEV${N}}"
  Pop $hPipa${N}
  SendMessage $hPipa${N} ${WM_SETFONT} $hBetu 1
  ${NSD_SetState} $hPipa${N} $Kell${N}
  ${NSD_CreateLabel} 112u ${Y1}u 188u 10u ""
  Pop $hAllapot${N}
  ${NSD_AddStyle} $hAllapot${N} ${SS_RIGHT}
  ${NSD_CreateText} 11u ${Y2}u 229u 13u "$Mappa${N}"
  Pop $hMappa${N}
  ${NSD_OnChange} $hMappa${N} MappaValtozott${N}
  ${NSD_CreateButton} 244u ${Y2}u 56u 13u "$(tallozas)"
  Pop $0
  ${NSD_OnClick} $0 Talloz${N}
  !insertmacro AllapotKiir ${N}
!macroend

Function LetoltesKatt
  Pop $0
  ExecShell open "${WEB}#támogatott-kiadások-és-letöltésük"
FunctionEnd

Function JatekokOldal
  !insertmacro MUI_HEADER_TEXT "$(j_cim)" "$(j_alcim)"
  ${If} $Kerestunk != 1
    Banner::show /NOUNLOAD /set 76 "$(kereses)" " "
    Call Kereses
    Banner::destroy
  ${EndIf}
  nsDialogs::Create 1018
  Pop $0
  ${If} $0 == error
    Abort
  ${EndIf}
  CreateFont $hBetu "$(^Font)" "$(^FontSize)" 700
  !insertmacro JatekSor 0 0 12
  !insertmacro JatekSor 1 35 47
  !insertmacro JatekSor 2 70 82
  ${NSD_CreateCheckbox} 0 107u 100% 11u "$(asztal)"
  Pop $hAsztal
  ${NSD_SetState} $hAsztal $AsztalKell
  ${NSD_CreateLink} 0 126u 100% 11u "$(letoltes)"
  Pop $0
  SetCtlColors $0 0x0B57D0 transparent
  ${NSD_OnClick} $0 LetoltesKatt
  nsDialogs::Show
FunctionEnd

!macro JatekEllenoriz N
  ${NSD_GetState} $hPipa${N} $Kell${N}
  ${If} $Kell${N} = ${BST_CHECKED}
    ${If} $Allapot${N} = 2
      MessageBox MB_OK|MB_ICONEXCLAMATION "${JNEV${N}}: $(h_mas)"
      Abort
    ${ElseIf} $Allapot${N} = 3
      MessageBox MB_YESNO|MB_ICONEXCLAMATION "${JNEV${N}}: $(h_ism)" IDYES +2
      Abort
    ${ElseIf} $Allapot${N} <> 1
      MessageBox MB_OK|MB_ICONEXCLAMATION "${JNEV${N}}: $(h_nincs)"
      Abort
    ${EndIf}
  ${EndIf}
!macroend

Function JatekokTovabb
  ${NSD_GetState} $hAsztal $AsztalKell
  !insertmacro JatekEllenoriz 0
  !insertmacro JatekEllenoriz 1
  !insertmacro JatekEllenoriz 2
  ${If} $Kell0 <> ${BST_CHECKED}
  ${AndIf} $Kell1 <> ${BST_CHECKED}
  ${AndIf} $Kell2 <> ${BST_CHECKED}
    MessageBox MB_OK|MB_ICONEXCLAMATION "$(h_semmi)"
    Abort
  ${EndIf}
FunctionEnd

; ---------------------------------------------------------------- telepites

!macro JatekTelepit N
  ${If} $Kell${N} = ${BST_CHECKED}
    DetailPrint "$(m_javitas) ${JNEV${N}} – $Mappa${N}"
    ; mas eredetu d3drm.dll megorzese (ha a javitas meg sosem volt fent)
    ${IfNot} ${FileExists} "$Mappa${N}\${KI${N}}"
    ${AndIf} ${FileExists} "$Mappa${N}\d3drm.dll"
    ${AndIfNot} ${FileExists} "$Mappa${N}\d3drm.dll.eredeti"
      Rename "$Mappa${N}\d3drm.dll" "$Mappa${N}\d3drm.dll.eredeti"
    ${EndIf}
    ${Do}
      StrCpy $R0 $Mappa${N}
      System::Call '$PLUGINSDIR\javito.dll::Javit(i ${N}, w R0) i .r1'
      ${If} $1 = 0
        ${ExitDo}
      ${EndIf}
      ${If} $1 = 4
        MessageBox MB_RETRYCANCEL|MB_ICONEXCLAMATION "$(h_iras) $Mappa${N}" /SD IDCANCEL IDRETRY +2
        Abort "$(h_megszakadt)"
      ${Else}
        MessageBox MB_OK|MB_ICONSTOP "$(h_olvas)$\r$\n$Mappa${N} ($1)" /SD IDOK
        Abort "$(h_megszakadt)"
      ${EndIf}
    ${Loop}
    SetOutPath "$Mappa${N}"
    File "${DIST}/v1848fx.dll"
    File "${DIST}/d3drm.dll"
    StrCpy $R8 "${KI${N}}"
    StrCpy $R0 $Mappa${N}
    System::Call '$PLUGINSDIR\javito.dll::EredetiExe(i ${N}, w R0, w .R7) i .r1'   ; az ikon forrasa
    !if ${N} == 0
      ; magyaritas es nyelvvalaszto indito csak a nemzetkozi (Matrix Games) kiadashoz kell
      StrCpy $R0 $Mappa0
      System::Call '$PLUGINSDIR\javito.dll::Nemzetkozi(w R0) i .r1'
      ${If} $1 = 1
      StrCpy $R8 "1848_inditas.exe"
      File "${DIST}/1848_inditas.exe"
      SetOutPath "$Mappa0\Nyelv\hu\Data"
      File "${DIST}/nyelv/hu/Data/*.*"
      StrCpy $R0 $Mappa0
      System::Call '$PLUGINSDIR\javito.dll::Bevezeto(w R0) i .r1'
      ; Az indito rendszergazdai jog nelkul cserelgeti a nyelvi fajlokat. A Program Files alatt
      ; ehhez irasi jog kell a jatek adatmappaira (S-1-5-32-545 = Felhasznalok).
      ${StrLoc} $1 "$Mappa0" "$PROGRAMFILES64" ">"
      ${If} $1 == 0
        nsExec::Exec '"$SYSDIR\icacls.exe" "$Mappa0\Data" /grant *S-1-5-32-545:(OI)(CI)M /T /C /Q'
        Pop $1
        nsExec::Exec '"$SYSDIR\icacls.exe" "$Mappa0\Nyelv" /grant *S-1-5-32-545:(OI)(CI)M /T /C /Q'
        Pop $1
        nsExec::Exec '"$SYSDIR\icacls.exe" "$Mappa0\locale" /grant *S-1-5-32-545:(OI)(CI)M /T /C /Q'
        Pop $1
      ${EndIf}
      ${EndIf}
    !endif
    ; a parancsikon munkamappaja a SetOutPath szerinti mappa
    SetOutPath "$Mappa${N}"
    CreateDirectory "${MENU}"
    CreateShortcut "${MENU}\${JNEV${N}}.lnk" "$Mappa${N}\$R8" "" "$R7" 0
    ${If} $AsztalKell = ${BST_CHECKED}
      CreateShortcut "$DESKTOP\${JNEV${N}} $(ablakos).lnk" "$Mappa${N}\$R8" "" "$R7" 0
      WriteRegStr HKLM "${REG}" "Asztal${N}" "$DESKTOP\${JNEV${N}} $(ablakos).lnk"
    ${EndIf}
    WriteRegStr HKLM "${REG}" "Mappa${N}" "$Mappa${N}"
  ${EndIf}
!macroend

Section
  ${If} ${Silent}
  ${AndIf} $Kell0 <> ${BST_CHECKED}
  ${AndIf} $Kell1 <> ${BST_CHECKED}
  ${AndIf} $Kell2 <> ${BST_CHECKED}
    SetErrorLevel 2
    Abort
  ${EndIf}
  ; az eltavolito az elso jatek elott keszul el, igy felbeszakadt telepites is eltavolithato
  SetOutPath "$INSTDIR"
  File "${DIST}/LICENSE"
  File "ikon.ico"
  SetOutPath "$INSTDIR\licenses"
  File "${DIST}/licenses/*.*"
  WriteUninstaller "$INSTDIR\Eltavolitas.exe"
  WriteRegStr HKLM "${REGUN}" "DisplayName"     "$(cim)"
  WriteRegStr HKLM "${REGUN}" "DisplayVersion"  "${VERZIO}"
  WriteRegStr HKLM "${REGUN}" "Publisher"       "Szilvási Dávid"
  WriteRegStr HKLM "${REGUN}" "URLInfoAbout"    "${WEB}"
  WriteRegStr HKLM "${REGUN}" "DisplayIcon"     "$INSTDIR\ikon.ico"
  WriteRegStr HKLM "${REGUN}" "InstallLocation" "$INSTDIR"
  WriteRegStr HKLM "${REGUN}" "UninstallString" '"$INSTDIR\Eltavolitas.exe"'
  WriteRegStr HKLM "${REGUN}" "QuietUninstallString" '"$INSTDIR\Eltavolitas.exe" /S'
  WriteRegDWORD HKLM "${REGUN}" "NoModify" 1
  WriteRegDWORD HKLM "${REGUN}" "NoRepair" 1
  WriteRegDWORD HKLM "${REGUN}" "EstimatedSize" 400
  WriteRegStr HKLM "${REG}" "Nyelv" "$LANGUAGE"

  !insertmacro JatekTelepit 0
  !insertmacro JatekTelepit 1
  !insertmacro JatekTelepit 2
  SetOutPath "$TEMP"
  ${If} ${Silent}
    Call Elenged
  ${EndIf}
SectionEnd

; ---------------------------------------------------------------- eltavolitas

Function un.onInit
  SetShellVarContext all
  ReadRegStr $0 HKLM "${REG}" "Nyelv"
  ${If} $0 != ""
    StrCpy $LANGUAGE $0
  ${EndIf}
FunctionEnd

!macro JatekEltavolit N
  ReadRegStr $Mappa${N} HKLM "${REG}" "Mappa${N}"
  ${If} $Mappa${N} != ""
    ${Do}
      Delete "$Mappa${N}\${KI${N}}"
      Delete "$Mappa${N}\v1848fx.dll"
      ${IfNot} ${FileExists} "$Mappa${N}\${KI${N}}"
      ${AndIfNot} ${FileExists} "$Mappa${N}\v1848fx.dll"
        ${ExitDo}
      ${EndIf}
      MessageBox MB_RETRYCANCEL|MB_ICONEXCLAMATION "${JNEV${N}}: $(u_fut)" /SD IDCANCEL IDRETRY +2
      Abort
    ${Loop}
    Delete "$Mappa${N}\d3drm.dll"
    Rename "$Mappa${N}\d3drm.dll.eredeti" "$Mappa${N}\d3drm.dll"
    !if ${N} == 0
      Delete "$Mappa0\1848_inditas.exe"
      ; az indito altal elmentett eredeti (angol) fajlok visszaallitasa
      ClearErrors
      ${If} ${FileExists} "$Mappa0\Nyelv\en\Data\*.*"
        CopyFiles /SILENT "$Mappa0\Nyelv\en\Data\*.*" "$Mappa0\Data"
      ${EndIf}
      ${If} ${FileExists} "$Mappa0\Nyelv\en\default.mo"
        CreateDirectory "$Mappa0\locale\en\LC_MESSAGES"
        CopyFiles /SILENT "$Mappa0\Nyelv\en\default.mo" "$Mappa0\locale\en\LC_MESSAGES"
      ${EndIf}
      ${If} ${Errors}
        MessageBox MB_OK|MB_ICONEXCLAMATION "$(u_nyelv)$\r$\n$Mappa0\Nyelv\en" /SD IDOK
      ${Else}
        RMDir /r "$Mappa0\Nyelv\en"
      ${EndIf}
      RMDir /r "$Mappa0\Nyelv\hu"
      RMDir "$Mappa0\Nyelv"
      Delete "$Mappa0\nyelv.ini"
    !endif
    ReadRegStr $0 HKLM "${REG}" "Asztal${N}"
    ${If} $0 != ""
      Delete "$0"
    ${EndIf}
    Delete "${MENU}\${JNEV${N}}.lnk"
    DeleteRegValue HKLM "${REG}" "Mappa${N}"
  ${EndIf}
!macroend

Section Uninstall
  !insertmacro JatekEltavolit 0
  !insertmacro JatekEltavolit 1
  !insertmacro JatekEltavolit 2
  RMDir "${MENU}"
  Delete "$INSTDIR\licenses\d3drm-LGPL-2.1.txt"
  Delete "$INSTDIR\licenses\d3drm-SOURCE.txt"
  RMDir "$INSTDIR\licenses"
  Delete "$INSTDIR\LICENSE"
  Delete "$INSTDIR\ikon.ico"
  Delete "$INSTDIR\Eltavolitas.exe"
  RMDir "$INSTDIR"
  DeleteRegKey HKLM "${REG}"
  DeleteRegKey HKLM "${REGUN}"
SectionEnd
