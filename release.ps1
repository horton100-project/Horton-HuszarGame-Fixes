# Kiadas egy lepesben / one-step release
#   Teszt (feltolt, leforditja, letolti a csomagot a .\teszt mappaba, NEM ad ki verziot):
#   .\release.ps1 -Verzio v0.1.0 -CsakTeszt
#   Kiadas:
#   .\release.ps1 -Verzio v0.1.0
# Elofeltetel: git es GitHub CLI (gh), bejelentkezve (gh auth login).
# Elso futaskor letrehozza a nyilvanos horton100-project/1848-win11-fix tarolot.
# A tag feltoltese utan a GitHub Actions leforditja a csomagot es kiadja (Releases).
param(
    [Parameter(Mandatory = $true)][string]$Verzio,
    [string]$Repo = 'horton100-project/1848-win11-fix',
    [switch]$CsakTeszt
)
$ErrorActionPreference = 'Stop'
Set-Location (Split-Path -Parent $MyInvocation.MyCommand.Path)

if ($Verzio -notmatch '^v\d+\.\d+\.\d+$') { throw "A verzio formatuma: v0.1.0" }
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
$ErrorActionPreference = 'Stop'
if (-not $repoExists) {
    gh repo create $Repo --public --description "Windows 10/11 fix for the 1848 strategy game (Hussar Games, 2006) - no game files included" --source . --remote origin --push
} else {
    if (-not (git remote | Select-String -Quiet '^origin$')) { git remote add origin "https://github.com/$Repo.git" }
    git push -u origin main
}

if ($CsakTeszt) {
    Write-Host "Build folyamatban (GitHub Actions)..."
    Start-Sleep -Seconds 8
    $run = gh run list --repo $Repo --branch main --limit 1 --json databaseId -q '.[0].databaseId'
    gh run watch $run --repo $Repo --exit-status
    if (Test-Path teszt) { Remove-Item -Recurse -Force teszt }
    gh run download $run --repo $Repo --name 1848-win11-fix --dir teszt
    Expand-Archive -Force teszt\1848-win11-fix.zip teszt\csomag
    Write-Host ""
    Write-Host "Kesz. Probald ki egy jatek-MASOLATON, pl.:"
    Write-Host '  powershell -ExecutionPolicy Bypass -File .\teszt\csomag\telepites.ps1 -JatekMappa "C:\Jatek-teszt\1848"'
    exit 0
}

git tag -a $Verzio -m "1848 Windows 11 javitas $Verzio"
git push origin $Verzio

Write-Host "Tag feltoltve. A build allapota:"
Start-Sleep -Seconds 5
gh run watch --repo $Repo --exit-status (gh run list --repo $Repo --limit 1 --json databaseId -q '.[0].databaseId')
gh release view $Verzio --repo $Repo --web
