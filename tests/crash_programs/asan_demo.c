#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]){
    
    if (argc != 2)
        return 2;

    char *p = malloc(8);

    if (p == NULL)
        return 1;

    if (strcmp(argv[1], "overflow") == 0)
    {
        volatile int index = 8;

        p[index] = 'A';

        free(p);
    }
    else if (strcmp(argv[1], "use_after_free") == 0)
    {
        free(p);

        ((volatile char *)p)[0] = 'A';
    }
    else if (strcmp(argv[1], "double_free") == 0)
    {
        free(p);
        free(p);
    }
    else
    {
        free(p);
        return 2;
    }

    return 0;
}