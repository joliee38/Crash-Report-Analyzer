#ifndef LEVENSHTEIN_H
#define LEVENSHTEIN_H

#include "crash.h"

int levenshtein_distance(
    const CrashReport *first,
    const CrashReport *second
);

double levenshtein_similarity(
    const CrashReport *first,
    const CrashReport *second
);

#endif