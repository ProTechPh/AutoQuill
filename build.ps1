# AutoQuill Build Script
Write-Host "Building AutoQuill..." -ForegroundColor Green

# Create build directory
if (-not (Test-Path "build")) {
    New-Item -ItemType Directory -Path "build" | Out-Null
}

# Configure with CMake
Write-Host "Configuring with CMake..." -ForegroundColor Yellow
cmake -S . -B build -A x64
if ($LASTEXITCODE -ne 0) {
    Write-Host "CMake configuration failed!" -ForegroundColor Red
    Read-Host "Press Enter to exit"
    exit 1
}

# Build the project
Write-Host "Building project..." -ForegroundColor Yellow
cmake --build build --config Release
if ($LASTEXITCODE -ne 0) {
    Write-Host "Build failed!" -ForegroundColor Red
    Read-Host "Press Enter to exit"
    exit 1
}

Write-Host "Build successful!" -ForegroundColor Green
Write-Host "Executable: build\Release\AutoQuill.exe" -ForegroundColor Cyan
Write-Host ""
Write-Host "To run:" -ForegroundColor Yellow
Write-Host "1. Set your API key: `$env:OPENROUTER_API_KEY = 'your_key_here'" -ForegroundColor White
Write-Host "2. Run: .\build\Release\AutoQuill.exe" -ForegroundColor White
Write-Host ""
Read-Host "Press Enter to exit"
