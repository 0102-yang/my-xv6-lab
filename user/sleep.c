//
// Created by vscode on 4/13/26.
//
#include "user/user.h"

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(2, "sleep: missing operand\nTry 'sleep --help' for more information.\n");
        exit(1);
    }

    pause(atoi(argv[1]));
}
