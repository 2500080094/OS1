#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "token.h"
#include "lexer.h"
#include "parser.h"
#include "expand.h"
#include "builtin.h"
#include "executor.h"

#define INPUT_SIZE 1024
#define MAX_TOKENS 100

int main(void)
{
    char input[INPUT_SIZE];
    Token tokens[MAX_TOKENS];
    Pipeline pipeline;

    printf("====================================\n");
    printf("            Shellforge\n");
    printf("====================================\n");
    printf("A Unix Style Shell written in C\n");
    printf("====================================\n");

    while (1)
    {
        printf("shellforge$ ");
        fflush(stdout);

        /* Read command */
        if (fgets(input, sizeof(input), stdin) == NULL)
            break;

        /* Remove newline */
        input[strcspn(input, "\n")] = '\0';

        /* Empty command */
        if (strlen(input) == 0)
            continue;

        /* Exit */
        if (strcmp(input, "exit") == 0)
        {
            printf("Exiting...\n");
            break;
        }

        /* Tokenize */
        int count = tokenize(input, tokens);

        /* Expand environment variables */
        expand_tokens(tokens, count);

        /* Show tokens */
        printf("\n------------ TOKENS ------------\n");

        for (int i = 0; i < count; i++)
        {
            if (tokens[i].type == TOKEN_EOF)
            {
                printf("%d : %-12s %s\n",
                       i,
                       "END",
                       tokens[i].value);
                break;
            }

            printf("%d : %-12s %s\n",
                   i,
                   token_type_name(tokens[i].type),
                   tokens[i].value);
        }

        printf("--------------------------------\n");

        /* Parse tokens */
        parse_tokens(tokens, count, &pipeline);

        /* Show pipeline */
        print_pipeline(&pipeline);

        /* Execute commands */
        for (int i = 0; i < pipeline.command_count; i++)
        {
            int result = execute_command(&pipeline.commands[i]);

            if (result == 1)
            {
                printf("Exiting...\n");
                return 0;
            }
        }

        printf("\n");
    }

    return 0;
}
