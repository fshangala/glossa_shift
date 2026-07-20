#include "phonetic_groups.h"
#include "casing.h"
#include <string.h>

static const char* VOWEL_DIGRAPHS[] = {"ee", "ea", "oo", "ai", "ay", "oa", "ou", "ie"};
static const char* CONSONANT_DIGRAPHS[] = {"th", "sh", "ch", "gh", "ph", "wh", "ck", "ng"};
static const char* VOWELS[] = {"a", "e", "i", "o", "u", "y"};
static const char* PLOSIVES[] = {"b", "c", "d", "g", "k", "p", "t"};
static const char* FRICATIVES[] = {"f", "h", "s", "v", "z"};
static const char* LIQUIDS[] = {"l", "m", "n", "r"};
static const char* RARES[] = {"j", "q", "w", "x"};

const PhoneticGroup PHONETIC_GROUPS[] = {
    { VOWEL_DIGRAPHS, 8, 2 },
    { CONSONANT_DIGRAPHS, 8, 2 },
    { VOWELS, 6, 1 },
    { PLOSIVES, 7, 1 },
    { FRICATIVES, 5, 1 },
    { LIQUIDS, 4, 1 },
    { RARES, 4, 1 }
};

const int NUM_PHONETIC_GROUPS = 7;

int find_phonetic_group(const char* chunk, int len, int* out_group_idx, int* out_item_idx) {
    char lower_chunk[3] = {0};
    for (int i = 0; i < len && i < 2; i++) {
        lower_chunk[i] = to_lower(chunk[i]);
    }

    for (int g = 0; g < NUM_PHONETIC_GROUPS; g++) {
        if (PHONETIC_GROUPS[g].item_len == len) {
            for (int item = 0; item < PHONETIC_GROUPS[g].size; item++) {
                if (strcmp(PHONETIC_GROUPS[g].items[item], lower_chunk) == 0) {
                    *out_group_idx = g;
                    *out_item_idx = item;
                    return 1;
                }
            }
        }
    }
    return 0;
}
