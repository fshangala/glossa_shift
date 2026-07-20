#ifndef ENCODE_WORD_H
#define ENCODE_WORD_H

// Returns a new dynamically allocated encoded word string.
// Caller is responsible for freeing this memory.
char* encode_word(const char* word, int n);

#endif // ENCODE_WORD_H
