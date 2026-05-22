# Typing Trainer - Build and Run Script
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  Typing Trainer - Build and Run" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

$projectDir = "$PSScriptRoot\typing_trainer_normal"
$buildDir = "$projectDir\build"
$exePath = "$buildDir\Release\TypingTrainerNormal.exe"
$mainCppPath = "$projectDir\main.cpp"

# Fix main.cpp encoding to UTF-8 BOM
Write-Host "Checking main.cpp encoding..." -ForegroundColor Yellow
try {
    $content = Get-Content $mainCppPath -Raw -Encoding UTF8
    $utf8BOM = New-Object System.Text.UTF8Encoding $true
    [System.IO.File]::WriteAllText($mainCppPath, $content, $utf8BOM)
    Write-Host "Encoding set: UTF-8 BOM" -ForegroundColor Green
} catch {
    Write-Host "Warning: could not set encoding" -ForegroundColor Yellow
}
Write-Host ""

# Create build folder if missing
if (-not (Test-Path $buildDir)) {
    New-Item -ItemType Directory -Path $buildDir | Out-Null
}

# Go to build folder
Set-Location $buildDir

# Generate build files
Write-Host "Generating build files..." -ForegroundColor Yellow
cmake .. -G "Visual Studio 17 2022" -A x64

if ($LASTEXITCODE -ne 0) {
    Write-Host ""
    Write-Host "Error! Trying MinGW..." -ForegroundColor Red
    cmake .. -G "MinGW Makefiles"
    
    if ($LASTEXITCODE -ne 0) {
        Write-Host ""
        Write-Host "Error! Install Visual Studio or MinGW" -ForegroundColor Red
        Set-Location $PSScriptRoot
        Read-Host "Press Enter to exit"
        exit 1
    }
}

# Build
Write-Host ""
Write-Host "Building project..." -ForegroundColor Yellow
cmake --build . --config Release

if ($LASTEXITCODE -ne 0) {
    Write-Host ""
    Write-Host "Build error!" -ForegroundColor Red
    Set-Location $PSScriptRoot
    Read-Host "Press Enter to exit"
    exit 1
}

Write-Host ""
Write-Host "========================================" -ForegroundColor Green
Write-Host "  Build completed successfully!" -ForegroundColor Green
Write-Host "========================================" -ForegroundColor Green
Write-Host ""

# Run application
if (Test-Path $exePath) {
    Write-Host "Starting application..." -ForegroundColor Cyan
    Write-Host ""
    Start-Process $exePath
} else {
    Write-Host "Executable not found: $exePath" -ForegroundColor Red
}

Set-Location $PSScriptRoot
