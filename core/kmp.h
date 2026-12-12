#ifndef KMP_H
#define KMP_H

int search_crash_files(
    const char *pattern,
    int count,
    char *const *filenames
);

int search_crash_files_json(
    const char *pattern,
    int count,
    char *const *filenames
);

#endif