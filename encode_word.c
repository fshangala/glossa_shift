#include "encode_word.h"
#include "shift.h"
#include "phonetic_groups.h"
#include "casing.h"
#include <stdlib.h>
#include <string.h>

char* encode_word(const char* word, int n) {
    int len = strlen(word);
    char* out = (char*)malloc(len + 1);
    if (!out) return NULL;

    int i = 0;
    int out_idx = 0;

    while (i < len) {
        // Try digraph first
        if (i < len - 1) {
            char digraph[3] = { word[i], word[i+1], '\0' };
            int g_idx, it_idx;
            // Only use as digraph if it matches vowel/consonant digraphs
            if (find_phonetic_group(digraph, 2, &g_idx, &it_idx)) {
                shift_chunk_in_group(digraph, n, out + out_idx);
                out_idx += 2;
                i += 2;
                continue;
            }
        }

        // Handle single character
        char single[2] = { word[i], '\0' };
        if (i == len - 1 && to_lower(word[i]) == 'e') {
            // Trailing 'e' protection
            out[out_idx] = word[i];
        } else {
            shift_chunk_in_group(single, n, out + out_idx);
        }
        out_idx += 1;
        i += 1;
    }
    out[len] = '\0';
    return out;
}
