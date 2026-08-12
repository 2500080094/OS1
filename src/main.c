#include <stdio.h>
#include <string.h>

int main(void)
{
    char input[200];

    printf("====================================\n");
    printf("            Shellforge\n");
    printf("====================================\n");
    printf("A Unix Style Shell written in C\n");
    printf("====================================\n");

    while (1)
    {
        printf("shellforge$ ");

        if (fgets(input, sizeof(input), stdin) == NULL)
            break;

        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "exit") == 0)
            break;

        printf("\n------------ TOKENS ------------\n");

        int count = 0;
        char *word = strtok(input, " ");

        while (word != NULL)
        {
            printf("%d : WORD        %s\n", count, word);
            count++;
            word = strtok(NULL, " ");
        }

        printf("%d : END\n", count);
        printf("--------------------------------\n");
    }

    return 0;
}
