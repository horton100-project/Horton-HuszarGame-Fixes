# 1848 es Pro Libertate - Windows 10/11 javitas telepito / installer
# Hasznalat / usage (PowerShell):
#   powershell -ExecutionPolicy Bypass -File .\telepites.ps1 -JatekMappa "C:\Matrix Games\1848"
#   powershell -ExecutionPolicy Bypass -File .\telepites.ps1 -JatekMappa "C:\...\Pro_Libertate"
#
# A telepito NEM tartalmaz semmit az eredeti jatekokbol. A mar telepitett, eredeti exe-bol
# (1848 v1.3 Matrix/Battlefront kiadas, vagy Pro Libertate v1.2) keszit egy javitott masolatot
# (1848_ablakos.exe / Libertate_ablakos.exe), az eredetihez nem nyul.
param(
    [string]$JatekMappa = "C:\Matrix Games\1848"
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
$exeLib  = Join-Path $JatekMappa 'Libertate.exe'
if (Test-Path $exe1848) {
    $jatek = '1848'; $exe = $exe1848; $expectedMd5 = '76D53CBD937EEB57DA6609132FE3E312'
    $out = Join-Path $JatekMappa '1848_ablakos.exe'
} elseif (Test-Path $exeLib) {
    $jatek = 'ProLibertate'; $exe = $exeLib; $expectedMd5 = 'AEE4EEDB0E08E8B31C4B34C264DECB67'
    $out = Join-Path $JatekMappa 'Libertate_ablakos.exe'
} else {
    Say "Nem talalom az 1848.exe-t vagy a Libertate.exe-t itt: $JatekMappa" "Neither 1848.exe nor Libertate.exe found in $JatekMappa"
    Say "Add meg a jatek mappajat: -JatekMappa ""C:\...""" "Pass the game folder with -JatekMappa"
    exit 1
}

$md5 = (Get-FileHash -Algorithm MD5 $exe).Hash
if ($md5 -ne $expectedMd5) {
    Say "Ez nem a vart verzio ($jatek). MD5: $md5" "Unexpected $jatek version. MD5: $md5"
    exit 1
}
$script:bytes = [System.IO.File]::ReadAllBytes($exe)

if ($jatek -eq '1848') {
    # 1848 v1.3 (Matrix Games / Battlefront ingyenes kiadas)
    Patch 0x116 ([byte[]](0x8E)) ([byte[]](0xAE))                                   # 4 GB cimter (LAA)
    Patch 0x15DD29 $ascii.GetBytes('ersion') $ascii.GetBytes('1848fx')              # version.dll -> v1848fx.dll
    Patch 0x1BD42D $ascii.GetBytes('FullScreen') $ascii.GetBytes('WaitVBlank')      # terkep: ablakos mod
    Patch 0x1BD48A $ascii.GetBytes('electDriver') $ascii.GetBytes('ystemMemory')    # terkep: rendszermemoria
} else {
    # Pro Libertate v1.2 (Huszar Games)
    Patch 0x116 ([byte[]](0x8E)) ([byte[]](0xAE))                                   # 4 GB cimter (LAA)
    Patch 0x1A9FD5 $ascii.GetBytes('ersion') $ascii.GetBytes('1848fx')              # version.dll -> v1848fx.dll
    Patch 0x249C53 $ascii.GetBytes('FullScreen') $ascii.GetBytes('WaitVBlank')      # terkep: ablakos mod
    Patch 0x249CB0 $ascii.GetBytes('electDriver') $ascii.GetBytes('ystemMemory')    # terkep: rendszermemoria
    Patch 0x1D150B $ascii.GetBytes('FullScreen') $ascii.GetBytes('WaitVBlank')      # csatater: ablakos mod
    Patch 0x1D155C $ascii.GetBytes('RetainedMode') $ascii.GetBytes('SystemMemory')  # csatater: rendszermemoria
    Patch 0x1D1576 $ascii.GetBytes('SelectDriver') $ascii.GetBytes('DirectX7Mode') # csatater: alap meghajto
}

[System.IO.File]::WriteAllBytes($out, $script:bytes)
Say "Elkeszult: $out" "Created: $out"

# --- DLL-ek es indito / DLLs and launcher ---
$fajlok = @('v1848fx.dll', 'd3drm.dll')
if ($jatek -eq '1848') { $fajlok += '1848_inditas.exe' }
foreach ($f in $fajlok) {
    Copy-Item -Force (Join-Path $here $f) (Join-Path $JatekMappa $f)
    Say "Bemasolva: $f" "Copied: $f"
}

# --- magyar forditas / Hungarian translation ---
$huSrc = Join-Path $here 'nyelv\hu\Data'
if ($jatek -eq '1848' -and (Test-Path $huSrc)) {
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

if ($jatek -eq '1848') {
    Say "Kesz! Inditas: 1848_inditas.exe" "Done! Start the game with 1848_inditas.exe"
} else {
    Say "Kesz! Inditas: Libertate_ablakos.exe" "Done! Start the game with Libertate_ablakos.exe"
}
