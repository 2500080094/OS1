#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "expand.h"

void expand_tokens(Token tokens[], int count)
{
    for (int i = 0; i < count; i++)
    {
        if (tokens[i].type == TOKEN_EOF)
            break;

        char *value = tokens[i].value;

        /* Environment variable expansion */
        if (value[0] == '$')
        {
            char *env = getenv(value + 1);

            if (env != NULL)
            {
                strncpy(tokens[i].value,
                        env,
                        MAX_TOKEN_LENGTH - 1);

                tokens[i].value[MAX_TOKEN_LENGTH - 1] = '\0';
            }
        }
    }
}

