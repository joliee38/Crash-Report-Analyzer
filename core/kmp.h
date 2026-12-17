#ifndef KMP_H
#define KMP_H

// Search crash files with normal output
int search_crash_files(
    const char *pattern,
    int count,
    char *const *filenames
);

// Search crash files with JSON output
int search_crash_files_json(
    const char *pattern,
    int count,
    char *const *filenames
);

#endif
