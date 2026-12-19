#ifndef REPORT_H
#define REPORT_H

#include <stdio.h>
#include "crash.h"

void json_write_string(
    FILE *out,
    const char *text
);

int generate_report(
    FILE *output,
    const char *format,
    const CrashReport *crashes,
    const int *duplicate_of,
    char *const *filenames,
    int count,
    int group_count,
    char *const *skipped,
    int skipped_count
);

#endif
