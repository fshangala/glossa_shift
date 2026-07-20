# GlossaShift Cipher Algorithm (C Implementation)

`glossa_shift` is a custom phonetic-aware shift cipher designed to encode and decode natural language strings. Unlike standard ciphers (e.g., Caesar cipher) that shift letters purely based on alphabetical positions, `glossa_shift` groups letters phonetically and performs shifts within those discrete phonetic groups. This results in shifted text that matches the structural and phonetic flow of readable language.

---

## 1. Algorithm Design

### Phonetic Groups
Characters and digraphs (two-letter pairs) are categorized into one of 7 phonetic groups:

1. **Vowel Digraphs (8)**: `ee`, `ea`, `oo`, `ai`, `ay`, `oa`, `ou`, `ie`
2. **Consonant Digraphs (8)**: `th`, `sh`, `ch`, `gh`, `ph`, `wh`, `ck`, `ng`
3. **Vowels (6)**: `a`, `e`, `i`, `o`, `u`, `y`
4. **Plosives (7)**: `b`, `c`, `d`, `g`, `k`, `p`, `t`
5. **Fricatives (5)**: `f`, `h`, `s`, `v`, `z`
6. **Liquids (4)**: `l`, `m`, `n`, `r`
7. **Rares (4)**: `j`, `q`, `w`, `x`

### Shifting Rules & Flow
1. **Tokenization**: The input message is tokenized into alternating blocks of alphabetic characters `[a-zA-Z]+` (words) and non-alphabetic characters `[^a-zA-Z]+` (punctuation, numbers, spacing). Non-alphabetic blocks are preserved exactly as-is.
2. **Digraph Precedence**: When scanning a word from left to right, the algorithm checks the next two characters. If they form a valid digraph (case-insensitively), they are processed together as a single 2-character chunk.
3. **Single Characters**: If no digraph matches, the current character is processed as a single-character chunk.
4. **Phonetic Shifting**:
   - The lowercase chunk is located in one of the 7 groups.
   - Its index in that group is shifted by `n` (forward for encoding, backward/negative for decoding).
   - If the shift goes out of bounds, it wraps around (modulo the group size).
5. **Casing Preservation**:
   - The casing of each letter in the output chunk matches the casing of the corresponding letter in the input chunk.
   - E.g., if shift is `1`, `Th` (Title-case consonant digraph) -> `Sh`, `TH` (UPPERCASE consonant digraph) -> `SH`, `th` (lowercase consonant digraph) -> `sh`.
6. **Trailing 'e' Protection**:
   - In English, a trailing `e` at the end of a word is often a silent modifier. To preserve spelling markers, a single character `e` or `E` at the absolute end of any word is **protected** (left unshifted).

---

## 2. Compilation and Build

This implementation is written in modular ANSI C99 for optimal portability and performance.

### Prerequisites
- [CMake](https://cmake.org/) (Version 3.10 or higher)
- A C compiler (e.g., GCC, Clang, MSVC)

### Build Dynamic Shared Library and Tests
```bash
# Configure the build directory
cmake -B build -DCMAKE_BUILD_TYPE=Release

# Compile the targets
cmake --build build --config Release
```

This will produce:
- A shared library (e.g. `glossa_shift.dll` on Windows, `libglossa_shift.so` on Linux, or `libglossa_shift.dylib` on macOS).
- A validation test runner `test_glossa_shift` (located in the build directory). Run it with:
  ```bash
  # Windows
  .\build\Release\test_glossa_shift.exe
  # macOS / Linux
  ./build/test_glossa_shift
  ```

### Cross-Compiling for Android FFI (Kotlin/Flutter)
We provide helper scripts to build for Android ABI architectures (`arm64-v8a`, `armeabi-v7a`, `x86`, `x86_64`) via the Android NDK:
- **Windows**: Run `build_ffi.bat` (Ensure `ANDROID_NDK_HOME` environment variable is set).
- **macOS/Linux**: Run `./build_ffi.sh`.

---

## 3. How to Consume in Other Languages

### A. Flutter / Dart (FFI)
In Dart, use `dart:ffi` to load the compiled shared library:

```dart
import 'dart:ffi' as ffi;
import 'package:ffi/ffi.dart';

// Declare bindings matching the C headers
typedef glossashift_c = ffi.Pointer<Utf8> Function(ffi.Pointer<Utf8> message, ffi.Int32 n);
typedef glossashift_dart = ffi.Pointer<Utf8> Function(ffi.Pointer<Utf8> message, int n);

typedef glossashift_free_c = ffi.Void Function(ffi.Pointer<Utf8> ptr);
typedef glossashift_free_dart = void Function(ffi.Pointer<Utf8> ptr);

void main() {
  // Load the dynamic library (.dll, .so, or .dylib depending on OS)
  final dylib = ffi.DynamicLibrary.open('glossa_shift.dll');

  final glossashift = dylib
      .lookupFunction<glossashift_c, glossashift_dart>('glossashift');
      
  final glossashiftFree = dylib
      .lookupFunction<glossashift_free_c, glossashift_free_dart>('glossashift_free');

  // Convert Dart String to C Pointer
  final messagePtr = 'Thank you!'.toNativeUtf8();
  
  // Call C library
  final resultPtr = glossashift(messagePtr, 1);
  final encodedStr = resultPtr.toDartString();
  print('Encoded: $encodedStr');

  // Clean up dynamic memory allocated in C heap
  malloc.free(messagePtr);
  glossashiftFree(resultPtr);
}
```

### B. Kotlin (JNA)
Using Java Native Access (JNA) in Kotlin is extremely clean:

```kotlin
import com.sun.jna.Library
import com.sun.jna.Native
import com.sun.jna.Pointer

interface GlossaShiftLibrary : Library {
    fun glossashift(message: String, n: Int): String?
    fun glossashift_decode(message: String, n: Int): String?
    fun glossashift_free(ptr: Pointer)
    
    companion object {
        val INSTANCE: GlossaShiftLibrary = Native.load(
            "glossa_shift", 
            GlossaShiftLibrary::class.java
        ) as GlossaShiftLibrary
    }
}

fun main() {
    val original = "Thank you!"
    // Call C libraries directly (JNA automatically handles type marshaling for simple strings)
    val encoded = GlossaShiftLibrary.INSTANCE.glossashift(original, 1)
    println("Encoded: $encoded")
    
    val decoded = GlossaShiftLibrary.INSTANCE.glossashift_decode(encoded ?: "", 1)
    println("Decoded: $decoded")
}
```
*Note: For performance-critical loops on Android, Kotlin JNI with native method stubs is recommended over JNA.*
