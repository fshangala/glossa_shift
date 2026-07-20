cmake_minimum_required(VERSION 3.10)
project(glossa_shift C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Source files
set(SOURCES
    phonetic_groups.c
    shift.c
    encode_word.c
    glossa_shift.c
)

# Header files
set(HEADERS
    casing.h
    phonetic_groups.h
    shift.h
    encode_word.h
    glossa_shift.h
)

# Build a dynamic shared library (DLL / .so / .dylib)
add_library(glossa_shift SHARED ${SOURCES} ${HEADERS})
target_compile_definitions(glossa_shift PRIVATE GLOSSA_SHIFT_EXPORTS)

# Build the test executable
add_executable(test_glossa_shift test_glossa_shift.c)
target_link_libraries(test_glossa_shift PRIVATE glossa_shift)

# Build the interactive CLI executable
add_executable(glossa_shift_cli main.c)
target_link_libraries(glossa_shift_cli PRIVATE glossa_shift)
