//
// Created by vscode on 4/13/26.
//
#include "user/user.h"
#include "kernel/fcntl.h"

int is_delimeter(const char c)
{
    const char *delimeter = " -\r\t\n./,";
    return strchr(delimeter, c) != 0;
}

void print_multiple_of_5_or_6(const char *token)
{
    while (*token == '0')
    {
        token++;
    }
    const int num = atoi(token);
    if (num % 5 == 0 || num % 6 == 0)
    {
        printf("%s\n", token);
    }
}

int main(const int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("Usage: sixfive <filename>...\n");
        exit(1);
    }

    char c;
    char token[64] = {0};
    int token_index = 0;

    for (int i = 1; i < argc; i++)
    {
        const char *filename = argv[i];
        const int file = open(filename, O_RDONLY);
        if (file < 0)
        {
            printf("Error: cannot open file %s\n", filename);
            exit(1);
        }

        while (1)
        {
            const int n = read(file, &c, 1);
            const int is_end = (n == 0) || is_delimeter(c);

            if (is_end)
            {
                token[token_index] = '\0';
                print_multiple_of_5_or_6(token);
                token_index = 0;
            }
            else
            {
                token[token_index++] = c;
            }

            if (n == 0)
            {
                break;
            }
        }

        close(file);
    }
}
