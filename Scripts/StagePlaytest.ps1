[CmdletBinding()]
param(
    [ValidateSet('AO', 'AE')]
    [string]$Game = 'AO',

    [string]$GameDataDirectory,

    [string]$StageRoot
)

$ErrorActionPreference = 'Stop'
if (-not $GameDataDirectory) {
    $steamCommon = 'C:\Program Files (x86)\Steam\steamapps\common'
    $gameFolder = if ($Game -eq 'AO') { 'Oddworld Abes Oddysee' } else { 'Oddworld Abes Exoddus' }
    $GameDataDirectory = Join-Path $steamCommon $gameFolder
}

$assets = @(Get-ChildItem -LiteralPath $GameDataDirectory -File |
    Where-Object { $_.Extension -in '.lvl', '.ddv' })
if (-not ($assets | Where-Object Extension -EQ '.lvl')) {
    throw "No level files found in $GameDataDirectory"
}

$repoRoot = Split-Path -Parent $PSScriptRoot
if (-not $StageRoot) {
    $StageRoot = Join-Path $repoRoot 'build\playtests'
}
$stage = Join-Path $StageRoot "$($Game.ToLowerInvariant())-$([guid]::NewGuid())"
New-Item -Path $stage -ItemType Directory | Out-Null
foreach ($asset in $assets) {
    Copy-Item -LiteralPath $asset.FullName -Destination $stage
}
$stage
