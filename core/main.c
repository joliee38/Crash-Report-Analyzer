#include <stdio.h>
#include <string.h>
#include "crash.h"

int main(void)
{
    CrashReport crash = {0};

    crash.id = 1;
    crash.pid = 1024;

    strcpy(crash.application, "calculator");
    strcpy(crash.signal, "SIGSEGV");
    strcpy(crash.error_type, "Segmentation Fault");
    strcpy(crash.timestamp, "2026-12-10 10:30:00");

    crash.frame_count = 0;
    crash.group_id = 0;
    crash.similarity = 0.0;

    printf("====================================\n");
    printf("       CRASH REPORT ANALYZER\n");
    printf("====================================\n");

    printf("Crash ID    : %d\n", crash.id);
    printf("Application : %s\n", crash.application);
    printf("PID         : %d\n", crash.pid);
    printf("Signal      : %s\n", crash.signal);
    printf("Error Type  : %s\n", crash.error_type);
    printf("Timestamp   : %s\n", crash.timestamp);

    printf("====================================\n");
    printf("Core Engine Initialized Successfully!\n");

    return 0;
}