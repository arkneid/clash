#include "clash.h"

char **get_files()
{
    char **files = NULL;
    int i = 0;
    struct dirent *entry;
    struct dirent *count_entry;
    DIR *dir = opendir("/opt/clash/plugins");
    int count = 0;

    if (dir == NULL)
    {
        perror("opendir");
        return NULL;
    }

    // First pass: count entries
    while ((count_entry = readdir(dir)) != NULL)
    {
        count++;
    }

    rewinddir(dir);

    files = malloc((count + 1) * sizeof(char *));
    if (!files)
    {
        perror("malloc");
        closedir(dir);
        return NULL;
    }

    while ((entry = readdir(dir)) != NULL)
    {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;
        files[i] = strdup(entry->d_name);
        i++;
    }
    files[i] = NULL;

    return files;
}

int handle_plugins()
{
    void *handle;
    void (*ignite_plugin)();
    char *error;
    char **files;
    int i = 0;
    char path[256];

    // Load the shared library at runtime
    files = get_files();
    if (files == NULL) {
        fprintf(stderr, "No files found.\n");
        return 1;
    }

    while (files[i] != NULL)
    {
        snprintf(path, sizeof(path), "/opt/clash/plugins/%s", files[i]);
        handle = dlopen(path, RTLD_LAZY);
        if (!handle) {
            fprintf(stderr, "Error: %s\n", dlerror());
            return 1;
        }

        // Clear any existing errors
        dlerror();

        // Get the symbol (function pointer)
        *(void **)(&ignite_plugin) = dlsym(handle, "ignite_plugin");

        if ((error = dlerror()) != NULL)  {
            fprintf(stderr, "Error: %s\n", error);
            dlclose(handle);
            return 1;
        }

        // Call the plugin function
        ignite_plugin();

        // Close the library
        dlclose(handle);

        i++;
    }

    return 0;
}
