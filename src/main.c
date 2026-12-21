// includes
#include "clash.h"

const char *PROMPT;

int main()
{
    size_t bufferSize = 0;
    char *input = NULL;
    char *args[MAX_INPUT_SIZE];
    int i;
    int status;
    int return_code = 0;
    int last_status = 0; // used for $?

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
            // replace the vars before running the command
            args[i] = expand_vars(token, last_status);
            token = strtok(NULL, " ");
            i++;
        }
        args[i] = NULL; // Last element must be NULL for execvp

        // Check builtIns
        // 2 means it's not a builtin
        int builtin_result = handle_builtin(args);
        if (builtin_result != 2)
        {
            last_status = builtin_result;
            free_args(args);
            continue;
        }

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
        {
            wait(&status);
            // save the exit code of the program
            if (WIFEXITED(status))
                last_status = WEXITSTATUS(status);
        }
        else
        {
            perror("fork");
        }

        free_args(args);
    }

    return 0;
}
