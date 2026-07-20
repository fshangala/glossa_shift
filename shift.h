#ifndef SHIFT_H
#define SHIFT_H

// Shifts chunk in its phonetic group and writes resulting chars to out.
// Returns 1 on success, 0 if chunk is not in any group (copies as-is).
int shift_chunk_in_group(const char* chunk, int n, char* out);

#endif // SHIFT_H
