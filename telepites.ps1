# 1848, Pro Libertate es Hunyadi hadai - Windows 10/11 javitas telepito / installer
# Hasznalat / usage (PowerShell):
#   powershell -ExecutionPolicy Bypass -File .\telepites.ps1 -JatekMappa "C:\Matrix Games\1848"
#   powershell -ExecutionPolicy Bypass -File .\telepites.ps1 -JatekMappa "C:\...\Pro_Libertate"
#   powershell -ExecutionPolicy Bypass -File .\telepites.ps1 -JatekMappa "C:\...\Hunyadi_hadai"
#
# A telepito NEM tartalmaz semmit az eredeti jatekokbol. A mar telepitett, eredeti exe-bol
# (1848 v1.3 Matrix/Battlefront es eredeti magyar kiadas; Pro Libertate v1.2, v1.50 vagy v1.70; Hunyadi hadai v1.00)
# keszit egy javitott masolatot (1848_ablakos.exe / Libertate_ablakos.exe / Hunyadi_ablakos.exe),
# az eredetihez nem nyul.
param(
    [string]$JatekMappa = "C:\Matrix Games\1848",
    [switch]$ToborzasSeregbe      # Pro Libertate: toborzas meglevo seregbe / recruit into existing armies
)
$ErrorActionPreference = 'Stop'
$here = Split-Path -Parent $MyInvocation.MyCommand.Path
function Say($hu, $en) { Write-Host "$hu  /  $en" }

$ascii = [System.Text.Encoding]::ASCII
$bytes = $null
function Patch([int]$offset, [byte[]]$old, [byte[]]$new) {
    for ($i = 0; $i -lt $old.Length; $i++) {
        if ($script:bytes[$offset + $i] -ne $old[$i]) { throw ("Varatlan tartalom / unexpected bytes at 0x{0:X}" -f $offset) }
    }
    for ($i = 0; $i -lt $new.Length; $i++) { $script:bytes[$offset + $i] = $new[$i] }
}

$exe1848 = Join-Path $JatekMappa '1848.exe'
if (-not (Test-Path $exe1848)) { $exe1848 = Join-Path $JatekMappa 'SzHarc.exe' }   # eredeti magyar kiadas
$exeLib  = Join-Path $JatekMappa 'Libertate.exe'
$exeHun  = Join-Path $JatekMappa 'Hunyadi.exe'
if (Test-Path $exe1848) {
    $jatek = '1848'; $exe = $exe1848; $out = Join-Path $JatekMappa '1848_ablakos.exe'
} elseif (Test-Path $exeLib) {
    $jatek = 'ProLibertate'; $exe = $exeLib; $out = Join-Path $JatekMappa 'Libertate_ablakos.exe'
} elseif (Test-Path $exeHun) {
    $jatek = 'Hunyadi'; $exe = $exeHun; $out = Join-Path $JatekMappa 'Hunyadi_ablakos.exe'
} else {
    Say "Nem talalom az 1848.exe-t (SzHarc.exe-t), a Libertate.exe-t vagy a Hunyadi.exe-t itt: $JatekMappa" "No 1848.exe (SzHarc.exe), Libertate.exe or Hunyadi.exe found in $JatekMappa"
    Say "Add meg a jatek mappajat: -JatekMappa ""C:\...""" "Pass the game folder with -JatekMappa"
    exit 1
}

# Tamogatott verziok (MD5) -> javitasok: version.dll helye, majd a DFM-ek FullScreen/SelectDriver helyei
$verziok = @{
    '76D53CBD937EEB57DA6609132FE3E312' = @{ Nev = '1848 v1.3 (Matrix Games)'; Ver = 0x15DD29; FS = @(0x1BD42D);      SD = @(0x1BD48A) }
    '227EE3B760F27E5DBF200DCF65692494' = @{ Nev = '1848 v1.3 (magyar)';  Ver = 0x135D29; FS = @(0x1922E4);           SD = @(0x192341); Magyar = $true }
    'AEE4EEDB0E08E8B31C4B34C264DECB67' = @{ Nev = 'Pro Libertate v1.2';  Ver = 0x1A9FD5; FS = @(0x249C53, 0x1D150B); SD = @(0x249CB0) }
    '8C8BCA6398DEE6319474FD529251F819' = @{ Nev = 'Pro Libertate v1.50'; Ver = 0x1D8FBD; FS = @(0x204BB2, 0x2785BA); SD = @(0x204C0F, 0x278617) }
    'FAD794C867421B6D3806BE3578B47EB5' = @{ Nev = 'Pro Libertate v1.70'; Ver = 0x1E2601; FS = @(0x20E9AA, 0x285F3E); SD = @(0x20EA07, 0x285F9B) }
    'F3CB29275509BC99814985F8A2A23D14' = @{ Nev = 'Hunyadi hadai v1.00'; Ver = 0x2067E9; FS = @(0x236330, 0x2D08F8); SD = @(0x23638D, 0x2D0955) }
}
$md5 = (Get-FileHash -Algorithm MD5 $exe).Hash
$v = $verziok[$md5]
if (-not $v) {
    Say "Ez nem tamogatott verzio ($jatek). MD5: $md5" "Unsupported $jatek version. MD5: $md5"
    exit 1
}
Say "Felismert jatek: $($v.Nev)" "Detected: $($v.Nev)"
$script:bytes = [System.IO.File]::ReadAllBytes($exe)

Patch 0x116 ([byte[]](0x8E)) ([byte[]](0xAE))                                       # 4 GB cimter (LAA)
Patch $v.Ver $ascii.GetBytes('ersion') $ascii.GetBytes('1848fx')                    # version.dll -> v1848fx.dll
foreach ($o in $v.FS) { Patch $o $ascii.GetBytes('FullScreen') $ascii.GetBytes('WaitVBlank') }   # ablakos mod
foreach ($o in $v.SD) { Patch $o $ascii.GetBytes('electDriver') $ascii.GetBytes('ystemMemory') } # rendszermemoria
if ($md5 -eq 'AEE4EEDB0E08E8B31C4B34C264DECB67') {
    # Pro Libertate v1.2 csatater-urlapja: Retained Mode es meghajtovalasztas kikapcsolasa
    Patch 0x1D155C $ascii.GetBytes('RetainedMode') $ascii.GetBytes('SystemMemory')
    Patch 0x1D1576 $ascii.GetBytes('SelectDriver') $ascii.GetBytes('DirectX7Mode')
}

[System.IO.File]::WriteAllBytes($out, $script:bytes)
Say "Elkeszult: $out" "Created: $out"

# --- Pro Libertate v1.70 hivatalos kampanyszerkesztoje (ha megvan) / official campaign editor ---
$szerk = Join-Path $JatekMappa 'Libertate Editor.exe'
if ($jatek -eq 'ProLibertate' -and (Test-Path $szerk) -and (Get-FileHash -Algorithm MD5 $szerk).Hash -eq '082DC873C09DBC4DB8B8B6FA1CFB1851') {
    $script:bytes = [System.IO.File]::ReadAllBytes($szerk)
    Patch 0x116 ([byte[]](0x8E)) ([byte[]](0xAE))
    Patch 0x1CEA59 $ascii.GetBytes('ersion') $ascii.GetBytes('1848fx')
    foreach ($o in 0x1FB45E, 0x2729F2) { Patch $o $ascii.GetBytes('FullScreen') $ascii.GetBytes('WaitVBlank') }
    foreach ($o in 0x1FB4BB, 0x272A4F) { Patch $o $ascii.GetBytes('electDriver') $ascii.GetBytes('ystemMemory') }
    $szerkKi = Join-Path $JatekMappa 'Kampanyszerkeszto_ablakos.exe'
    [System.IO.File]::WriteAllBytes($szerkKi, $script:bytes)
    Say "Elkeszult a kampanyszerkeszto: $szerkKi" "Created the campaign editor: $szerkKi"
}

# --- DLL-ek es indito / DLLs and launcher ---
$fajlok = @('v1848fx.dll', 'd3drm.dll')
# az eredeti magyar kiadashoz nem kell magyaritas es nyelvvalaszto indito
$nemzetkozi = ($jatek -eq '1848') -and -not $v.Magyar
if ($nemzetkozi) { $fajlok += '1848_inditas.exe' }
foreach ($f in $fajlok) {
    Copy-Item -Force (Join-Path $here $f) (Join-Path $JatekMappa $f)
    Say "Bemasolva: $f" "Copied: $f"
}

# --- Pro Libertate: toborzas meglevo seregbe (a v1848fx.dll olvassa) / recruit into existing armies ---
if ($jatek -eq 'ProLibertate') {
    $ini = Join-Path $JatekMappa 'Horton-javitas.ini'
    if ($ToborzasSeregbe) {
        [System.IO.File]::WriteAllText($ini, "[ProLibertate]`r`nToborzasSeregbe=1`r`n", $ascii)
        Say "Bekapcsolva: toborzas meglevo seregbe" "Enabled: recruit into existing armies"
    } elseif (Test-Path $ini) { Remove-Item -Force $ini }
}

# --- magyar forditas / Hungarian translation ---
$huSrc = Join-Path $here 'nyelv\hu\Data'
if ($nemzetkozi -and (Test-Path $huSrc)) {
    $huDst = Join-Path $JatekMappa 'Nyelv\hu\Data'
    New-Item -ItemType Directory -Force $huDst | Out-Null
    Copy-Item -Force (Join-Path $huSrc '*') $huDst

    # 210.txt: a Huszar Games eredeti magyar bevezetoje (Data\220.txt), a SAJAT peldanyodbol
    # keszul, mert ezt a szoveget engedely nelkul nem tesszuk kozze.
    $src220 = Join-Path $JatekMappa 'Data\220.txt'
    if (Test-Path $src220) {
        $b = [System.Collections.Generic.List[byte]]([System.IO.File]::ReadAllBytes($src220))
        for ($i = 0; $i -lt $b.Count; $i++) {
            switch ($b[$i]) { 0xF5 { $b[$i] = 0xF6 } 0xFB { $b[$i] = 0xFC } 0xD5 { $b[$i] = 0xD6 } 0xDB { $b[$i] = 0xDC } }
        }
        while ($b.Count -gt 0 -and (0x20, 0x0D, 0x0A, 0x09) -contains $b[$b.Count - 1]) { $b.RemoveAt($b.Count - 1) }
        $enc = [System.Text.Encoding]::GetEncoding(1250)
        $b.AddRange($enc.GetBytes("`r`n1848. december - 1849. febru" + [char]0x00E1 + "r"))
        [System.IO.File]::WriteAllBytes((Join-Path $huDst '210.txt'), $b.ToArray())
    }
    Say "Magyar forditas telepitve (inditonal: Magyar)" "Hungarian translation installed (launcher: Magyar)"
}

if ($nemzetkozi) {
    Say "Kesz! Inditas: 1848_inditas.exe" "Done! Start the game with 1848_inditas.exe"
} else {
    $nev = Split-Path -Leaf $out
    Say "Kesz! Inditas: $nev" "Done! Start the game with $nev"
}
