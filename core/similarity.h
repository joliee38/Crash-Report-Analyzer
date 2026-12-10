#ifndef SIMILARITY_H
#define SIMILARITY_H

#include "crash.h"

#define SIMILARITY_THRESHOLD 75.0

int lcs_length(
    const CrashReport *first,
    const CrashReport *second
);

double calculate_similarity(
    const CrashReport *first,
    const CrashReport *second
);

int are_similar(
    const CrashReport *first,
    const CrashReport *second
);

#endif