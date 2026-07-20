# Repository Guidelines for Agents

Welcome! This file guides AI agents on how to maintain, debug, and expand the `glossa_shift` C codebase.

## Codebase Architecture Guidelines

1. **Strict Modularity**: 
   - Keep C logic separate. Avoid single files with large amounts of code.
   - Separate concerns: keep casing helper macros/functions in `casing.h`, phonetic configurations and search routines in `phonetic_groups.*`, shifting math in `shift.*`, word processing in `encode_word.*`, and primary API entry points in `glossa_shift.*`.

2. **FFI C Boundary Standards**:
   - Maintain the `__declspec(dllexport)` / `GLOSSA_SHIFT_API` macros in headers to support correct symbols export for Windows DLL, Linux `.so`, and macOS `.dylib` targets.
   - Any dynamic allocations within the C library returned to the FFI caller (e.g. from `glossashift` and `glossashift_decode`) **must** be released via `glossashift_free(char* ptr)` to ensure the memory is freed by the correct C runtime heap allocator.

3. **Algorithm Correctness**:
   - **Digraph Precedence**: Always search for and shift 2-character digraphs before shifting single characters.
   - **Casing Preservation**: Casing of output chunks must match casing of input chunks character-for-character.
   - **Trailing 'e' Protection**: A single `e` or `E` character at the absolute end of any word token must be protected and never shifted.

4. **Testing and Verification**:
   - Always run the validation runner (`test_glossa_shift`) after making any code changes.
   - Add new test cases to `main.c` if you introduce new rules or optimize the algorithm.
   - Build tests using CMake:
     ```bash
     cmake -B build
     cmake --build build
     # Run test executable
     ```
