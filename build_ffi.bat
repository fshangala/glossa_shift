@echo off
setlocal enabledelayedexpansion

echo ===================================================
echo glossa_shift - C Library Build Script for FFI
echo ===================================================
echo.

:: 1. Build Local Windows library (DLL)
echo [1/2] Building local Windows dynamic library...
if not exist build_win mkdir build_win
cd build_win
cmake .. -DCMAKE_BUILD_TYPE=Release
if %ERRORLEVEL% neq 0 (
    echo [ERROR] CMake configuration failed. Make sure CMake and a C compiler are installed.
    exit /b %ERRORLEVEL%
)
cmake --build . --config Release
if %ERRORLEVEL% neq 0 (
    echo [ERROR] Build failed.
    exit /b %ERRORLEVEL%
)
cd ..
echo Local library built successfully in build_win/
echo.

:: 2. Cross-compile for Android ABIs if ANDROID_NDK_HOME is set
echo [2/2] Checking for Android NDK to compile for Android (Kotlin/Flutter)...
if "%ANDROID_NDK_HOME%"=="" (
    echo [INFO] ANDROID_NDK_HOME environment variable is not set.
    echo        Skipping Android cross-compilation.
    echo        To build for Android, please set ANDROID_NDK_HOME to your NDK path, e.g.:
    echo        set ANDROID_NDK_HOME=C:\Users\Username\AppData\Local\Android\Sdk\ndk\25.1.8937393
    goto :done
)

echo Found Android NDK: %ANDROID_NDK_HOME%
set ABIS=arm64-v8a armeabi-v7a x86 x86_64

for %%A in (%ABIS%) do (
    echo.
    echo --- Building for Android ABI: %%A ---
    set BUILD_DIR=build_android_%%A
    if not exist !BUILD_DIR! mkdir !BUILD_DIR!
    
    cmake -S . -B !BUILD_DIR! ^
      -DCMAKE_TOOLCHAIN_FILE="%ANDROID_NDK_HOME%/build/cmake/android.toolchain.cmake" ^
      -DANDROID_ABI=%%A ^
      -DANDROID_PLATFORM=android-21 ^
      -DCMAKE_BUILD_TYPE=Release
      
    if !ERRORLEVEL! neq 0 (
        echo [ERROR] CMake configuration failed for %%A
    ) else (
        cmake --build !BUILD_DIR! --config Release
        if !ERRORLEVEL! neq 0 (
            echo [ERROR] Build failed for %%A
        ) else (
            echo Successful build for %%A: !BUILD_DIR!/libglossa_shift.so
        )
    )
)

:done
echo.
echo Build process complete.
echo ===================================================
