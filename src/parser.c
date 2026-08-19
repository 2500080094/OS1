#include <stdio.h>
#include <string.h>
#include "parser.h"

/* =========================
   INITIALIZE PIPELINE
   ========================= */

void init_pipeline(Pipeline *pipeline)
{
    pipeline->command_count = 0;

    for (int i = 0; i < MAX_COMMANDS; i++)
    {
        pipeline->commands[i].input_file = NULL;
        pipeline->commands[i].output_file = NULL;
        pipeline->commands[i].append = 0;
        pipeline->commands[i].background = 0;

        for (int j = 0; j < MAX_ARGS; j++)
        {
            pipeline->commands[i].argv[j] = NULL;
        }
    }
}


/* =========================
   PARSE TOKENS
   ========================= */

int parse_tokens(Token tokens[], int count, Pipeline *pipeline)
{
    init_pipeline(pipeline);

    int command = 0;
    int arg = 0;

    pipeline->command_count = 1;

    for (int i = 0; i < count; i++)
    {
        /* END token */
        if (tokens[i].type == TOKEN_EOF)
        {
            break;
        }

        /* Pipe */
        if (strcmp(tokens[i].value, "|") == 0)
        {
            command++;

            if (command >= MAX_COMMANDS)
                break;

            arg = 0;
            pipeline->command_count++;
            continue;
        }

        /* Input redirection */
        if (strcmp(tokens[i].value, "<") == 0)
        {
            if (i + 1 < count)
            {
                i++;
                pipeline->commands[command].input_file =
                    tokens[i].value;
            }

            continue;
        }

        /* Output redirection */
        if (strcmp(tokens[i].value, ">") == 0)
        {
            if (i + 1 < count)
            {
                i++;
                pipeline->commands[command].output_file =
                    tokens[i].value;

                pipeline->commands[command].append = 0;
            }

            continue;
        }

        /* Append redirection */
        if (strcmp(tokens[i].value, ">>") == 0)
        {
            if (i + 1 < count)
            {
                i++;
                pipeline->commands[command].output_file =
                    tokens[i].value;

                pipeline->commands[command].append = 1;
            }

            continue;
        }

        /* Background */
        if (strcmp(tokens[i].value, "&") == 0)
        {
            pipeline->commands[command].background = 1;
            continue;
        }

        /* Normal argument */
        if (arg < MAX_ARGS - 1)
        {
            pipeline->commands[command].argv[arg] =
                tokens[i].value;

            arg++;
        }
    }

    return 0;
}


/* =========================
   PRINT PIPELINE
   ========================= */

void print_pipeline(Pipeline *pipeline)
{
    printf("\n========== PIPELINE ==========\n");

    for (int i = 0; i < pipeline->command_count; i++)
    {
        Command *cmd = &pipeline->commands[i];

        printf("\nCommand %d\n", i + 1);
        printf("------------------------------\n");

        printf("Arguments\n");

        for (int j = 0; cmd->argv[j] != NULL; j++)
        {
            printf("argv[%d] = %s\n",
                   j,
                   cmd->argv[j]);
        }

        if (cmd->input_file != NULL)
            printf("Input      : %s\n", cmd->input_file);
        else
            printf("Input      : None\n");

        if (cmd->output_file != NULL)
            printf("Output     : %s\n", cmd->output_file);
        else
            printf("Output     : None\n");

        printf("Append     : %s\n",
               cmd->append ? "Yes" : "No");

        printf("Background : %s\n",
               cmd->background ? "Yes" : "No");

        printf("==============================\n");
    }
}
