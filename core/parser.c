#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <ctype.h>
#include <limits.h>
#include <errno.h>

#include "parser.h"

static int extract_field(
    const char *line,
    const char *end,
    const char *key,
    char *destination,
    size_t capacity
)
{
    size_t key_length = strlen(key);

    if ((size_t)(end - line) < key_length)
        return 0;

    if (strncmp(line, key, key_length) != 0)
        return 0;

    const char *value = line + key_length;

    while (value < end && isspace((unsigned char)*value))
        value++;

    while (end > value && isspace((unsigned char)end[-1]))
        end--;

    size_t length = (size_t)(end - value);

    if (length >= capacity)
        return -1;

    memcpy(destination, value, length);
    destination[length] = '\0';

    return 1;
}

int parse_crash_report(
    const char *content,
    CrashReport *crash
)
{
    if (content == NULL || crash == NULL)
        return -1;

    memset(crash, 0, sizeof(*crash));

    char pid_text[32] = "";

    struct {
        const char *key;
        char *destination;
        size_t capacity;
    } fields[] = {
        {"Application:", crash->application,
         sizeof(crash->application)},

        {"PID:", pid_text,
         sizeof(pid_text)},

        {"Timestamp:", crash->timestamp,
         sizeof(crash->timestamp)},

        {"Signal:", crash->signal,
         sizeof(crash->signal)},

        {"Error:", crash->error_type,
         sizeof(crash->error_type)},

        {"Message:", crash->error_message,
         sizeof(crash->error_message)}
    };

    const char *line = content;

    while (*line != '\0')
    {
        const char *end = strchr(line, '\n');

        if (end == NULL)
            end = line + strlen(line);

        for (size_t i = 0;
             i < sizeof(fields) / sizeof(fields[0]);
             i++)
        {
            int result = extract_field(
                line,
                end,
                fields[i].key,
                fields[i].destination,
                fields[i].capacity
            );

            if (result == -1)
            {
                fprintf(stderr, "Error: Field is too long.\n");
                return -1;
            }

            if (result == 1)
                break;
        }

        line = (*end == '\n') ? end + 1 : end;
    }

    if (pid_text[0] != '\0')
    {
        char *endptr;
        errno = 0;

        long pid = strtol(pid_text, &endptr, 10);

        if (errno != 0 || *endptr != '\0' ||
            pid <= 0 || pid > INT_MAX)
        {
            fprintf(stderr, "Error: Invalid PID.\n");
            return -1;
        }

        crash->pid = (int)pid;
    }

    if (crash->application[0] == '\0' &&
        crash->signal[0] == '\0' &&
        crash->error_type[0] == '\0' &&
        crash->error_message[0] == '\0')
    {
        fprintf(stderr, "Error: Invalid crash report.\n");
        return -1;
    }

    crash->id = 1;

    return 0;
}
