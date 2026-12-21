// includes
#include "clash.h"

int array_size(char **args)
{
    int i = 0;
    while(args[i] != NULL)
    {
        i++;
    }

    return i;
}

// add n chars of s to the end of out, grows the buffer if needed
static void append(char **out, size_t *len, size_t *cap, const char *s, size_t n)
{
    // +1 for the '\0'
    while (*len + n + 1 > *cap)
    {
        *cap *= 2;
        *out = realloc(*out, *cap);
    }
    memcpy(*out + *len, s, n);
    *len += n;
}

// replaces $NAME, ${NAME} and $? with their values
// returns a new string, needs to be freed
char *expand_vars(const char *word, int last_status)
{
    size_t cap = strlen(word) + 1;
    size_t len = 0;
    char *out = malloc(cap);
    const char *p = word;

    while (*p != '\0')
    {
        // normal char, just copy it
        if (*p != '$')
        {
            append(&out, &len, &cap, p, 1);
            p++;
            continue;
        }

        // skip the '$'
        p++;

        // $? -> exit code of the last command
        if (*p == '?')
        {
            char status_buf[12];
            snprintf(status_buf, sizeof(status_buf), "%d", last_status);
            append(&out, &len, &cap, status_buf, strlen(status_buf));
            p++;
        }
        // ${NAME}
        else if (*p == '{')
        {
            const char *end = strchr(p, '}');
            // no closing '}', keep it as text
            if (end == NULL)
            {
                append(&out, &len, &cap, "$", 1);
                continue;
            }

            // the name is between '{' and '}'
            char name[256];
            size_t n = (size_t)(end - (p + 1));
            if (n >= sizeof(name))
                n = sizeof(name) - 1;
            memcpy(name, p + 1, n);
            name[n] = '\0';

            // unset vars become empty
            char *value = getenv(name);
            if (value != NULL)
                append(&out, &len, &cap, value, strlen(value));

            p = end + 1;
        }
        // $NAME
        else if (isalpha((unsigned char)*p) || *p == '_')
        {
            char name[256];
            size_t n = 0;

            // read the name until a char that can't be in it
            while ((isalnum((unsigned char)*p) || *p == '_') && n < sizeof(name) - 1)
                name[n++] = *p++;
            name[n] = '\0';

            // unset vars become empty
            char *value = getenv(name);
            if (value != NULL)
                append(&out, &len, &cap, value, strlen(value));
        }
        // '$' alone, keep it
        else
        {
            append(&out, &len, &cap, "$", 1);
        }
    }

    out[len] = '\0';
    return out;
}

// free the words made by expand_vars
void free_args(char **args)
{
    for (int k = 0; args[k] != NULL; k++)
        free(args[k]);
}
