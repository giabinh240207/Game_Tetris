$ErrorActionPreference = 'Stop'

$projectRoot = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
& (Join-Path $PSScriptRoot 'build-windows.ps1')
if ($LASTEXITCODE -ne 0) { throw 'Build failed' }

$buildDir = Join-Path $projectRoot 'build'
$packageName = 'Tetris-Windows-Portable'
$stage = Join-Path $buildDir ($packageName + '-' + (Get-Date -Format 'yyyyMMdd-HHmmss'))
$gameDir = Join-Path $stage $packageName
New-Item -ItemType Directory -Path $gameDir -Force | Out-Null
Copy-Item -LiteralPath (Join-Path $buildDir 'tetris.exe') -Destination $gameDir
Get-ChildItem -LiteralPath $buildDir -Filter '*.dll' -File |
    ForEach-Object { Copy-Item -LiteralPath $_.FullName -Destination $gameDir }
foreach ($assetDir in @('Assets', 'Sounds', 'Font', 'Effects')) {
    Copy-Item -LiteralPath (Join-Path $projectRoot $assetDir) -Destination $gameDir -Recurse
}

@'
TETRIS FOR WINDOWS

1. Extract the whole ZIP file.
2. Open the Tetris-Windows-Portable folder.
3. Double-click Start-Game.bat or tetris.exe.
4. Keep the Assets, Sounds, Font, Effects and DLL files beside tetris.exe.

The game saves names, settings and high scores locally in a data folder.
No installation is required on 64-bit Windows with a working graphics driver.
'@ | Set-Content -LiteralPath (Join-Path $gameDir 'README-PLAY.txt') -Encoding utf8

@'
@echo off
cd /d "%~dp0"
start "" "tetris.exe"
'@ | Set-Content -LiteralPath (Join-Path $gameDir 'Start-Game.bat') -Encoding ascii

$zipPath = Join-Path $buildDir ($packageName + '.zip')
Compress-Archive -LiteralPath $gameDir -DestinationPath $zipPath -CompressionLevel Optimal -Force
Write-Output $zipPath
