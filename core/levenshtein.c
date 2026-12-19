#include <string.h>
#include "levenshtein.h"

static int minimum(int a, int b, int c)
{
    int min = (a < b) ? a : b;

    return (min < c) ? min : c;
}

static int valid_trace(const CrashReport *crash)
{
    return crash != NULL &&
           crash->frame_count > 0 &&
           crash->frame_count <= MAX_FRAMES;
}

static int same_function(
    const StackFrame *first,
    const StackFrame *second
)
{
    if (first->function[0] == '\0' ||
        second->function[0] == '\0')
    {
        return 0;
    }

    if (strcmp(first->function, "??") == 0 ||
        strcmp(second->function, "??") == 0)
    {
        return 0;
    }

    return strcmp(
        first->function,
        second->function
    ) == 0;
}

int levenshtein_distance(
    const CrashReport *first,
    const CrashReport *second
)
{
    if (!valid_trace(first) ||
        !valid_trace(second))
    {
        return -1;
    }

    int m = first->frame_count;
    int n = second->frame_count;

    int dp[MAX_FRAMES + 1][MAX_FRAMES + 1] = {0};

    for (int i = 0; i <= m; i++)
        dp[i][0] = i;

    for (int j = 0; j <= n; j++)
        dp[0][j] = j;

    // Dynamic Programming: find the minimum edit distance by comparing insertion, deletion, and substitution costs for each pair of stack frames.
    for (int i = 1; i <= m; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            int cost = same_function(
                &first->frames[i - 1],
                &second->frames[j - 1]
            ) ? 0 : 1;

            dp[i][j] = minimum(
                dp[i - 1][j] + 1,
                dp[i][j - 1] + 1,
                dp[i - 1][j - 1] + cost
            );
        }
    }

    return dp[m][n];
}

double levenshtein_similarity(
    const CrashReport *first,
    const CrashReport *second
)
{
    int distance = levenshtein_distance(
        first,
        second
    );

    if (distance < 0)
        return -1.0;

    int m = first->frame_count;
    int n = second->frame_count;

    int maximum = (m > n) ? m : n;

    return (
        1.0 - (double)distance / maximum
    ) * 100.0;
    
}
