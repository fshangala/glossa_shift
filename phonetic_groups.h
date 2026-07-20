#ifndef PHONETIC_GROUPS_H
#define PHONETIC_GROUPS_H

typedef struct {
    const char** items;
    int size;
    int item_len; // 1 or 2
} PhoneticGroup;

extern const PhoneticGroup PHONETIC_GROUPS[];
extern const int NUM_PHONETIC_GROUPS;

// Returns 1 if found (writing indices to out_group_idx and out_item_idx), 0 otherwise.
int find_phonetic_group(const char* chunk, int len, int* out_group_idx, int* out_item_idx);

#endif // PHONETIC_GROUPS_H
