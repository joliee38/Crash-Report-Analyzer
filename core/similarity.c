#include <stdio.h>
#include <string.h>
#include "similarity.h"

//access strack trace check
static int valid_trace(const CrashReport *crash)
{
    return crash != NULL &&
           crash->frame_count >= 0 &&
           crash->frame_count <= MAX_FRAMES;
}

// compare functions name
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

// calculate longest comman sequence 
int lcs_length(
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

    for (int i = 1; i <= m; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            if (same_function(
                    &first->frames[i - 1],
                    &second->frames[j - 1]))
            {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            }
            else
            {
                if (dp[i - 1][j] > dp[i][j - 1])
                {
                    dp[i][j] = dp[i - 1][j];
                }
                else
                {
                    dp[i][j] = dp[i][j - 1];
                }
            }
        }
    }

    return dp[m][n];
}

double calculate_similarity(
    const CrashReport *first,
    const CrashReport *second
)
{
    if (!valid_trace(first) ||
        !valid_trace(second))
    {
        return -1.0;
    }

    int m = first->frame_count;
    int n = second->frame_count;

    if (m == 0 || n == 0)
        return -1.0;

    int common = lcs_length(first, second);

    int maximum = (m > n) ? m : n;  //Ternary Operator

    return ((double)common / maximum) * 100.0;
}

//check signals 
static int known_signal(const char *signal)
{
    const char *signals[] = {
        "SIGSEGV",
        "SIGFPE",
        "SIGABRT",
        "SIGBUS",
        "SIGILL",
        "SIGTERM",
        "SIGKILL",
        "SIGINT"
    };

    for (size_t i = 0;
         i < sizeof(signals) / sizeof(signals[0]);
         i++)
    {
        if (strcmp(signal, signals[i]) == 0)
            return 1;
    }

    return 0;
}

//approve similarity , start here
int are_similar(
    const CrashReport *first,
    const CrashReport *second
)
{
    if (!valid_trace(first) ||
        !valid_trace(second))
    {
        return 0;
    }

    if (first->application[0] == '\0' ||
        second->application[0] == '\0')
    {
        return 0;
    }

    if (strcmp(first->application,
               second->application) != 0)
    {
        return 0;
    }

    if (!known_signal(first->signal) ||
        strcmp(first->signal, second->signal) != 0)
    {
        return 0;
    }

    double similarity =
        calculate_similarity(first, second);

    return similarity >= SIMILARITY_THRESHOLD;
}
