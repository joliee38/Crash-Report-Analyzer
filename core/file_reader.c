#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include "file_reader.h"


char *read_crash_file(const char *filename)
{
    int fd = open(filename, O_RDONLY);

    if (fd == -1)
    {
        perror("Error opening file");
        return NULL;
    }

    char *buffer = malloc(MAX_FILE_SIZE + 1);

    if (buffer == NULL)
    {
        perror("Memory allocation failed");
        close(fd);
        return NULL;
    }

    size_t total = 0;
    ssize_t bytes_read;

    while (total < MAX_FILE_SIZE + 1)
    {
        bytes_read = read(
            fd,
            buffer + total,
            MAX_FILE_SIZE + 1 - total
        );

        if (bytes_read == -1)
        {
            if (errno == EINTR)
                continue;

            perror("Error reading file");
            free(buffer);
            close(fd);
            return NULL;
        }

        if (bytes_read == 0)
            break;

        total += (size_t)bytes_read;
    }

    close(fd);

    if (total > MAX_FILE_SIZE)
    {
        fprintf(stderr, "Error: File is too large.\n");
        free(buffer);
        return NULL;
    }

    if (total == 0)
    {
        fprintf(stderr, "Error: File is empty.\n");
        free(buffer);
        return NULL;
    }

    if (memchr(buffer, '\0', total) != NULL)
    {
        fprintf(stderr, "Error: Invalid text file.\n");
        free(buffer);
        return NULL;
    }

    buffer[total] = '\0';

    return buffer;
}

