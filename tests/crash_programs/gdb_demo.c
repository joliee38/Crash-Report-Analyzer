#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <string.h>

void segmentation_fault(void)
{
    raise(SIGSEGV);
}

void arithmetic_exception(void)
{
    raise(SIGFPE);
}

void abnormal_termination(void)
{
    abort();
}

int main(int argc, char *argv[])
{
    if (argc != 2)
        return 1;

    if (strcmp(argv[1], "segv") == 0)
        segmentation_fault();

    else if (strcmp(argv[1], "fpe") == 0)
        arithmetic_exception();

    else if (strcmp(argv[1], "abort") == 0)
        abnormal_termination();

    else
        return 1;

    return 0;
}