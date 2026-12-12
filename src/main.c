// includes
#include "clash.h"

const char *PROMPT;

int main()
{
    size_t bufferSize = 1024;
    char *input;
    char *args[MAX_INPUT_SIZE];
    int i;
    int status;
    int return_code = 0;

    while (1)
    {
        handle_plugins();
	if (getenv("PS1") == NULL)
	{
	    PROMPT = "clash --> ";
	}
        printf("%s", PROMPT);
        fflush(stdout);
        getline(&input, &bufferSize, stdin);

        // remove trailing newline
        input[strcspn(input, "\n")] = '\0';

        char *token = strtok(input, " ");
        i = 0;
        while(token != NULL)
        {
            args[i] = token;
            token = strtok(NULL, " ");
            i++;
        }
        args[i] = NULL; // Last element must be NULL for execvp

        // Check builtIns
        if (handle_builtin(args) == 0)
            continue;
        else if (handle_builtin(args) == 1)
            continue;

        int child = fork();
        if (child == 0)
        {
            return_code = execvp(args[0], args);
            if (return_code == -1)
            {
                perror("");
                exit(EXIT_FAILURE);
            }
        }
        else if (child > 0)
            wait(&status);
        else
        {
            perror("fork");
        }
    }

    return 0;
}
