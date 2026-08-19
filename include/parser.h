#ifndef PARSER_H
#define PARSER_H

#include "token.h"

#define MAX_ARGS 50
#define MAX_COMMANDS 20

typedef struct
{
    char *argv[MAX_ARGS];

    char *input_file;
    char *output_file;

    int append;
    int background;

} Command;


typedef struct
{
    Command commands[MAX_COMMANDS];

    int command_count;

} Pipeline;


void init_pipeline(Pipeline *pipeline);

int parse_tokens(Token tokens[], int count, Pipeline *pipeline);

void print_pipeline(Pipeline *pipeline);

#endif
