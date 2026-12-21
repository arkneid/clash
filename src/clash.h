#ifndef CLASH_H
#define CLASH_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <dlfcn.h>
#include <dirent.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 1024
extern const char *PROMPT;

int handle_builtin(char **args);
int array_size(char **args);
int handle_plugins();
char *expand_vars(const char *word, int last_status);
void free_args(char **args);

#endif // CLASH_H

