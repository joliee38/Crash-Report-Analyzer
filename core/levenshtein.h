#ifndef LEVENSHTEIN_H
#define LEVENSHTEIN_H

#include "crash.h"

// Declares functions for calculating edit distance and similarity between two crash reports.

int levenshtein_distance(
    const CrashReport *first,
    const CrashReport *second
);

double levenshtein_similarity(
    const CrashReport *first,
    const CrashReport *second
);

#endif
