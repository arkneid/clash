// includes
#include<stdio.h>
#include<unistd.h>

#define MAX_INPUT_SIZE 1024

int main()
{
    int exit = 1;
    char input[MAX_INPUT_SIZE];
    char *args[256];
    int status;
    int i;
    int return_code = 0;

    do
    {
        prinf("clash> ");
        pid_t child = fork();
        fgets(input, sizeof[MAX_INPUT_SIZE], stdin);

        char *token = strtok(input, " ");
        i = 0;
        while(token != NULL)
        {
            args[i] = token;
            token = strtok(NULL, " ");
            i++;
        }
        args[i] = NULL; // Last element must be NULL for execvp

        if (child == 0)
        {
            return_code = execvp(args[0], args + 1);
            if (return_code == -1)
            {
                perror("Command execution went wrong!!!!");
            }
        }
        
        printf("%s\n", command);
        if (strcmp(command, "exit") == 0)
        {
            exit = 0;
        }
    } while (exit == 1);
    return 0;
}