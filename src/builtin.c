// includes
#include "clash.h"

int command_version(char **args)
{
    if (array_size(args) != 1)
    {
        perror("version");
        return 1;
    }
    else
    {
        printf("C Language Shell v1.0");
    }
    
    return 0;
}

int command_export(char **args)
{
    char *command;
    int i, j;
    int delimiter_found = 0;
    char variable[255];
    char value[255];

    if (array_size(args) != 2)
    {
        perror("export");
        return 1;
    }
    else
    {
        command = args[1];
        i = 0;
        j = 0;
        while(command[i] != '\0')
        {
            if (command[i] == '=')
            {
                delimiter_found = 1;
                variable[j] = '\0';
                j = 0;
                i++;
                continue;
            }
            
            if (delimiter_found == 0)
            {
                variable[j] = command[i];
                j++;
            }
            else
            {
                value[j] = command[i];
                j++;
            }

            i++;
        }
        value[j] = '\0';
        setenv(variable, value, 1);
    }

    return 0;
}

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

    // export
    if (strcmp(args[0], "export") == 0)
    {
        return command_export(args);
    }
    
    // version
    if (strcmp(args[0], "version") == 0)
    {
        return command_version(args);
    }

    return 2;
}
