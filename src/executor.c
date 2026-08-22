#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#include "executor.h"
#include "builtin.h"

int execute_command(Command *cmd)
{
    if (cmd == NULL || cmd->argv[0] == NULL)
        return -1;

    /* Handle built-in commands */
    if (is_builtin(cmd))
        return execute_builtin(cmd);

    pid_t pid = fork();

    if (pid < 0)
    {
        perror("fork");
        return -1;
    }

    if (pid == 0)
    {
        char *args[MAX_ARGS + 1];

        int i = 0;

        while (cmd->argv[i] != NULL && i < MAX_ARGS)
        {
            args[i] = cmd->argv[i];
            i++;
        }

        args[i] = NULL;

        execvp(args[0], args);

        perror("Shellforge");
        exit(EXIT_FAILURE);
    }

    int status;

    if (waitpid(pid, &status, 0) == -1)
    {
        perror("waitpid");
        return -1;
    }

    if (WIFEXITED(status))
        return WEXITSTATUS(status);

    if (WIFSIGNALED(status))
    {
        fprintf(stderr,
                "Process terminated by signal %d\n",
                WTERMSIG(status));

        return -1;
    }

    return 0;
}
