#include <stdio.h>

#include "grouping.h"
#include "hash_table.h"
#include "similarity.h"


int group_crashes(
    CrashReport *crashes,
    int count,
    int *duplicate_of
)
{
    if (crashes == NULL ||
        duplicate_of == NULL ||
        count <= 0 ||
        count > MAX_REPORTS)
    {
        return -1;
    }

    HashTable table;
    hash_table_init(&table);

    int representatives[MAX_REPORTS];
    int group_count = 0;

    for (int i = 0; i < count; i++)
    {
        crashes[i].id = i + 1;
        crashes[i].group_id = 0;
        crashes[i].similarity = -1.0;

        duplicate_of[i] = 0;

        int duplicate = hash_table_find(
            &table,
            crashes,
            &crashes[i]
        );

        if (duplicate >= 0 &&
            are_similar(&crashes[i],
                        &crashes[duplicate]))
        {
            crashes[i].group_id =
                crashes[duplicate].group_id;

            crashes[i].similarity = 100.0;

            duplicate_of[i] =
                crashes[duplicate].id;

            continue;
        }

        int best_group = 0;
        double best_similarity = -1.0;

        for (int j = 0; j < group_count; j++)
        {
            int representative = representatives[j];

            if (are_similar(
                    &crashes[i],
                    &crashes[representative]))
            {
                double similarity =
                    calculate_similarity(
                        &crashes[i],
                        &crashes[representative]
                    );

                if (similarity > best_similarity)
                {
                    best_similarity = similarity;

                    best_group =
                        crashes[representative].group_id;
                }
            }
        }

        if (best_group != 0)
        {
            crashes[i].group_id = best_group;
            crashes[i].similarity = best_similarity;
        }
        else
        {
            representatives[group_count] = i;

            group_count++;

            crashes[i].group_id = group_count;
        }

        if (hash_table_insert(
                &table,
                &crashes[i],
                i) != 0)
        {
            hash_table_destroy(&table);

            return -1;
        }
    }

    hash_table_destroy(&table);

    return group_count;
}

void print_crash_groups(
    const CrashReport *crashes,
    const int *duplicate_of,
    char *const *filenames,
    int count,
    int group_count
)
{
    int duplicates = 0;
    int similar = 0;

    for (int i = 0; i < count; i++)
    {
        if (duplicate_of[i] != 0)
            duplicates++;

        else if (crashes[i].similarity >=
                 SIMILARITY_THRESHOLD)
            similar++;
    }

    printf("====================================\n");
    printf("       CRASH GROUPING ANALYZER\n");
    printf("====================================\n");

    printf("Total Crashes    : %d\n", count);
    printf("Total Groups     : %d\n", group_count);
    printf("Exact Duplicates : %d\n", duplicates);
    printf("Similar Crashes  : %d\n", similar);

    printf("Threshold        : %.2f%%\n",
           SIMILARITY_THRESHOLD);

    for (int group = 1; group <= group_count; group++)
    {
        int members = 0;

        for (int i = 0; i < count; i++)
        {
            if (crashes[i].group_id == group)
                members++;
        }

        printf("\n====================================\n");
        printf("GROUP %d (%d crashes)\n", group, members);
        printf("====================================\n");

        for (int i = 0; i < count; i++)
        {
            if (crashes[i].group_id != group)
                continue;

            printf("Crash ID    : %d\n", crashes[i].id);
            printf("File        : %s\n", filenames[i]);
            printf("Application : %s\n",
                   crashes[i].application[0]
                   ? crashes[i].application : "Unknown");

            printf("Signal      : %s\n",
                   crashes[i].signal[0]
                   ? crashes[i].signal : "Unknown");

            if (duplicate_of[i] != 0)
            {
                printf("Similarity  : 100.00%%\n");

                printf("Status      : Exact Duplicate of Crash #%d\n",
                       duplicate_of[i]);
            }
            else if (crashes[i].similarity >=
                     SIMILARITY_THRESHOLD)
            {
                printf("Similarity  : %.2f%%\n",
                       crashes[i].similarity);

                printf("Status      : Similar Crash\n");
            }
            else
            {
                printf("Similarity  : N/A\n");
                printf("Status      : Group Representative\n");
            }

            printf("------------------------------------\n");
        }
    }

    printf("\nCrash grouping completed successfully!\n");
}
