#ifndef CLASH_H
#define CLASH_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <dlfcn.h>
#include <dirent.h>

#define MAX_INPUT_SIZE 1024
#define PROMPT "clash --> "

int handle_builtin(char **args);
int array_size(char **args);
int handle_plugins();

#endif // CLASH_H

