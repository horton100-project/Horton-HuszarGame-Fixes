# Kiadas egy lepesben / one-step release
#   Teszt (feltolt, leforditja, letolti a csomagot a .\teszt mappaba, NEM ad ki verziot):
#   .\release.ps1 -Verzio v0.1.0 -CsakTeszt
#   Kiadas:
#   .\release.ps1 -Verzio v0.1.0
# Elofeltetel: git es GitHub CLI (gh), bejelentkezve (gh auth login).
# Elso futaskor letrehozza a nyilvanos horton100-project/Horton-HuszarGame-Fixes tarolot.
# A tag feltoltese utan a GitHub Actions leforditja a csomagot es kiadja (Releases).
param(
    [Parameter(Mandatory = $true)][string]$Verzio,
    [string]$Repo = 'horton100-project/Horton-HuszarGame-Fixes',
    [switch]$CsakTeszt
)
$ErrorActionPreference = 'Stop'
Set-Location (Split-Path -Parent $MyInvocation.MyCommand.Path)

if ($Verzio -notmatch '^v\d+\.\d+\.\d+$') { throw "A verzio formatuma: v0.1.0" }
# elirt vagy regi verzioszam: a legujabb kiadasi szoveg (kiadasok\vX.Y.Z.md) mondja meg, mi kovetkezik
$legujabb = Get-ChildItem kiadasok -Filter 'v*.md' | Where-Object { $_.BaseName -match '^v\d+\.\d+\.\d+$' } |
    Sort-Object { [version]$_.BaseName.Substring(1) } | Select-Object -Last 1
if ($legujabb -and [version]$Verzio.Substring(1) -lt [version]$legujabb.BaseName.Substring(1)) {
    throw "A legujabb verzio $($legujabb.BaseName), te ezt irtad: $Verzio. Futtasd igy: -Verzio $($legujabb.BaseName)"
}
foreach ($t in 'git', 'gh') { if (-not (Get-Command $t -ErrorAction SilentlyContinue)) { throw "Hianyzik: $t" } }

if (-not (Test-Path .git)) {
    git init -b main | Out-Null
}
git add -A
if (git status --porcelain) { git commit -m "Kiadas $Verzio" | Out-Null }

# A gh hibauzenete (nincs meg a repo) nem allithatja meg a szkriptet
$ErrorActionPreference = 'Continue'
gh repo view $Repo 2>&1 | Out-Null
$repoExists = ($LASTEXITCODE -eq 0)
# Atnevezes: a regi 1848-win11-fix tarolo -> uj nev (a GitHub a regi linkeket atiranyitja)
$regiRepo = ($Repo.Split('/')[0]) + '/1848-win11-fix'
if (-not $repoExists) {
    gh repo view $regiRepo 2>&1 | Out-Null
    if ($LASTEXITCODE -eq 0) {
        gh repo rename ($Repo.Split('/')[1]) --repo $regiRepo --yes
        if ($LASTEXITCODE -ne 0) { throw "Az atnevezes nem sikerult" }
        gh repo edit $Repo --description "Windows 10/11 fixes for Hussar Games' strategy games (1848, Pro Libertate) - no game files included"
        $repoExists = $true
    }
}
if ($repoExists) { git remote set-url origin "https://github.com/$Repo.git" 2>&1 | Out-Null }
$ErrorActionPreference = 'Stop'
if (-not $repoExists) {
    gh repo create $Repo --public --description "Windows 10/11 fixes for Hussar Games' strategy games (1848, Pro Libertate) - no game files included" --source . --remote origin --push
} else {
    if (-not (git remote | Select-String -Quiet '^origin$')) { git remote add origin "https://github.com/$Repo.git" }
    git push -u origin main
}

if ($CsakTeszt) {
    Write-Host "Build folyamatban (GitHub Actions)..."
    Start-Sleep -Seconds 8
    $run = gh run list --repo $Repo --branch main --limit 1 --json databaseId -q '.[0].databaseId'
    if (-not $run) { throw "Nem sikerult lekerdezni a buildet (halozati hiba?). Futtasd ujra ugyanezt a parancsot." }
    gh run watch $run --repo $Repo --exit-status
    if ($LASTEXITCODE -ne 0) { throw "A build figyelese nem sikerult vagy a build hibas (run $run). Futtasd ujra ugyanezt a parancsot." }
    if (Test-Path teszt) { Remove-Item -Recurse -Force teszt }
    gh run download $run --repo $Repo --name Horton-HuszarGame-Fixes --dir teszt
    if ($LASTEXITCODE -ne 0) { throw "A csomag letoltese nem sikerult (halozati hiba?). Futtasd ujra ugyanezt a parancsot." }
    Expand-Archive -Force teszt\Horton-HuszarGame-Fixes.zip teszt\csomag
    Write-Host ""
    Write-Host "Kesz ($Verzio, teszt). Az ablakos telepito: .\teszt\Horton-HuszarGame-Fixes-Telepito.exe"
    Write-Host "A linuxos csomag: .\teszt\$((Get-ChildItem teszt -Filter *.deb | Select-Object -First 1).Name)"
    Write-Host "Vagy PowerShellbol, egy jatek-MASOLATON, pl.:"
    Write-Host '  powershell -ExecutionPolicy Bypass -File .\teszt\csomag\telepites.ps1 -JatekMappa "C:\Jatek-teszt\1848"'
    exit 0
}

# ne adjunk ki ketszer ugyanazt a verziot
# (ha a cimke helyben mar megvan, de a feltoltes korabban megszakadt, csak feltoltjuk)
$ErrorActionPreference = 'Continue'
$taviCimke = git ls-remote --tags origin "refs/tags/$Verzio" 2>$null
$ErrorActionPreference = 'Stop'
if ($taviCimke) { throw "A(z) $Verzio verzio mar ki van adva. Adj meg ujabb verzioszamot (pl. v0.2.1)." }
git rev-parse -q --verify "refs/tags/$Verzio" 2>&1 | Out-Null
if ($LASTEXITCODE -eq 0) {
    Write-Host "A(z) $Verzio cimke helyben mar megvan, de meg nincs feltoltve - most feltoltom."
} else {
    git tag -a $Verzio -m "Huszar Games jatekok Windows 11 javitas $Verzio"
}
git push origin $Verzio
if ($LASTEXITCODE -ne 0) { throw "A verziocimke feltoltese nem sikerult" }

Write-Host "Tag feltoltve. A build allapota:"
Start-Sleep -Seconds 5
gh run watch --repo $Repo --exit-status (gh run list --repo $Repo --limit 1 --json databaseId -q '.[0].databaseId')
gh release view $Verzio --repo $Repo --web
