// includes
#include "clash.h"

int command_unset(char **args)
{
    if (array_size(args) != 2)
    {
        perror("unset");
        return 1;
    }
    unsetenv(args[1]);
    return 0;

}

int command_version(char **args)
{
    if (array_size(args) != 1)
    {
        perror("version");
        return 1;
    }
    else
    {
        printf("C Language Shell %s\n", VERSION);
    }
    
    return 0;
}

int command_export(char **args)
{
    char *separator = NULL;
    char *name = NULL;
    char *value = NULL;
    size_t size = 0;
    size_t i = 1;
    size_t j = 0;
    size_t length = 0;
    char *stringToCheck = NULL;

    for (size_t k = 1; args[k] != NULL; k++)
        length += strlen(args[k]) + 1;

    stringToCheck = malloc(sizeof(char) * length);

    if (args[1] == NULL)
    {
        fprintf(stderr, "Usage: export NAME=VALUE\n");
	return 1;
    }

    while (args[size] != NULL)
	    size++;

    while (i < size)
    {
	size_t z = 0;
	while (args[i][z] != '\0')
	{
	    stringToCheck[j] = args[i][z];
	    j++;
	    z++;
	}
	if (i + 1 < size)
	{
	    stringToCheck[j] = ' ';
	    j++;
	}
        i++;
    }
   
    stringToCheck[j] = '\0';
    separator = strchr(stringToCheck, '=');

    if (separator == NULL)
    {
	fprintf(stderr, "export: Invalid format\n");
	free(stringToCheck);
        return 1;
    }

    *separator = '\0';
    name = stringToCheck;
    value = separator + 1;

    if (setenv(name, value, 1) == -1)
    {
	perror("export");
	free(stringToCheck);
        return 1;
    }

    free(stringToCheck);
    return 0;
}

// checks if the word looks like NAME=value
static int is_assignment(const char *word)
{
    // name must start with a letter or '_'
    if (!isalpha((unsigned char)word[0]) && word[0] != '_')
        return 0;

    for (int k = 1; word[k] != '\0'; k++)
    {
        if (word[k] == '=')
            return 1;
        // invalid char in the name
        if (!isalnum((unsigned char)word[k]) && word[k] != '_')
            return 0;
    }
    // no '=' found
    return 0;
}

// NAME=value works the same as export NAME=value
int command_assign(char **args)
{
    char *export_args[MAX_INPUT_SIZE + 1];
    int k;

    // put "export" in front of the args
    export_args[0] = "export";
    for (k = 0; args[k] != NULL; k++)
        export_args[k + 1] = args[k];
    export_args[k + 1] = NULL;

    return command_export(export_args);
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
        if (chdir(currentFolder) == -1)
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

            if (chdir(getenv("OLDPWD")) == -1)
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

            if (chdir(args[1]) == -1)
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

    // unset
    if (strcmp(args[0], "unset") == 0)
    {
	return command_unset(args);
    }

    // NAME=value
    if (is_assignment(args[0]))
    {
        return command_assign(args);
    }

    return 2;
}
