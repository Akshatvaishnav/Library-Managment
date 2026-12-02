@echo off
setlocal
cd /d "%~dp0"

where gcc >nul 2>nul
if errorlevel 1 (
    echo GCC was not found. Install MinGW and add its bin folder to PATH.
    exit /b 1
)

gcc -std=c99 -Wall -Wextra -o Library_Management_Built.exe Library_Management.c
if errorlevel 1 (
    echo Build failed.
    exit /b 1
)

echo Build successful: Library_Management_Built.exe
