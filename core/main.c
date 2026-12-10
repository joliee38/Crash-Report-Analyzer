#include <stdio.h>
#include <stdlib.h>
#include "crash.h"
#include "file_reader.h"
#include "parser.h"
#include "signal_analyzer.h"
#include "stack_trace.h"

static const char *display_value(const char *value)
{
    return value[0] != '\0' ? value : "Unknown";
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: ./analyzer <crash_file>\n");
        return 1;
    }

    char *content = read_crash_file(argv[1]);

    if (content == NULL)
        return 1;

    CrashReport crash;

    if (parse_crash_report(content, &crash) != 0)
    {
        free(content);
        return 1;
    }

    if (parse_stack_trace(content, &crash) != 0)
    {
        free(content);
        return 1;
    }

    analyze_signal(&crash);

    free(content);

    printf("====================================\n");
    printf("       CRASH REPORT ANALYZER\n");
    printf("====================================\n");

    printf("File        : %s\n", argv[1]);
    printf("Crash ID    : %d\n", crash.id);

    printf("Application : %s\n",
           display_value(crash.application));

    if (crash.pid > 0)
        printf("PID         : %d\n", crash.pid);
    else
        printf("PID         : Unknown\n");

    printf("Timestamp   : %s\n",
           display_value(crash.timestamp));

    printf("Signal      : %s\n",
           display_value(crash.signal));

    printf("Error Type  : %s\n",
           display_value(crash.error_type));

    printf("Message     : %s\n",
           display_value(crash.error_message));

    printf("\n====================================\n");
    printf("           CRASH ANALYSIS\n");
    printf("====================================\n");

    printf("Probable Cause:\n%s\n",
           crash.probable_cause);

    printf("\nRecommendation:\n%s\n",
           crash.recommendation);

    print_stack_trace(&crash);

    printf("\n====================================\n");
    printf("Crash analyzed successfully!\n");

    return 0;
}