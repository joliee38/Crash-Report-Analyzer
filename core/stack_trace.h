#ifndef STACK_TRACE_H
#define STACK_TRACE_H

#include "crash.h"

int parse_stack_trace(
    const char *content,
    CrashReport *crash
);

void print_stack_trace(const CrashReport *crash);

#endif