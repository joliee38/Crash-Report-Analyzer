
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "kmp.h"
#include "file_reader.h"
#include "report.h"

// Build the LPS array
static void build_lps(
    const char *pattern,
    size_t length,
    size_t *lps
)
{
    size_t prefix = 0;
    size_t i = 1;

    lps[0] = 0;

    while (i < length)
    {
        if (pattern[i] == pattern[prefix])
        {
            prefix++;
            lps[i] = prefix;
            i++;
        }
        else if (prefix != 0)
        {
            prefix = lps[prefix - 1];
        }
        else
        {
            lps[i] = 0;
            i++;
        }
    }
}

// Search for the pattern using KMP
static int kmp_search(
    const char *text,
    size_t text_length,
    const char *pattern,
    size_t pattern_length,
    const size_t *lps
)
{
    size_t i = 0;
    size_t j = 0;

    while (i < text_length)
    {
        if (text[i] == pattern[j])
        {
            i++;
            j++;

            if (j == pattern_length)
                return 1;
        }
        else if (j != 0)
        {
            j = lps[j - 1];
        }
        else
        {
            i++;
        }
    }

    return 0;
}

// Search in all crash report files
static int search_files(
    const char *pattern,
    int count,
    char *const *filenames,
    int json_mode
)
{
    // Check input validity
    if (pattern == NULL ||
        pattern[0] == '\0' ||
        count <= 0 ||
        filenames == NULL ||
        strchr(pattern, '\n') != NULL)
    {
        fprintf(stderr,
                "Error: Invalid search request.\n");

        return 2;
    }

    size_t pattern_length = strlen(pattern);

    // Allocate memory for LPS and skipped files
    size_t *lps = calloc(
        pattern_length,
        sizeof(*lps)
    );

    char **skipped = calloc(
        (size_t)count,
        sizeof(*skipped)
    );

    if (lps == NULL || skipped == NULL)
    {
        fprintf(stderr, "Memory allocation failed.\n");

        free(lps);
        free(skipped);

        return 2;
    }

    // Build LPS array
    build_lps(pattern, pattern_length, lps);

    size_t matching_lines = 0;
    int skipped_count = 0;

    // Print JSON header
    if (json_mode)
    {
        printf("{\n\"pattern\": ");
        json_write_string(stdout, pattern);

        printf(",\n\"algorithm\": \"KMP\",\n");
        printf("\"results\": [\n");
    }

    // Loop through all files
    for (int i = 0; i < count; i++)
    {
        char *content = read_crash_file(filenames[i]);

        // Skip files that cannot be read
        if (content == NULL)
        {
            skipped[skipped_count++] = filenames[i];

            fprintf(stderr,
                    "Skipped: %s\n", filenames[i]);

            continue;
        }

        char *line = content;
        size_t line_number = 1;

        // Process each line
        while (*line != '\0')
        {
            char *end = strchr(line, '\n');

            if (end == NULL)
                end = line + strlen(line);

            size_t length = (size_t)(end - line);

            // Check if the pattern matches
            if (kmp_search(
                    line,
                    length,
                    pattern,
                    pattern_length,
                    lps))
            {
                if (json_mode)
                {
                    if (matching_lines > 0)
                        printf(",\n");

                    printf("{\"file\": ");
                    json_write_string(stdout, filenames[i]);

                    printf(", \"line\": %zu, \"text\": ",
                           line_number);

                    char saved = *end;
                    *end = '\0';

                    json_write_string(stdout, line);

                    *end = saved;

                    printf("}");
                }
                else
                {
                    // Print matching results
                    printf("%s:%zu: ",
                           filenames[i],
                           line_number);

                    fwrite(line, 1, length, stdout);
                    printf("\n");
                }

                matching_lines++;
            }

            if (*end == '\0')
                break;

            line = end + 1;
            line_number++;
        }

        free(content);
    }

    // Print final results
    if (json_mode)
    {
        printf("\n],\n");
        printf("\"matching_lines\": %zu,\n",
               matching_lines);

        printf("\"skipped\": [");

        for (int i = 0; i < skipped_count; i++)
        {
            if (i > 0)
                printf(", ");

            json_write_string(stdout, skipped[i]);
        }

        printf("]\n}\n");
    }
    else
    {
        printf("Matching lines: %zu\n", matching_lines);

        if (matching_lines == 0)
            printf("No matching crash reports found.\n");
    }

    // Free allocated memory
    free(lps);
    free(skipped);

    // Check for output errors
    if (fflush(stdout) == EOF ||
        ferror(stdout) ||
        skipped_count > 0)
    {
        return 2;
    }

    return matching_lines > 0 ? 0 : 1;
}

// Search with normal output
int search_crash_files(
    const char *pattern,
    int count,
    char *const *filenames
)
{
    return search_files(
        pattern, count, filenames, 0
    );
}

// Search with JSON output
int search_crash_files_json(
    const char *pattern,
    int count,
    char *const *filenames
)
{
    return search_files(
        pattern, count, filenames, 1
    );
}
