
#include <stdio.h>
#include <string.h>

#define MAX_INPUT_LENGTH 200
#define MAX_TOKEN_LENGTH 100
#define MAX_TOKENS 50
#define MAX_HISTORY 100

/* =========================
   TOKEN TYPES
   ========================= */

typedef enum
{
    TOKEN_WORD,
    TOKEN_EOF
} TokenType;


/* =========================
   TOKEN STRUCTURE
   ========================= */

typedef struct
{
    TokenType type;
    char value[MAX_TOKEN_LENGTH];
} Token;


/* =========================
   HISTORY
   ========================= */

char history[MAX_HISTORY][MAX_INPUT_LENGTH];
int history_count = 0;


/* =========================
   TOKEN TYPE NAME
   ========================= */

const char *token_type_name(TokenType type)
{
    switch (type)
    {
        case TOKEN_WORD:
            return "WORD";

        case TOKEN_EOF:
            return "END";

        default:
            return "UNKNOWN";
    }
}


/* =========================
   ADD HISTORY
   ========================= */

void add_history(const char *input)
{
    if (history_count < MAX_HISTORY)
    {
        strcpy(history[history_count], input);
        history_count++;
    }
}


/* =========================
   SHOW HISTORY
   ========================= */

void show_history()
{
    printf("\n------------ HISTORY ------------\n");

    for (int i = 0; i < history_count; i++)
    {
        printf("%d : %s\n", i, history[i]);
    }

    printf("---------------------------------\n\n");
}


/* =========================
   TOKENIZE
   ========================= */

int tokenize(char *input, Token tokens[])
{
    int count = 0;
    int i = 0;

    while (input[i] != '\0')
    {
        /* Skip spaces */
        while (input[i] == ' ' || input[i] == '\t')
        {
            i++;
        }

        if (input[i] == '\0')
            break;

        /* Store word */
        int j = 0;

        while (input[i] != '\0' &&
               input[i] != ' ' &&
               input[i] != '\t')
        {
            if (j < MAX_TOKEN_LENGTH - 1)
            {
                tokens[count].value[j] = input[i];
                j++;
            }

            i++;
        }

        tokens[count].value[j] = '\0';
        tokens[count].type = TOKEN_WORD;

        count++;

        if (count >= MAX_TOKENS - 1)
            break;
    }

    /* Add END token */
    tokens[count].type = TOKEN_EOF;
    strcpy(tokens[count].value, "END");
    count++;

    return count;
}


/* =========================
   MAIN
   ========================= */

int main()
{
    char input[MAX_INPUT_LENGTH];
    Token tokens[MAX_TOKENS];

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

        /* EXIT */
        if (strcmp(input, "exit") == 0)
        {
            printf("Exiting...\n");
            break;
        }

        /* HISTORY */
        if (strcmp(input, "history") == 0)
        {
            show_history();
            continue;
        }

        /* Save command */
        add_history(input);

        /* TOKENIZATION */
        int count = tokenize(input, tokens);

        printf("\n------------ TOKENS ------------\n");

        for (int i = 0; i < count; i++)
        {
            printf("%d : %-12s %s\n",
                   i,
                   token_type_name(tokens[i].type),
                   tokens[i].value);

            if (tokens[i].type == TOKEN_EOF)
                break;
        }

        printf("--------------------------------\n");
    }

    return 0;
}
