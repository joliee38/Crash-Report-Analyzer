#ifndef AHO_CORASICK_H
#define AHO_CORASICK_H

#include <stddef.h>
#include <stdint.h>

#define AHO_MAX_STATES 256
#define AHO_ALPHABET_SIZE 256
#define AHO_MAX_PATTERNS 64

typedef struct {
    int next[AHO_ALPHABET_SIZE];
    int failure;
    uint64_t output;
} AhoNode;

typedef struct {
    AhoNode nodes[AHO_MAX_STATES];
    int state_count;
} AhoCorasick;

int aho_build(
    AhoCorasick *ac,
    const char *const patterns[],
    size_t count
);

uint64_t aho_search(
    const AhoCorasick *ac,
    const char *text
);

#endif