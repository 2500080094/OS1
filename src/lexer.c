#include <string.h>
#include <ctype.h>

#include "lexer.h"
#include "token.h"

int tokenize(const char *input, Token tokens[])
{
    int i = 0;
    int count = 0;

    while (input[i] != '\0' && count < MAX_TOKENS - 1)
    {
        /* Skip spaces */
        if (isspace((unsigned char)input[i]))
        {
            i++;
            continue;
        }

        /* Pipe */
        if (input[i] == '|')
        {
            tokens[count].type = TOKEN_PIPE;
            strcpy(tokens[count].value, "|");
            count++;
            i++;
            continue;
        }

        /* Input redirection */
        if (input[i] == '<')
        {
            tokens[count].type = TOKEN_REDIRECT_IN;
            strcpy(tokens[count].value, "<");
            count++;
            i++;
            continue;
        }

        /* Output redirection */
        if (input[i] == '>')
        {
            if (input[i + 1] == '>')
            {
                tokens[count].type = TOKEN_REDIRECT_APPEND;
                strcpy(tokens[count].value, ">>");
                i += 2;
            }
            else
            {
                tokens[count].type = TOKEN_REDIRECT_OUT;
                strcpy(tokens[count].value, ">");
                i++;
            }

            count++;
            continue;
        }

        /* Semicolon */
        if (input[i] == ';')
        {
            tokens[count].type = TOKEN_SEMICOLON;
            strcpy(tokens[count].value, ";");
            count++;
            i++;
            continue;
        }

        /* Quoted string */
        if (input[i] == '"' || input[i] == '\'')
        {
            char quote = input[i];
            int j = 0;

            i++;

            while (input[i] != '\0' &&
                   input[i] != quote &&
                   j < MAX_TOKEN_LENGTH - 1)
            {
                tokens[count].value[j++] = input[i++];
            }

            tokens[count].value[j] = '\0';

            if (input[i] == quote)
                i++;

            tokens[count].type = TOKEN_STRING;
            count++;
            continue;
        }

        /*
         * Everything else separated by whitespace is a WORD.
         * This means "-l" stays together as one WORD.
         */
        {
            int j = 0;

            while (input[i] != '\0' &&
                   !isspace((unsigned char)input[i]) &&
                   input[i] != '|' &&
                   input[i] != '<' &&
                   input[i] != '>' &&
                   input[i] != ';' &&
                   input[i] != '"' &&
                   input[i] != '\'' &&
                   j < MAX_TOKEN_LENGTH - 1)
            {
                tokens[count].value[j++] = input[i++];
            }

            tokens[count].value[j] = '\0';
            tokens[count].type = TOKEN_WORD;
            count++;
        }
    }

    tokens[count].type = TOKEN_EOF;
    strcpy(tokens[count].value, "END");
    count++;

    return count;
}
