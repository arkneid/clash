// includes
#include "clash.h"

int handle_builtin(char **args)
{
    char *currentFolder;

    if (args[0] == NULL)
        return 1;

    // exit
    if (strcmp(args[0], "exit") == 0)
        exit(0);
    
    // cd
    if (strcmp(args[0], "cd") == 0)
    {
        if (args[1] == NULL)
        {
            currentFolder = getenv("HOME");
            if (chdir(currentFolder) != 0)
            {
                perror("cd");
                return 1;
            }
            return 0;
        }
        else
        {
            if (chdir(args[1]) != 0)
            {
                perror("cd");
                return 1;
            }
            return 0;
        }
    }
    return 2;
}
