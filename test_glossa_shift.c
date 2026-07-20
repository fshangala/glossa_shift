#include "glossa_shift.h"
#include <stdio.h>
#include <string.h>
#include <assert.h>

void run_test_case(const char* name, const char* message, int shift) {
    printf("Running test: %s...\n", name);
    printf("  Original: \"%s\"\n", message);
    
    char* encoded = glossashift(message, shift);
    printf("  Encoded:  \"%s\"\n", encoded);
    
    char* decoded = glossashift_decode(encoded, shift);
    printf("  Decoded:  \"%s\"\n", decoded);
    
    int match = (strcmp(message, decoded) == 0);
    printf("  Match:    %s\n\n", match ? "PASSED" : "FAILED");
    
    assert(match);
    
    glossashift_free(encoded);
    glossashift_free(decoded);
}

int main() {
    printf("==========================================\n");
    printf("Starting glossa_shift algorithm validation\n");
    printf("==========================================\n\n");

    // 1. Blueprint example
    const char* blueprint_msg = "Thank you for choosing Ikali. You have purchased a Daily pack of 180MB of Data valid until 17-07-2026 11:31";
    run_test_case("Blueprint Example (Shift 1)", blueprint_msg, 1);

    // 2. Trailing 'e' and casing cases
    run_test_case("Trailing 'e' & Case Check", "have Choose BEE beehive THE QUICK BROWN FOX", 2);

    // 3. Negative shift
    run_test_case("Negative Shift Case", "Hello World!", -3);

    // 4. Large shift
    run_test_case("Large Shift Case", "Cross platform cryptography with FFI", 50);

    // 5. Special chars only
    run_test_case("Special characters only", "12345!@#$%^&*()_+{}[]|:;\"'<>,.?/~`", 5);

    // 6. Empty string
    run_test_case("Empty String", "", 1);

    printf("==========================================\n");
    printf("All tests PASSED successfully!\n");
    printf("==========================================\n");
    
    return 0;
}
