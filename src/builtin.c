#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "builtin.h"

/* Count arguments in argv */
static int count_arguments(const Command *cmd)
{
    int count = 0;

    while (cmd->argv[count] != NULL)
        count++;

    return count;
}

/* Built-in: cd */
static int builtin_cd(Command *cmd)
{
    int argc = count_arguments(cmd);

    if (argc == 1)
    {
        const char *home = getenv("HOME");

        if (home == NULL)
        {
            fprintf(stderr, "cd: HOME not set\n");
            return -1;
        }

        if (chdir(home) != 0)
        {
            perror("cd");
            return -1;
        }
    }
    else if (argc == 2)
    {
        if (chdir(cmd->argv[1]) != 0)
        {
            perror("cd");
            return -1;
        }
    }
    else
    {
        fprintf(stderr, "cd: too many arguments\n");
        return -1;
    }

    return 0;
}

/* Built-in: pwd */
static int builtin_pwd(Command *cmd)
{
    int argc = count_arguments(cmd);

    if (argc > 1)
    {
        fprintf(stderr, "pwd: too many arguments\n");
        return -1;
    }

    char current_directory[4096];

    if (getcwd(current_directory, sizeof(current_directory)) == NULL)
    {
        perror("pwd");
        return -1;
    }

    printf("%s\n", current_directory);

    return 0;
}

/* Built-in: echo */
static int builtin_echo(Command *cmd)
{
    int argc = count_arguments(cmd);

    for (int i = 1; i < argc; i++)
    {
        printf("%s", cmd->argv[i]);

        if (i < argc - 1)
            printf(" ");
    }

    printf("\n");

    return 0;
}

/* Built-in: exit */
static int builtin_exit(Command *cmd)
{
    int argc = count_arguments(cmd);

    if (argc > 1)
    {
        fprintf(stderr, "exit: too many arguments\n");
        return -1;
    }

    return 1;
}

/* Check whether command is built-in */
int is_builtin(const Command *cmd)
{
    if (cmd == NULL || cmd->argv[0] == NULL)
        return 0;

    if (strcmp(cmd->argv[0], "cd") == 0)
        return 1;

    if (strcmp(cmd->argv[0], "pwd") == 0)
        return 1;

    if (strcmp(cmd->argv[0], "echo") == 0)
        return 1;

    if (strcmp(cmd->argv[0], "exit") == 0)
        return 1;

    return 0;
}

/* Execute built-in */
int execute_builtin(Command *cmd)
{
    if (cmd == NULL || cmd->argv[0] == NULL)
        return -1;

    if (strcmp(cmd->argv[0], "cd") == 0)
        return builtin_cd(cmd);

    if (strcmp(cmd->argv[0], "pwd") == 0)
        return builtin_pwd(cmd);

    if (strcmp(cmd->argv[0], "echo") == 0)
        return builtin_echo(cmd);

    if (strcmp(cmd->argv[0], "exit") == 0)
        return builtin_exit(cmd);

    return -1;
}
