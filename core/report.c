#include <stdio.h>
#include <string.h>
#include "report.h"
#include "similarity.h"

static void json_string(FILE *out, const char *text)
{
    fputc('"', out);

    while (*text != '\0')
    {
        unsigned char ch = (unsigned char)*text++;

        switch (ch)
        {
            case '"':
                fputs("\\\"", out);
                break;

            case '\\':
                fputs("\\\\", out);
                break;

            case '\n':
                fputs("\\n", out);
                break;

            case '\r':
                fputs("\\r", out);
                break;

            case '\t':
                fputs("\\t", out);
                break;

            default:
                if (ch < 32)
                    fprintf(out, "\\u%04x", (unsigned int)ch);
                else
                    fputc(ch, out);
        }
    }

    fputc('"', out);
}

static void json_field(
    FILE *out,
    const char *key,
    const char *value
)
{
    json_string(out, key);
    fputs(": ", out);
    json_string(out, value);
    fputs(",\n", out);
}

static const char *get_status(
    const CrashReport *crash,
    int duplicate
)
{
    if (duplicate != 0)
        return "Exact Duplicate";

    if (crash->similarity >= SIMILARITY_THRESHOLD)
        return "Similar Crash";

    return "Group Representative";
}

static void generate_json(
    FILE *out,
    const CrashReport *crashes,
    const int *duplicate_of,
    char *const *filenames,
    int count,
    int group_count
)
{
    int duplicates = 0;
    int similar = 0;

    for (int i = 0; i < count; i++)
    {
        if (duplicate_of[i] != 0)
            duplicates++;

        else if (crashes[i].similarity >=
                 SIMILARITY_THRESHOLD)
            similar++;
    }

    fprintf(out, "{\n");
    fprintf(out, "\"total_crashes\": %d,\n", count);
    fprintf(out, "\"total_groups\": %d,\n", group_count);
    fprintf(out, "\"exact_duplicates\": %d,\n", duplicates);
    fprintf(out, "\"similar_crashes\": %d,\n", similar);
    fprintf(out, "\"threshold\": %.2f,\n",
            SIMILARITY_THRESHOLD);

    fprintf(out, "\"crashes\": [\n");

    for (int i = 0; i < count; i++)
    {
        const CrashReport *c = &crashes[i];

        fprintf(out, "{\n");

        fprintf(out, "\"id\": %d,\n", c->id);

        json_field(out, "filename", filenames[i]);
        json_field(out, "application", c->application);

        fprintf(out, "\"pid\": %d,\n", c->pid);

        json_field(out, "timestamp", c->timestamp);
        json_field(out, "signal", c->signal);
        json_field(out, "error_type", c->error_type);
        json_field(out, "error_message", c->error_message);
        json_field(out, "probable_cause", c->probable_cause);
        json_field(out, "recommendation", c->recommendation);

        fprintf(out, "\"group_id\": %d,\n", c->group_id);

        if (c->similarity < 0)
            fprintf(out, "\"similarity\": null,\n");
        else
            fprintf(out, "\"similarity\": %.2f,\n",
                    c->similarity);

        fprintf(out, "\"duplicate_of\": %d,\n",
                duplicate_of[i]);

        json_field(
            out,
            "status",
            get_status(c, duplicate_of[i])
        );

        fprintf(out, "\"frame_count\": %d,\n",
                c->frame_count);

        fprintf(out, "\"stack_trace\": [\n");

        for (int j = 0; j < c->frame_count; j++)
        {
            const StackFrame *f = &c->frames[j];

            fprintf(out, "{\n");

            fprintf(out, "\"frame_number\": %d,\n",
                    f->frame_number);

            json_field(out, "address", f->address);
            json_field(out, "function", f->function);
            json_field(out, "file", f->file);

            fprintf(out, "\"line_number\": %d\n",
                    f->line_number);

            fprintf(out, "}");

            if (j < c->frame_count - 1)
                fprintf(out, ",");

            fprintf(out, "\n");
        }

        fprintf(out, "]\n");
        fprintf(out, "}");

        if (i < count - 1)
            fprintf(out, ",");

        fprintf(out, "\n");
    }

    fprintf(out, "]\n");
    fprintf(out, "}\n");
}

static void csv_field(FILE *out, const char *text)
{
    fputc('"', out);

    while (*text != '\0')
    {
        if (*text == '"')
            fputc('"', out);

        fputc(*text, out);
        text++;
    }

    fputc('"', out);
}

static void generate_csv(
    FILE *out,
    const CrashReport *crashes,
    const int *duplicate_of,
    char *const *filenames,
    int count
)
{
    fprintf(out,
        "ID,Filename,Application,PID,Timestamp,"
        "Signal,Error Type,Error Message,"
        "Probable Cause,Recommendation,"
        "Group ID,Similarity,Duplicate Of,"
        "Status,Frame Count,Top Function\n");

    for (int i = 0; i < count; i++)
    {
        const CrashReport *c = &crashes[i];

        fprintf(out, "%d,", c->id);

        csv_field(out, filenames[i]);
        fputc(',', out);

        csv_field(out, c->application);
        fprintf(out, ",%d,", c->pid);

        csv_field(out, c->timestamp);
        fputc(',', out);

        csv_field(out, c->signal);
        fputc(',', out);

        csv_field(out, c->error_type);
        fputc(',', out);

        csv_field(out, c->error_message);
        fputc(',', out);

        csv_field(out, c->probable_cause);
        fputc(',', out);

        csv_field(out, c->recommendation);

        fprintf(out, ",%d,", c->group_id);

        if (c->similarity >= 0)
            fprintf(out, "%.2f", c->similarity);

        fprintf(out, ",%d,", duplicate_of[i]);

        csv_field(
            out,
            get_status(c, duplicate_of[i])
        );

        fprintf(out, ",%d,", c->frame_count);

        csv_field(
            out,
            c->frame_count > 0
            ? c->frames[0].function
            : "Unknown"
        );

        fputc('\n', out);
    }
}

static void generate_txt(
    FILE *out,
    const CrashReport *crashes,
    const int *duplicate_of,
    char *const *filenames,
    int count,
    int group_count
)
{
    int duplicates = 0;
    int similar = 0;

    for (int i = 0; i < count; i++)
    {
        if (duplicate_of[i] != 0)
            duplicates++;

        else if (crashes[i].similarity >=
                 SIMILARITY_THRESHOLD)
            similar++;
    }

    fprintf(out, "====================================\n");
    fprintf(out, "       CRASH ANALYSIS REPORT\n");
    fprintf(out, "====================================\n");

    fprintf(out, "Total Crashes: %d\n", count);
    fprintf(out, "Total Groups: %d\n", group_count);
    fprintf(out, "Exact Duplicates: %d\n", duplicates);
    fprintf(out, "Similar Crashes: %d\n", similar);

    fprintf(out, "Algorithm: LCS\n");
    fprintf(out, "Threshold: %.2f%%\n",
            SIMILARITY_THRESHOLD);

    for (int i = 0; i < count; i++)
    {
        const CrashReport *c = &crashes[i];

        fprintf(out, "\n====================================\n");
        fprintf(out, "CRASH #%d\n", c->id);
        fprintf(out, "====================================\n");

        fprintf(out, "Filename: %s\n", filenames[i]);
        fprintf(out, "Application: %s\n", c->application);
        fprintf(out, "PID: %d\n", c->pid);
        fprintf(out, "Timestamp: %s\n", c->timestamp);
        fprintf(out, "Signal: %s\n", c->signal);
        fprintf(out, "Error Type: %s\n", c->error_type);
        fprintf(out, "Message: %s\n", c->error_message);
        fprintf(out, "Group ID: %d\n", c->group_id);

        fprintf(out, "Status: %s\n",
                get_status(c, duplicate_of[i]));

        if (c->similarity < 0)
            fprintf(out, "Similarity: N/A\n");
        else
            fprintf(out, "Similarity: %.2f%%\n",
                    c->similarity);

        if (duplicate_of[i] != 0)
            fprintf(out, "Duplicate Of: Crash #%d\n",
                    duplicate_of[i]);

        fprintf(out, "\nProbable Cause:\n%s\n",
                c->probable_cause);

        fprintf(out, "\nRecommendation:\n%s\n",
                c->recommendation);

        fprintf(out, "\nStack Trace (%d frames):\n",
                c->frame_count);

        for (int j = 0; j < c->frame_count; j++)
        {
            const StackFrame *f = &c->frames[j];

            fprintf(out, "#%d %s %s",
                    f->frame_number,
                    f->address,
                    f->function);

            if (f->file[0] != '\0')
                fprintf(out, " at %s", f->file);

            if (f->line_number > 0)
                fprintf(out, ":%d", f->line_number);

            fputc('\n', out);
        }
    }

    fprintf(out, "\n====================================\n");
    fprintf(out, "End of Report\n");
}

int generate_report(
    FILE *output,
    const char *format,
    const CrashReport *crashes,
    const int *duplicate_of,
    char *const *filenames,
    int count,
    int group_count
)
{
    if (output == NULL ||
        format == NULL ||
        crashes == NULL ||
        duplicate_of == NULL ||
        filenames == NULL ||
        count <= 0)
    {
        return -1;
    }

    if (strcmp(format, "json") == 0)
    {
        generate_json(
            output, crashes, duplicate_of,
            filenames, count, group_count
        );
    }
    else if (strcmp(format, "csv") == 0)
    {
        generate_csv(
            output, crashes, duplicate_of,
            filenames, count
        );
    }
    else if (strcmp(format, "txt") == 0)
    {
        generate_txt(
            output, crashes, duplicate_of,
            filenames, count, group_count
        );
    }
    else
    {
        return -1;
    }

    if (fflush(output) == EOF || ferror(output))
        return -1;

    return 0;
}