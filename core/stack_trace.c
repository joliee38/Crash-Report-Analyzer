#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <errno.h>
#include "stack_trace.h"

static const char *skip_spaces(const char *text)
{
    while (isspace((unsigned char)*text))
        text++;

    return text;
}

static int read_token(
    const char **text,
    char *destination,
    size_t capacity
)
{
    const char *start = skip_spaces(*text);
    const char *end = start;

    while (*end != '\0' &&
           !isspace((unsigned char)*end))
    {
        end++;
    }

    size_t length = (size_t)(end - start);

    if (length == 0 || length >= capacity)
        return -1;

    memcpy(destination, start, length);
    destination[length] = '\0';

    *text = end;

    return 0;
}

static int parse_frame(
    const char *line,
    StackFrame *frame
)
{
    memset(frame, 0, sizeof(*frame));

    if (*line != '#')
        return -1;

    const char *number = line + 1;
    char *end;

    errno = 0;
    long frame_number = strtol(number, &end, 10);

    if (errno != 0 || end == number ||
        frame_number < 0 || frame_number > INT_MAX ||
        !isspace((unsigned char)*end))
    {
        return -1;
    }

    frame->frame_number = (int)frame_number;

    const char *position = end;

    if (read_token(
            &position,
            frame->address,
            sizeof(frame->address)) != 0)
    {
        return -1;
    }

    if (strncmp(frame->address, "0x", 2) != 0 ||
        frame->address[2] == '\0')
    {
        return -1;
    }

    for (size_t i = 2; frame->address[i] != '\0'; i++)
    {
        if (!isxdigit((unsigned char)frame->address[i]))
            return -1;
    }

    if (read_token(
            &position,
            frame->function,
            sizeof(frame->function)) != 0)
    {
        return -1;
    }

    position = skip_spaces(position);

    if (*position == '\0')
        return 0;

    if (strncmp(position, "at ", 3) != 0)
        return -1;

    position = skip_spaces(position + 3);

    const char *colon = strrchr(position, ':');

    if (colon == NULL)
        return -1;

    size_t file_length = (size_t)(colon - position);

    if (file_length == 0 ||
        file_length >= sizeof(frame->file))
    {
        return -1;
    }

    memcpy(frame->file, position, file_length);
    frame->file[file_length] = '\0';

    errno = 0;
    long line_number = strtol(colon + 1, &end, 10);

    if (errno != 0 || end == colon + 1 ||
        line_number <= 0 || line_number > INT_MAX ||
        *skip_spaces(end) != '\0')
    {
        return -1;
    }

    frame->line_number = (int)line_number;

    return 0;
}

int parse_stack_trace(
    const char *content,
    CrashReport *crash
)
{
    if (content == NULL || crash == NULL)
        return -1;

    crash->frame_count = 0;

    const char *line = content;
    int inside_stack = 0;

    while (*line != '\0')
    {
        const char *end = strchr(line, '\n');

        if (end == NULL)
            end = line + strlen(line);

        const char *start = line;
        const char *trimmed_end = end;

        while (start < trimmed_end &&
               isspace((unsigned char)*start))
        {
            start++;
        }

        while (trimmed_end > start &&
               isspace((unsigned char)trimmed_end[-1]))
        {
            trimmed_end--;
        }

        size_t length = (size_t)(trimmed_end - start);

        if (length == strlen("Stack Trace:") &&
            strncmp(start, "Stack Trace:", length) == 0)
        {
            inside_stack = 1;
        }

        else if (inside_stack &&
                 length > 0 &&
                 *start == '#')
        {
            if (crash->frame_count >= MAX_FRAMES)
            {
                fprintf(stderr, "Error: Too many stack frames.\n");
                return -1;
            }

            char frame_line[2048];

            if (length >= sizeof(frame_line))
            {
                fprintf(stderr, "Error: Stack frame is too long.\n");
                return -1;
            }

            memcpy(frame_line, start, length);
            frame_line[length] = '\0';

            StackFrame *frame =
                &crash->frames[crash->frame_count];

            if (parse_frame(frame_line, frame) != 0)
            {
                fprintf(stderr, "Error: Invalid stack frame.\n");
                return -1;
            }

            crash->frame_count++;
        }

        line = (*end == '\n') ? end + 1 : end;
    }

    return 0;
}

void print_stack_trace(const CrashReport *crash)
{
    if (crash == NULL)
        return;

    printf("\n====================================\n");
    printf("            STACK TRACE\n");
    printf("====================================\n");

    printf("Total Frames: %d\n\n", crash->frame_count);

    if (crash->frame_count == 0)
    {
        printf("No stack trace available.\n");
        return;
    }

    for (int i = 0; i < crash->frame_count; i++)
    {
        const StackFrame *frame = &crash->frames[i];

        printf("Frame #%d\n", frame->frame_number);
        printf("Address  : %s\n", frame->address);
        printf("Function : %s\n", frame->function);

        printf("File     : %s\n",
               frame->file[0] ? frame->file : "Unknown");

        if (frame->line_number > 0)
            printf("Line     : %d\n", frame->line_number);
        else
            printf("Line     : Unknown\n");

        printf("------------------------------------\n");
    }

    printf("\nTop Stack Frame: %s\n",
           crash->frames[0].function);
}