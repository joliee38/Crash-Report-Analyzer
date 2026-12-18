#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <stdint.h>
#include "crash.h"


#define HASH_BUCKETS 257

typedef struct HashNode {
    uint64_t fingerprint;
    int crash_index;
    struct HashNode *next;
} HashNode;

typedef struct {
    HashNode *buckets[HASH_BUCKETS];
} HashTable;

void hash_table_init(HashTable *table);

uint64_t crash_fingerprint(const CrashReport *crash);

int hash_table_find(
    const HashTable *table,
    const CrashReport *crashes,
    const CrashReport *target
);

int hash_table_insert(
    HashTable *table,
    const CrashReport *crash,
    int index
);

void hash_table_destroy(HashTable *table);

#endif
