#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include "signal_analyzer.h"
#include "aho_corasick.h"

typedef struct {
    const char *key;
    const char *cause;
    const char *recommendation;
} DiagnosisRule;

static const DiagnosisRule phrase_rules[] = {
    {
        "double free",
        "Memory may have been freed twice.",
        "Review memory ownership and free each allocation once."
    },
    {
        "use after free",
        "Access to previously released memory.",
        "Check pointer lifetimes and use AddressSanitizer."
    },
    {
        "use-after-free",
        "Access to previously released memory.",
        "Check pointer lifetimes and use AddressSanitizer."
    },
    {
        "heap buffer overflow",
        "Access outside allocated heap memory.",
        "Check allocation sizes and array boundaries."
    },
    {
        "heap-buffer-overflow",
        "Access outside allocated heap memory.",
        "Check allocation sizes and array boundaries."
    },
    {
        "stack overflow",
        "Stack space may have been exhausted.",
        "Check recursion depth and large local variables."
    },
    {
        "stack-overflow",
        "Stack space may have been exhausted.",
        "Check recursion depth and large local variables."
    },
    {
        "null pointer",
        "Possible null pointer dereference.",
        "Validate pointers before accessing memory."
    },
    {
        "out of memory",
        "The application may have exhausted available memory.",
        "Check memory allocations and investigate memory leaks."
    }
};

static const DiagnosisRule signal_rules[] = {
    {
        "SIGSEGV",
        "Possible invalid memory access.",
        "Check pointers, array boundaries, and memory lifetime."
    },
    {
        "SIGFPE",
        "Possible division by zero or arithmetic exception.",
        "Validate operands and check arithmetic operations."
    },
    {
        "SIGABRT",
        "Abnormal termination or failed assertion.",
        "Check assertions, abort calls, and memory corruption."
    },
    {
        "SIGBUS",
        "Possible invalid memory mapping or alignment.",
        "Check memory alignment and mapped file boundaries."
    },
    {
        "SIGILL",
        "An illegal CPU instruction may have been executed.",
        "Check executable compatibility and corrupted code."
    },
    {
        "SIGTERM",
        "The process received a termination request.",
        "Check process management and shutdown logs."
    },
    {
        "SIGKILL",
        "The process was forcibly terminated.",
        "Check system logs and possible out-of-memory events."
    },
    {
        "SIGINT",
        "The process received an interrupt signal.",
        "Check user interruption and signal handling."
    }
};

#define PHRASE_COUNT \
    (sizeof(phrase_rules) / sizeof(phrase_rules[0]))

#define SIGNAL_COUNT \
    (sizeof(signal_rules) / sizeof(signal_rules[0]))

static AhoCorasick automaton;

static pthread_once_t init_once =
    PTHREAD_ONCE_INIT;

static int automaton_ready = 0;

static void initialize_automaton(void)
{
    const char *patterns[PHRASE_COUNT];

    for (size_t i = 0; i < PHRASE_COUNT; i++)
    {
        patterns[i] = phrase_rules[i].key;
    }

    if (aho_build(
            &automaton,
            patterns,
            PHRASE_COUNT) == 0)
    {
        automaton_ready = 1;
    }
}


static void set_diagnosis(
    CrashReport *crash,
    const char *cause,
    const char *recommendation
)
{
    snprintf(
        crash->probable_cause,
        sizeof(crash->probable_cause),
        "%s",
        cause
    );

    snprintf(
        crash->recommendation,
        sizeof(crash->recommendation),
        "%s",
        recommendation
    );
}

void analyze_signal(CrashReport *crash)
{
    if (crash == NULL)
        return;

    if (pthread_once(
            &init_once,
            initialize_automaton) == 0 &&
        automaton_ready)
    {
        uint64_t matches = aho_search(
            &automaton,
            crash->error_type
        );

        matches |= aho_search(
            &automaton,
            crash->error_message
        );

        for (size_t i = 0; i < PHRASE_COUNT; i++)
        {
            if (matches & (UINT64_C(1) << i))
            {
                set_diagnosis(
                    crash,
                    phrase_rules[i].cause,
                    phrase_rules[i].recommendation
                );

                return;
            }
        }
    }
    else
    {
        fprintf(stderr,
                "Warning: Phrase matching unavailable.\n");
    }

    for (size_t i = 0; i < SIGNAL_COUNT; i++)
    {
        if (strcmp(
                crash->signal,
                signal_rules[i].key) == 0)
        {
            set_diagnosis(
                crash,
                signal_rules[i].cause,
                signal_rules[i].recommendation
            );

            return;
        }
    }

    set_diagnosis(
        crash,
        "Unable to determine the probable cause.",
        "Inspect the stack trace and debugger output."
    );
}
