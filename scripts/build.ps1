# Build helper script for TSP Metaheuristics
param(
    [string]$Target = "all",
    [switch]$Release = $true
)

$ErrorActionPreference = "Stop"

if (Get-Command cmake -ErrorAction SilentlyContinue) {
    Write-Host "Building with CMake..." -ForegroundColor Cyan
    $buildDir = if ($Release) { "build/Release" } else { "build/Debug" }
    $buildType = if ($Release) { "Release" } else { "Debug" }
    cmake -B $buildDir -DCMAKE_BUILD_TYPE=$buildType
    cmake --build $buildDir
} else {
    Write-Host "CMake not found in PATH. Building directly with g++ (C++20)..." -ForegroundColor Yellow
    $srcFiles = Get-ChildItem -Path src -Filter *.cpp -Recurse | Select-Object -ExpandProperty FullName
    $includeDir = Resolve-Path "include"
    $binDir = "bin"
    if (-not (Test-Path $binDir)) { New-Item -ItemType Directory -Path $binDir | Out-Null }
    
    $optFlags = if ($Release) { "-O3" } else { "-g" }
    
    if (Test-Path "apps/tsp_cli.cpp") {
        Write-Host "Compiling tsp_cli..." -ForegroundColor Green
        g++ -std=c++20 $optFlags -Wall -Wextra -I "$includeDir" $srcFiles apps/tsp_cli.cpp -o "$binDir/tsp_cli.exe"
        Write-Host "Built: $binDir/tsp_cli.exe" -ForegroundColor Green
    }
    
    if (Test-Path "tests/test_main.cpp") {
        Write-Host "Compiling tsp_tests..." -ForegroundColor Green
        g++ -std=c++20 $optFlags -Wall -Wextra -I "$includeDir" $srcFiles tests/test_main.cpp -o "$binDir/tsp_tests.exe"
        Write-Host "Built: $binDir/tsp_tests.exe" -ForegroundColor Green
    }
}
