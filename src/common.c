// includes
#include "clash.h"

int array_size(char **args)
{
    int i = 0;
    while(args[i] != NULL)
    {
        i++;
    }

    return i;
}
