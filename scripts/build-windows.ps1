$ErrorActionPreference = 'Stop'

$projectRoot = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$buildDir = Join-Path $projectRoot 'build'
$toolchainDir = 'C:\msys64\ucrt64\bin'
$compiler = Join-Path $toolchainDir 'g++.exe'

if (-not (Test-Path -LiteralPath $compiler)) {
    throw "MSYS2 UCRT64 compiler not found: $compiler"
}

New-Item -ItemType Directory -Path $buildDir -Force | Out-Null
$resolvedBuildDir = [IO.Path]::GetFullPath($buildDir).TrimEnd([IO.Path]::DirectorySeparatorChar) + [IO.Path]::DirectorySeparatorChar
Get-Process -Name 'tetris*' -ErrorAction SilentlyContinue |
    Where-Object {
        try {
            $_.Path -and [IO.Path]::GetFullPath($_.Path).StartsWith(
                $resolvedBuildDir, [StringComparison]::OrdinalIgnoreCase)
        } catch { $false }
    } |
    Stop-Process -Force

$sourceFiles = @(
    'src/main.cpp', 'src/Game.cpp', 'src/Grid.cpp', 'src/Block.cpp', 'src/Blocks.cpp',
    'src/AssetManager.cpp', 'src/UIManager.cpp',
    'src/ScoreStore.cpp', 'src/Settings.cpp', 'src/PlayerProfile.cpp',
    'src/colors.cpp', 'src/position.cpp',
    'src/RotationSystem.cpp', 'src/TetrisAI.cpp', 'src/AIPlayer.cpp', 'src/VersusMatch.cpp',
    'src/AIMatch.cpp', 'src/TwoPlayerMatch.cpp', 'src/ControlScheme.cpp'
)
$arguments = @('-std=c++17', '-Wall', '-Wextra') + $sourceFiles +
    @('-Isrc', '-o', 'build/tetris.exe', '-lraylib', '-lopengl32', '-lgdi32', '-lwinmm')

Push-Location $projectRoot
try {
    $env:PATH = "$toolchainDir;$env:PATH"
    & $compiler @arguments
    if ($LASTEXITCODE -ne 0) { throw "Compilation failed with exit code $LASTEXITCODE" }

    foreach ($dllName in @('libraylib.dll', 'glfw3.dll', 'libgcc_s_seh-1.dll',
                            'libstdc++-6.dll', 'libwinpthread-1.dll')) {
        $dllPath = Join-Path $toolchainDir $dllName
        if (Test-Path -LiteralPath $dllPath) {
            Copy-Item -LiteralPath $dllPath -Destination $buildDir -Force
        }
    }
    Write-Output (Join-Path $buildDir 'tetris.exe')
} finally {
    Pop-Location
}
