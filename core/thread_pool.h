#ifndef THREAD_POOL_H
#define THREAD_POOL_H

#include "crash.h"

#define DEFAULT_THREADS 4
#define MAX_THREADS 16

typedef int (*CrashLoader)(
    const char *filename,
    CrashReport *crash
);

int analyze_batch(
    char *const *filenames,
    CrashReport *crashes,
    int count,
    int thread_count,
    CrashLoader loader,
    int *results
);

#endif