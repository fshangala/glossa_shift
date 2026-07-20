#include "glossa_shift.h"
#include "encode_word.h"
#include "casing.h"
#include <stdlib.h>
#include <string.h>

char* glossashift(const char* message, int n) {
    if (!message) return NULL;
    int len = strlen(message);
    char* out_message = (char*)malloc(len + 1);
    if (!out_message) return NULL;

    int i = 0;
    while (i < len) {
        if (is_alpha(message[i])) {
            int start = i;
            while (i < len && is_alpha(message[i])) {
                i++;
            }
            int word_len = i - start;
            char* word = (char*)malloc(word_len + 1);
            if (word) {
                memcpy(word, message + start, word_len);
                word[word_len] = '\0';
                
                char* encoded = encode_word(word, n);
                if (encoded) {
                    memcpy(out_message + start, encoded, word_len);
                    free(encoded);
                } else {
                    // Fallback to as-is if malloc fails in encode_word
                    memcpy(out_message + start, word, word_len);
                }
                free(word);
            }
        } else {
            int start = i;
            while (i < len && !is_alpha(message[i])) {
                i++;
            }
            int non_alpha_len = i - start;
            memcpy(out_message + start, message + start, non_alpha_len);
        }
    }
    out_message[len] = '\0';
    return out_message;
}

char* glossashift_decode(const char* message, int n) {
    return glossashift(message, -n);
}

void glossashift_free(char* ptr) {
    free(ptr);
}
