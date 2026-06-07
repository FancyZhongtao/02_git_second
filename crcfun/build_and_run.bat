@echo off
setlocal enabledelayedexpansion

set "GCC_BIN=C:\Program Files (x86)\Dev-Cpp\MinGW64\bin"
set "GCC=%GCC_BIN%\gcc.exe"
set "PROJ=D:\0000_AI_WS\05_VSCODE_WS\00_TESTPRJ\crcfun"

set "PATH=%GCC_BIN%;%PATH%"

echo ==========================================
echo   CRC Test Build & Run
echo ==========================================
echo.

:: Check gcc
if not exist "%GCC%" (
    echo [FAIL] gcc.exe not found: "%GCC%"
    pause & exit /b 1
)

cd /d "%PROJ%"

:: --- Build standalone version (simplest, no -I needed) ---
echo [1] Compiling standalone test...
"%GCC%" -std=c99 -Wall -Wextra -pedantic -O2 -o crc_standalone.exe crc_test_standalone.c 2>&1
if !errorlevel! neq 0 (
    echo [INFO] Standalone compile failed, trying 2-file version...

    :: --- Build the 2-file library project ---
    echo [2] Compiling library test...
    "%GCC%" -std=c99 -Wall -Wextra -pedantic -O2 -o test_crc.exe test\main.c src\crc_fun.c -I. 2>&1
    if !errorlevel! neq 0 (
        echo.
        echo [FAIL] Both builds failed. Check the gcc output above.
        pause & exit /b 1
    )
    echo [OK]  test_crc.exe built.
    echo.
    test_crc.exe
) else (
    echo [OK]  crc_standalone.exe built.
    echo.
    crc_standalone.exe
)

echo.
echo ==========================================
pause
