@echo off
REM ── Set MSVC environment ──────────────────────────────────────────
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1

REM ── Force system CMake and Git paths first ────────────────────────
set "PATH=C:\Program Files\CMake\bin;C:\Program Files\Git\cmd;%PATH%"

REM ── Set PKG_CONFIG so vcpkg's OpenCV build can find it ────────────
set "PKG_CONFIG=c:\Users\yaaas\Desktop\Image Classification Project\vcpkg\downloads\tools\msys2\3e71d1f8e22ab23f\mingw64\bin\pkg-config.exe"
set "PKG_CONFIG_EXECUTABLE=%PKG_CONFIG%"

cd /d "c:\Users\yaaas\Desktop\Image Classification Project"

REM ── Clean only CMake-generated files, preserve vcpkg_installed ─────
if exist build\CMakeCache.txt del /f build\CMakeCache.txt
if exist build\CMakeFiles rmdir /s /q build\CMakeFiles 2>nul

echo ============================================
echo   STEP 1: CMake Configure (MSVC + vcpkg)
echo ============================================
cmake -B build -S . -G Ninja -DCMAKE_EXPORT_COMPILE_COMMANDS=ON -DCMAKE_TOOLCHAIN_FILE="c:/Users/yaaas/Desktop/Image Classification Project/vcpkg/scripts/buildsystems/vcpkg.cmake" 2>&1
if errorlevel 1 (
    echo CMake configure FAILED
    exit /b 1
)

echo.
echo ============================================
echo   STEP 2: CMake Build
echo ============================================
cmake --build build --config Release 2>&1
if errorlevel 1 (
    echo Build FAILED
    exit /b 1
)

echo.
echo ============================================
echo   STEP 3: Run executable
echo ============================================
build\Release\main.exe 2>&1
if not exist build\Release\main.exe (
    build\main.exe 2>&1
)

echo.
echo ============================================
echo   ALL STEPS COMPLETED
echo ============================================
