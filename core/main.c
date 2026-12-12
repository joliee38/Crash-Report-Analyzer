#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "crash.h"
#include "file_reader.h"
#include "parser.h"
#include "signal_analyzer.h"
#include "stack_trace.h"
#include "similarity.h"
#include "grouping.h"
#include "thread_pool.h"
#include "report.h"
#include "kmp.h"
#include "levenshtein.h"

static const char *display_value(const char *value)
{
    return value[0] != '\0' ? value : "Unknown";
}

static int load_crash(
    const char *filename,
    CrashReport *crash
)
{
    char *content = read_crash_file(filename);

    if (content == NULL)
        return -1;

    if (parse_crash_report(content, crash) != 0)
    {
        free(content);
        return -1;
    }

    if (parse_stack_trace(content, crash) != 0)
    {
        free(content);
        return -1;
    }

    analyze_signal(crash);

    free(content);

    return 0;
}

static void print_crash(
    const char *filename,
    const CrashReport *crash
)
{
    printf("====================================\n");
    printf("       CRASH REPORT ANALYZER\n");
    printf("====================================\n");

    printf("File        : %s\n", filename);
    printf("Crash ID    : %d\n", crash->id);

    printf("Application : %s\n",
           display_value(crash->application));

    if (crash->pid > 0)
        printf("PID         : %d\n", crash->pid);
    else
        printf("PID         : Unknown\n");

    printf("Timestamp   : %s\n",
           display_value(crash->timestamp));

    printf("Signal      : %s\n",
           display_value(crash->signal));

    printf("Error Type  : %s\n",
           display_value(crash->error_type));

    printf("Message     : %s\n",
           display_value(crash->error_message));

    printf("\n====================================\n");
    printf("           CRASH ANALYSIS\n");
    printf("====================================\n");

    printf("Probable Cause:\n%s\n",
           crash->probable_cause);

    printf("\nRecommendation:\n%s\n",
           crash->recommendation);

    print_stack_trace(crash);

    printf("\n====================================\n");
    printf("Crash analyzed successfully!\n");
}

static int compare_crashes(
    const char *first_file,
    const char *second_file
)
{
    CrashReport first;
    CrashReport second;

    if (load_crash(first_file, &first) != 0)
        return 1;

    if (load_crash(second_file, &second) != 0)
        return 1;

    int common = lcs_length(&first, &second);

    double lcs_score =
        calculate_similarity(&first, &second);

    int edit_distance =
        levenshtein_distance(&first, &second);

    double edit_score =
        levenshtein_similarity(&first, &second);

    printf("====================================\n");
    printf("       CRASH SIMILARITY ANALYZER\n");
    printf("====================================\n");

    printf("Algorithms: LCS and Levenshtein\n");

    printf("\nFirst Crash:\n");
    printf("File        : %s\n", first_file);
    printf("Application : %s\n",
           display_value(first.application));
    printf("Signal      : %s\n",
           display_value(first.signal));
    printf("Total Frames: %d\n", first.frame_count);

    printf("\nSecond Crash:\n");
    printf("File        : %s\n", second_file);
    printf("Application : %s\n",
           display_value(second.application));
    printf("Signal      : %s\n",
           display_value(second.signal));
    printf("Total Frames: %d\n", second.frame_count);

    printf("\n====================================\n");
    printf("          SIMILARITY RESULT\n");
    printf("====================================\n");

    if (lcs_score < 0.0 || edit_score < 0.0)
    {
        printf("LCS Similarity: Unavailable\n");
        printf("Levenshtein Similarity: Unavailable\n");
        printf("Result: Insufficient stack trace data.\n");

        return 0;
    }

    printf("LCS Length             : %d\n", common);

    printf("LCS Similarity         : %.2f%%\n",
           lcs_score);

    printf("Levenshtein Distance   : %d\n",
           edit_distance);

    printf("Levenshtein Similarity : %.2f%%\n",
           edit_score);

    printf("Threshold              : %.2f%%\n",
           SIMILARITY_THRESHOLD);

    if (are_similar(&first, &second))
        printf("Result: Similar Crashes\n");
    else
        printf("Result: Different Crashes\n");

    printf("====================================\n");

    return 0;
}

static int analyze_multiple_crashes(
    int count,
    char *filenames[],
    int thread_count,
    const char *format
)
{
    if (count <= 0 || count > MAX_REPORTS)
    {
        fprintf(stderr,
                "Error: Invalid number of crash reports.\n");

        return 1;
    }

    CrashReport *crashes =
        calloc((size_t)count, sizeof(*crashes));

    int duplicate_of[MAX_REPORTS] = {0};
    int results[MAX_REPORTS] = {0};

    char *valid_filenames[MAX_REPORTS];
    char *skipped[MAX_REPORTS];

    int valid_count = 0;
    int skipped_count = 0;
    int exit_code = 1;

    if (crashes == NULL)
    {
        fprintf(stderr, "Memory allocation failed.\n");
        return 1;
    }

    if (format == NULL)
    {
        printf("====================================\n");
        printf("       BATCH CRASH PROCESSING\n");
        printf("====================================\n");

        printf("Total Files: %d\n", count);
        printf("Requested Workers: %d\n", thread_count);

        fflush(stdout);
    }

    if (analyze_batch(
            filenames,
            crashes,
            count,
            thread_count,
            load_crash,
            results) != 0)
    {
        fprintf(stderr, "Batch analysis failed.\n");

        goto cleanup;
    }

    for (int i = 0; i < count; i++)
    {
        if (results[i] == 0)
        {
            if (valid_count != i)
                crashes[valid_count] = crashes[i];

            valid_filenames[valid_count++] = filenames[i];
        }
        else
        {
            skipped[skipped_count++] = filenames[i];

            fprintf(stderr,
                    "Skipped: %s\n", filenames[i]);
        }
    }

    if (format == NULL)
    {
        printf("Successful Files: %d\n", valid_count);
        printf("Skipped Files: %d\n", skipped_count);
    }

    if (valid_count == 0)
    {
        fprintf(stderr,
                "Error: All crash reports failed.\n");

        if (format != NULL &&
            strcmp(format, "json") == 0)
        {
            if (generate_report(
                    stdout,
                    format,
                    crashes,
                    duplicate_of,
                    valid_filenames,
                    0,
                    0,
                    skipped,
                    skipped_count) != 0)
            {
                fprintf(stderr,
                        "Report generation failed.\n");
            }
        }

        goto cleanup;
    }

    int group_count = group_crashes(
        crashes,
        valid_count,
        duplicate_of
    );

    if (group_count < 0)
    {
        fprintf(stderr, "Crash grouping failed.\n");
        goto cleanup;
    }

    if (format != NULL)
    {
        if (generate_report(
                stdout,
                format,
                crashes,
                duplicate_of,
                valid_filenames,
                valid_count,
                group_count,
                skipped,
                skipped_count) != 0)
        {
            fprintf(stderr, "Report generation failed.\n");
            goto cleanup;
        }
    }
    else
    {
        printf("\nValid crash reports analyzed successfully!\n\n");

        print_crash_groups(
            crashes,
            duplicate_of,
            valid_filenames,
            valid_count,
            group_count
        );
    }

    exit_code = 0;

cleanup:

    free(crashes);

    return exit_code;
}

int main(int argc, char *argv[])
{
    if (argc >= 2 &&
        (strcmp(argv[1], "--search") == 0 ||
         strcmp(argv[1], "--search-json") == 0))
    {
        if (argc < 4)
        {
            fprintf(stderr,
                    "Usage: ./analyzer %s <pattern> <files>\n",
                    argv[1]);

            return 2;
        }

        if (strcmp(argv[1], "--search-json") == 0)
        {
            return search_crash_files_json(
                argv[2], argc - 3, argv + 3
            );
        }

        return search_crash_files(
            argv[2], argc - 3, argv + 3
        );
    }

    if (argc >= 3 &&
        strcmp(argv[1], "--group") == 0)
    {
        return analyze_multiple_crashes(
            argc - 2, argv + 2,
            DEFAULT_THREADS, NULL
        );
    }

    if (argc >= 3 &&
        strcmp(argv[1], "--group-sequential") == 0)
    {
        return analyze_multiple_crashes(
            argc - 2, argv + 2, 1, NULL
        );
    }

    if (argc >= 3 &&
        strcmp(argv[1], "--json") == 0)
    {
        return analyze_multiple_crashes(
            argc - 2, argv + 2,
            DEFAULT_THREADS, "json"
        );
    }

    if (argc >= 3 &&
        strcmp(argv[1], "--csv") == 0)
    {
        return analyze_multiple_crashes(
            argc - 2, argv + 2,
            DEFAULT_THREADS, "csv"
        );
    }

    if (argc >= 3 &&
        strcmp(argv[1], "--txt") == 0)
    {
        return analyze_multiple_crashes(
            argc - 2, argv + 2,
            DEFAULT_THREADS, "txt"
        );
    }

    if (argc == 4 &&
        strcmp(argv[1], "--compare") == 0)
    {
        return compare_crashes(argv[2], argv[3]);
    }

    if (argc == 2 && argv[1][0] != '-')
    {
        CrashReport crash;

        if (load_crash(argv[1], &crash) != 0)
            return 1;

        print_crash(argv[1], &crash);

        return 0;
    }

    fprintf(stderr,
        "Usage: ./analyzer <crash_file>\n"
        "       ./analyzer --compare <file1> <file2>\n"
        "       ./analyzer --group <files>\n"
        "       ./analyzer --group-sequential <files>\n"
        "       ./analyzer --json <files>\n"
        "       ./analyzer --csv <files>\n"
        "       ./analyzer --txt <files>\n"
        "       ./analyzer --search <pattern> <files>\n"
        "       ./analyzer --search-json <pattern> <files>\n");

    return 1;
}