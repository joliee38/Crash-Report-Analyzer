#ifndef GROUPING_H
#define GROUPING_H

#include "crash.h"

#define MAX_REPORTS 256

int group_crashes(
    CrashReport *crashes,
    int count,
    int *duplicate_of
);

void print_crash_groups(
    const CrashReport *crashes,
    const int *duplicate_of,
    char *const *filenames,
    int count,
    int group_count
);

#endif
