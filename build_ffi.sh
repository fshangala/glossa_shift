#!/bin/bash
set -e

echo "==================================================="
echo "glossa_shift - C Library Build Script for FFI"
echo "==================================================="
echo

# 1. Build Local library
echo "[1/2] Building local desktop dynamic library..."
mkdir -p build_local
cd build_local
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
cd ..
echo "Local library built successfully in build_local/"
echo

# 2. Build for Android if NDK is available
echo "[2/2] Checking for Android NDK..."
if [ -z "$ANDROID_NDK_HOME" ] && [ -n "$ANDROID_SDK_ROOT" ]; then
    # Attempt to locate NDK in SDK root
    NDK_DIR="$ANDROID_SDK_ROOT/ndk"
    if [ -d "$NDK_DIR" ]; then
        LATEST_NDK=$(ls -1 "$NDK_DIR" | sort -V | tail -n 1)
        if [ -n "$LATEST_NDK" ]; then
            export ANDROID_NDK_HOME="$NDK_DIR/$LATEST_NDK"
        fi
    fi
fi

if [ -z "$ANDROID_NDK_HOME" ]; then
    echo "[INFO] ANDROID_NDK_HOME is not set. Skipping Android cross-compilation."
    echo "       To build for Android (Kotlin/Flutter), set ANDROID_NDK_HOME to your NDK path, e.g.:"
    echo "       export ANDROID_NDK_HOME=/path/to/android-sdk/ndk/25.1.8937393"
    exit 0
fi

echo "Found Android NDK: $ANDROID_NDK_HOME"
ABIS=("arm64-v8a" "armeabi-v7a" "x86" "x86_64")

for abi in "${ABIS[@]}"; do
    echo
    echo "--- Building for Android ABI: $abi ---"
    BUILD_DIR="build_android_$abi"
    mkdir -p "$BUILD_DIR"
    
    cmake -S . -B "$BUILD_DIR" \
      -DCMAKE_TOOLCHAIN_FILE="$ANDROID_NDK_HOME/build/cmake/android.toolchain.cmake" \
      -DANDROID_ABI="$abi" \
      -DANDROID_PLATFORM=android-21 \
      -DCMAKE_BUILD_TYPE=Release
      
    cmake --build "$BUILD_DIR" --config Release
    echo "Successful build for $abi: $BUILD_DIR/libglossa_shift.so"
done

echo
echo "Build process complete."
echo "==================================================="
