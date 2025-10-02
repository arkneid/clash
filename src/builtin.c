// includes
#include "clash.h"

int command_cd(char **args)
{
    char *currentFolder;
    char *cannonicalPath;
    char *oldCannonicalPath;

    if (args[1] == NULL)
    {
        currentFolder = getenv("HOME");
        setenv("OLDPWD", getenv("PWD"), 1);
        if (chdir(currentFolder) != 0)
        {
            perror("cd");
            return 1;
        }

        setenv("PWD", currentFolder, 1);
        return 0;
    }
    else
    {
        if (strcmp(args[1], "-") == 0)
        {
            char *oldPWD;

            if (chdir(getenv("OLDPWD")) != 0)
            {
                perror("cd");
                return 1;
            }
            oldPWD = getenv("OLDPWD");
            setenv("OLDPWD", getenv("PWD"), 1);
            setenv("PWD", oldPWD, 1);
        }
        else
        {
            oldCannonicalPath = realpath(getenv("PWD"), NULL);
            if (oldCannonicalPath == NULL)
            {
                perror("realpath");
                return 1;
            }
            setenv("OLDPWD", oldCannonicalPath, 1);
            free(oldCannonicalPath);
        
            cannonicalPath = realpath(args[1], NULL);
            if (cannonicalPath == NULL)
            {
                perror("realpath");
                return 1;
            }

            if (chdir(args[1]) != 0)
            {
                perror("cd");
                return 1;
            }
        
            setenv("PWD", cannonicalPath, 1);
            free(cannonicalPath);
        }
        return 0;
    }
}

int handle_builtin(char **args)
{
    if (args[0] == NULL)
        return 1;

    // exit
    if (strcmp(args[0], "exit") == 0)
        exit(0);
    
    // cd
    if (strcmp(args[0], "cd") == 0)
    {
        return command_cd(args);
    }
    return 2;
}
