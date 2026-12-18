# 1848 - Windows 10/11 javitas telepito / installer
# Hasznalat / usage (PowerShell):
#   powershell -ExecutionPolicy Bypass -File .\telepites.ps1 -JatekMappa "C:\Matrix Games\1848"
#
# A telepito NEM tartalmaz semmit az eredeti jatekbol. A mar telepitett, eredeti 1848.exe-bol
# (Matrix Games / Battlefront ingyenes kiadas, v1.3) keszit egy javitott masolatot
# (1848_ablakos.exe), az eredetihez nem nyul.
param(
    [string]$JatekMappa = "C:\Matrix Games\1848"
)
$ErrorActionPreference = 'Stop'
$here = Split-Path -Parent $MyInvocation.MyCommand.Path
$expectedMd5 = '76D53CBD937EEB57DA6609132FE3E312'

function Say($hu, $en) { Write-Host "$hu  /  $en" }

$exe = Join-Path $JatekMappa '1848.exe'
if (-not (Test-Path $exe)) {
    Say "Nem talalom: $exe" "Not found: $exe"
    Say "Add meg a jatek mappajat: -JatekMappa ""C:\...\1848""" "Pass the game folder with -JatekMappa"
    exit 1
}

$md5 = (Get-FileHash -Algorithm MD5 $exe).Hash
if ($md5 -ne $expectedMd5) {
    Say "Ez nem a vart 1848.exe (v1.3 Matrix/Battlefront kiadas). MD5: $md5" "Unexpected 1848.exe version. MD5: $md5"
    exit 1
}

# --- javitott exe keszitese / build the patched exe ---
$bytes = [System.IO.File]::ReadAllBytes($exe)
function Patch([int]$offset, [byte[]]$old, [byte[]]$new) {
    for ($i = 0; $i -lt $old.Length; $i++) {
        if ($bytes[$offset + $i] -ne $old[$i]) { throw ("Varatlan tartalom / unexpected bytes at 0x{0:X}" -f $offset) }
    }
    for ($i = 0; $i -lt $new.Length; $i++) { $bytes[$offset + $i] = $new[$i] }
}
$ascii = [System.Text.Encoding]::ASCII
# 1) Large Address Aware (4 GB) - nagy terkepfelulethez / for the large map surface
Patch 0x116 ([byte[]](0x8E)) ([byte[]](0xAE))
# 2) version.dll import -> v1848fx.dll (a javito DLL betoltese / load the fix DLL)
Patch 0x15DD29 $ascii.GetBytes('ersion') $ascii.GetBytes('1848fx')
# 3) DXDraw: teljes kepernyo helyett ablakos mod / windowed instead of exclusive fullscreen
Patch 0x1BD42D $ascii.GetBytes('FullScreen') $ascii.GetBytes('WaitVBlank')
# 4) DXDraw: feluletek rendszermemoriaban / surfaces in system memory
Patch 0x1BD48A $ascii.GetBytes('electDriver') $ascii.GetBytes('ystemMemory')

$out = Join-Path $JatekMappa '1848_ablakos.exe'
[System.IO.File]::WriteAllBytes($out, $bytes)
Say "Elkeszult: $out" "Created: $out"

# --- DLL-ek es indito / DLLs and launcher ---
foreach ($f in 'v1848fx.dll', 'd3drm.dll', '1848_inditas.exe') {
    Copy-Item -Force (Join-Path $here $f) (Join-Path $JatekMappa $f)
    Say "Bemasolva: $f" "Copied: $f"
}

Say "Kesz! Inditas: 1848_inditas.exe" "Done! Start the game with 1848_inditas.exe"
