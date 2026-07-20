#include "shift.h"
#include "phonetic_groups.h"
#include "casing.h"
#include <string.h>

int shift_chunk_in_group(const char* chunk, int n, char* out) {
    int len = strlen(chunk);
    int group_idx, item_idx;

    if (!find_phonetic_group(chunk, len, &group_idx, &item_idx)) {
        // Copy as-is if not found in any group
        strncpy(out, chunk, len);
        out[len] = '\0';
        return 0;
    }

    const PhoneticGroup* group = &PHONETIC_GROUPS[group_idx];
    int new_idx = (item_idx + n) % group->size;
    if (new_idx < 0) {
        new_idx += group->size;
    }

    const char* shifted_lower = group->items[new_idx];
    for (int i = 0; i < len; i++) {
        out[i] = is_upper(chunk[i]) ? to_upper(shifted_lower[i]) : shifted_lower[i];
    }
    out[len] = '\0';
    return 1;
}
