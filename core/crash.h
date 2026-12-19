#ifndef CRASH_H
#define CRASH_H
#define MAX_NAME 128
#define MAX_MESSAGE 512
#define MAX_PATH 512
#define MAX_FRAMES 100


typedef struct {
    int frame_number;
    char address[32];
    char function[MAX_NAME];
    char file[MAX_PATH];
    int line_number;
} StackFrame;

typedef struct {
    int id;
    char application[MAX_NAME];
    int pid;
    char timestamp[64];

    char signal[32];
    char error_type[MAX_NAME];
    char error_message[MAX_MESSAGE];

    char probable_cause[MAX_MESSAGE];
    char recommendation[MAX_MESSAGE];

    StackFrame frames[MAX_FRAMES];
    int frame_count;

    int group_id;
    double similarity;

} CrashReport;
#endif


