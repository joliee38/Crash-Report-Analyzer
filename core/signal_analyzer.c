#include <stdio.h>
#include <string.h>
#include "signal_analyzer.h"

static void set_diagnosis(
    CrashReport *crash,
    const char *cause,
    const char *recommendation
)
{
    snprintf(crash->probable_cause,
             sizeof(crash->probable_cause),
             "%s", cause);

    snprintf(crash->recommendation,
             sizeof(crash->recommendation),
             "%s", recommendation);
}

static int has_error(
    const CrashReport *crash,
    const char *error
)
{
    return strstr(crash->error_type, error) != NULL ||
           strstr(crash->error_message, error) != NULL;
}

void analyze_signal(CrashReport *crash)
{
    if (crash == NULL)
        return;

    if (has_error(crash, "Double Free") ||
        has_error(crash, "double free"))
    {
        set_diagnosis(
            crash,
            "Memory may have been freed twice.",
            "Review memory ownership and free each allocation once."
        );
    }

    else if (has_error(crash, "Use After Free") ||
             has_error(crash, "use-after-free"))
    {
        set_diagnosis(
            crash,
            "Access to previously released memory.",
            "Check pointer lifetimes and use AddressSanitizer."
        );
    }

    else if (has_error(crash, "Heap Buffer Overflow") ||
             has_error(crash, "heap-buffer-overflow"))
    {
        set_diagnosis(
            crash,
            "Access outside allocated heap memory.",
            "Check allocation sizes and array boundaries."
        );
    }

    else if (has_error(crash, "Stack Overflow") ||
             has_error(crash, "stack-overflow"))
    {
        set_diagnosis(
            crash,
            "Stack space may have been exhausted.",
            "Check recursion depth and large local variables."
        );
    }

    else if (strcmp(crash->signal, "SIGSEGV") == 0)
    {
        set_diagnosis(
            crash,
            "Possible invalid memory access.",
            "Check pointers, array boundaries, and memory lifetime."
        );
    }

    else if (strcmp(crash->signal, "SIGFPE") == 0)
    {
        set_diagnosis(
            crash,
            "Possible division by zero or arithmetic exception.",
            "Validate operands and check arithmetic operations."
        );
    }

    else if (strcmp(crash->signal, "SIGABRT") == 0)
    {
        set_diagnosis(
            crash,
            "Abnormal termination or failed assertion.",
            "Check assertions, abort calls, and memory corruption."
        );
    }

    else if (strcmp(crash->signal, "SIGBUS") == 0)
    {
        set_diagnosis(
            crash,
            "Possible invalid memory mapping or alignment.",
            "Check memory alignment and mapped file boundaries."
        );
    }

    else if (strcmp(crash->signal, "SIGILL") == 0)
    {
        set_diagnosis(
            crash,
            "An illegal CPU instruction may have been executed.",
            "Check executable compatibility and corrupted code."
        );
    }

    else if (strcmp(crash->signal, "SIGTERM") == 0)
    {
        set_diagnosis(
            crash,
            "The process received a termination request.",
            "Check process management and shutdown logs."
        );
    }

    else if (strcmp(crash->signal, "SIGKILL") == 0)
    {
        set_diagnosis(
            crash,
            "The process was forcibly terminated.",
            "Check system logs and possible out-of-memory events."
        );
    }

    else if (strcmp(crash->signal, "SIGINT") == 0)
    {
        set_diagnosis(
            crash,
            "The process received an interrupt signal.",
            "Check user interruption and signal handling."
        );
    }

    else
    {
        set_diagnosis(
            crash,
            "Unable to determine the probable cause.",
            "Inspect the stack trace and debugger output."
        );
    }
}