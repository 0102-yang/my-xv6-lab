//
// Created by vscode on 4/13/26.
//
#include "user/user.h"
#include "kernel/param.h"
#include "kernel/stat.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"

char path_buf[128];

char *get_current_path()
{
    char *p;
    for (p = path_buf + strlen(path_buf); p >= path_buf && *p != '/'; p--)
        ;
    if (p < path_buf)
        p = path_buf;
    else
        p++;

    return p;
}

void back()
{
    char *p;
    for (p = path_buf + strlen(path_buf); p >= path_buf && *p != '/'; p--)
        ;
    if (p >= path_buf)
        *p =  '\0';
}

void run_command(const int argc, char *argv[])
{
    const int pid = fork();
    if (pid < 0)
    {
        printf("find: fork failed\n");
    }
    else if (pid == 0)
    {
        // Child process.
        char *new_argv[MAXARG];
        for (int i = 0; i < argc; i++)
            new_argv[i] = argv[i];

        new_argv[argc] = path_buf;
        new_argv[argc + 1] = 0;
        exec(new_argv[0], new_argv);
        exit(1);
    }
    else
    {
        // Parent process.
        wait(0);
    }
}

void find(const char *file_to_find, const int exec_argc, char *exec_argv[])
{
    int fd;
    if ((fd = open(path_buf, O_RDONLY)) < 0)
    {
        printf("find: cannot open %s\n", path_buf);
        return;
    }

    struct stat st;
    fstat(fd, &st);
    switch (st.type)
    {
    case T_DEVICE:
    case T_FILE:
        if (strcmp(get_current_path(), file_to_find) == 0)
        {
            if (exec_argv == 0)
                printf("%s\n", path_buf);
            else
                run_command(exec_argc, exec_argv);
        }
        break;
    case T_DIR:
        struct dirent de;
        while (read(fd, &de, sizeof(de)) == sizeof(de))
        {
            if (de.inum == 0 || strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0)
                continue;

            char *p = path_buf + strlen(path_buf);
            *p++ = '/';
            strcpy(p, de.name);
            find(file_to_find, exec_argc, exec_argv);
        }
        break;
    default:
        printf("find: Unknown file type");
        break;
    }

    back();
    close(fd);
}

int main(const int argc, char *argv[])
{
    if (argc < 3)
    {
        printf("Usage: find <path> <filename>\n");
        exit(1);
    }

    strcpy(path_buf, argv[1]);
    const char *filename = argv[2];
    if (argc > 3)
    {
        const char *exec_flag = argv[3];
        if (strcmp(exec_flag, "-exec") != 0)
        {
            printf("Usage: find <path> <filename> [-exec <command>]\n");
            exit(1);
        }
        find(filename, argc - 4, argv + 4);
    }
    else
    {
        find(filename, 0, 0);
    }
    return 0;
}
