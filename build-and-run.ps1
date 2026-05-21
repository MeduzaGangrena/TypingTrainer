# Typing Trainer - Build and Run Script
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  Typing Trainer - Сборка и запуск" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

$projectDir = "$PSScriptRoot\typing_trainer_normal"
$buildDir = "$projectDir\build"
$exePath = "$buildDir\Release\TypingTrainerNormal.exe"
$mainCppPath = "$projectDir\main.cpp"

# Исправляем кодировку main.cpp на UTF-8 BOM
Write-Host "Проверка кодировки main.cpp..." -ForegroundColor Yellow
try {
    $content = Get-Content $mainCppPath -Raw -Encoding UTF8
    $utf8BOM = New-Object System.Text.UTF8Encoding $true
    [System.IO.File]::WriteAllText($mainCppPath, $content, $utf8BOM)
    Write-Host "Кодировка установлена: UTF-8 BOM" -ForegroundColor Green
} catch {
    Write-Host "Предупреждение: не удалось установить кодировку" -ForegroundColor Yellow
}
Write-Host ""

# Создаем папку build если её нет
if (-not (Test-Path $buildDir)) {
    New-Item -ItemType Directory -Path $buildDir | Out-Null
}

# Переходим в папку build
Set-Location $buildDir

# Генерация файлов сборки
Write-Host "Генерация файлов сборки..." -ForegroundColor Yellow
cmake .. -G "Visual Studio 17 2022" -A x64

if ($LASTEXITCODE -ne 0) {
    Write-Host ""
    Write-Host "Ошибка при генерации! Пробуем MinGW..." -ForegroundColor Red
    cmake .. -G "MinGW Makefiles"
    
    if ($LASTEXITCODE -ne 0) {
        Write-Host ""
        Write-Host "Ошибка! Установите Visual Studio или MinGW" -ForegroundColor Red
        Set-Location $PSScriptRoot
        Read-Host "Нажмите Enter для выхода"
        exit 1
    }
}

# Компиляция
Write-Host ""
Write-Host "Компиляция проекта..." -ForegroundColor Yellow
cmake --build . --config Release

if ($LASTEXITCODE -ne 0) {
    Write-Host ""
    Write-Host "Ошибка компиляции!" -ForegroundColor Red
    Set-Location $PSScriptRoot
    Read-Host "Нажмите Enter для выхода"
    exit 1
}

Write-Host ""
Write-Host "========================================" -ForegroundColor Green
Write-Host "  Сборка завершена успешно!" -ForegroundColor Green
Write-Host "========================================" -ForegroundColor Green
Write-Host ""

# Запуск приложения
if (Test-Path $exePath) {
    Write-Host "Запуск приложения..." -ForegroundColor Cyan
    Write-Host ""
    Start-Process $exePath
} else {
    Write-Host "Исполняемый файл не найден: $exePath" -ForegroundColor Red
}

Set-Location $PSScriptRoot
