#ifndef REPORT_H
#define REPORT_H

#include <stdio.h>
#include "crash.h"

int generate_report(
    FILE *output,
    const char *format,
    const CrashReport *crashes,
    const int *duplicate_of,
    char *const *filenames,
    int count,
    int group_count
);

#endif