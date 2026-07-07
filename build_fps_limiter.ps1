$ErrorActionPreference = "Stop"

Push-Location $PSScriptRoot
try {
if ($env:Path -notlike "*C:\msys64\mingw32\bin*") {
    $env:Path = "C:\msys64\mingw32\bin;$env:Path"
}

$compiler = Get-Command i686-w64-mingw32-g++ -ErrorAction SilentlyContinue
if (-not $compiler) {
    $compiler = Get-Command C:\msys64\mingw32\bin\g++.exe -ErrorAction SilentlyContinue
}

if (-not $compiler) {
    throw "32-bit MinGW g++ was not found. Install the MSYS2 mingw-w64-i686-gcc package, then run this script again."
}

& $compiler.Source `
    -std=c++11 `
    -O2 `
    -s `
    -shared `
    -static-libgcc `
    -static-libstdc++ `
    -o VCFPSLimit60.asi `
    src\VCFPSLimit60.cpp `
    -lwinmm `
    "-Wl,--kill-at"

if ($LASTEXITCODE -ne 0) {
    throw "Compiler failed with exit code $LASTEXITCODE."
}

if (-not (Test-Path .\VCFPSLimit60.asi)) {
    throw "Build finished but VCFPSLimit60.asi was not created."
}

Write-Host "Built VCFPSLimit60.asi"
} finally {
    Pop-Location
}
