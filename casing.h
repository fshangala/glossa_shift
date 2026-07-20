#ifndef CASING_H
#define CASING_H

static inline int is_alpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

static inline int is_upper(char c) {
    return c >= 'A' && c <= 'Z';
}

static inline int is_lower(char c) {
    return c >= 'a' && c <= 'z';
}

static inline char to_lower(char c) {
    return is_upper(c) ? (c + 32) : c;
}

static inline char to_upper(char c) {
    return is_lower(c) ? (c - 32) : c;
}

#endif // CASING_H
