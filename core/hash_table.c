#include <stdlib.h>
#include <string.h>
#include "hash_table.h"


void hash_table_init(HashTable *table)
{
    memset(table, 0, sizeof(*table));
}

static int valid_fingerprint(const CrashReport *crash)
{
    if (crash == NULL ||
        crash->application[0] == '\0' ||
        crash->signal[0] == '\0' ||
        crash->frame_count <= 0 ||
        crash->frame_count > MAX_FRAMES)
    {
        return 0;
    }

    for (int i = 0; i < crash->frame_count; i++)
    {
        if (crash->frames[i].function[0] == '\0' ||
            strcmp(crash->frames[i].function, "??") == 0)
        {
            return 0;
        }
    }

    return 1;
}

static uint64_t hash_text(
    uint64_t hash,
    const char *text
)
{
    while (*text != '\0')
    {
        hash ^= (unsigned char)*text;
        hash *= UINT64_C(1099511628211);
        text++;
    }

    hash ^= 0;
    hash *= UINT64_C(1099511628211);

    return hash;
}

uint64_t crash_fingerprint(const CrashReport *crash)
{
    uint64_t hash = UINT64_C(14695981039346656037);

    if (!valid_fingerprint(crash))
        return 0;

    hash = hash_text(hash, crash->application);
    hash = hash_text(hash, crash->signal);

    for (int i = 0; i < crash->frame_count; i++)
    {
        hash = hash_text(
            hash,
            crash->frames[i].function
        );
    }

    return hash;
}

static int exact_match(
    const CrashReport *first,
    const CrashReport *second
)
{
    if (strcmp(first->application,
               second->application) != 0 ||
        strcmp(first->signal,
               second->signal) != 0 ||
        first->frame_count != second->frame_count)
    {
        return 0;
    }

    for (int i = 0; i < first->frame_count; i++)
    {
        if (strcmp(
                first->frames[i].function,
                second->frames[i].function) != 0)
        {
            return 0;
        }
    }

    return 1;
}

int hash_table_find(
    const HashTable *table,
    const CrashReport *crashes,
    const CrashReport *target
)
{
    if (!valid_fingerprint(target))
        return -1;

    uint64_t fingerprint =
        crash_fingerprint(target);

    size_t bucket = fingerprint % HASH_BUCKETS;

    const HashNode *current =
        table->buckets[bucket];

    while (current != NULL)
    {
        if (current->fingerprint == fingerprint &&
            exact_match(
                &crashes[current->crash_index],
                target))
        {
            return current->crash_index;
        }

        current = current->next;
    }

    return -1;
}

int hash_table_insert(
    HashTable *table,
    const CrashReport *crash,
    int index
)
{
    if (!valid_fingerprint(crash))
        return 0;

    uint64_t fingerprint =
        crash_fingerprint(crash);

    size_t bucket = fingerprint % HASH_BUCKETS;

    HashNode *node = malloc(sizeof(*node));

    if (node == NULL)
        return -1;

    node->fingerprint = fingerprint;
    node->crash_index = index;

    node->next = table->buckets[bucket];

    table->buckets[bucket] = node;

    return 0;
}

void hash_table_destroy(HashTable *table)
{
    for (int i = 0; i < HASH_BUCKETS; i++)
    {
        HashNode *current = table->buckets[i];

        while (current != NULL)
        {
            HashNode *next = current->next;

            free(current);

            current = next;
        }

        table->buckets[i] = NULL;
    }
}
