#ifndef PARSER_H
#define PARSER_H

#include "crash.h"

int parse_crash_report(
    const char *content,
    CrashReport *crash
);


#endif

