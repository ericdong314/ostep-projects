#define _GNU_SOURCE
#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include "parse.h"

static void print_error(void) {
    char msg[30] = "An error has occurred\n";
    write(STDERR_FILENO, msg, strlen(msg));
}

/* Returns 1 if cmd was a built-in (and handled), 0 otherwise. */
static int run_builtin(command_t *cmd) {
    if (strcmp(cmd->argv[0], "exit") == 0) {
        if (cmd->argc != 1)
            print_error();            /* exit takes no arguments */
        else
            exit(0);
        return 1;                     /* signals that a builtin cmd has been handled */
    }
    if (strcmp(cmd->argv[0], "cd") == 0) {
        if (cmd->argc != 2 || chdir(cmd->argv[1]) != 0)
            print_error();
        return 1;
    }
    return 0;
}

/* Starts one command. Returns the child's pid, or -1 on error. */
static pid_t launch(command_t *cmd) {
    char exe[4096];
    snprintf(exe, sizeof exe, "/bin/%s", cmd->argv[0]);
    if (access(exe, X_OK) != 0) {
        print_error();
        return -1;
    }

    pid_t pid = fork();
    if (pid < 0) {
        print_error();
        return -1;
    }
    if (pid == 0) {                       /* child */
        if (cmd->outfile) {
            int fd = open(cmd->outfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd < 0) {
                print_error();
                _exit(1);
            }
            dup2(fd, STDOUT_FILENO);      /* stdout -> file */
            dup2(fd, STDERR_FILENO);      /* stderr -> file */
            close(fd);
        }
        execv(exe, cmd->argv);
        print_error();                    /* only reached if execv failed */
        _exit(1);
    }
    return pid;                           /* parent */
}

int main(int argc, char *argv[]) {
    FILE *in = (argc == 2) ? fopen(argv[1], "r") : stdin;
    char *line = NULL;
    size_t cap = 0;

    for (;;) {
        if (argc == 1) {
            printf("wish> ");
            fflush(stdout);
        }
        if (getline(&line, &cap, in) == -1)
            break;
        /* nothing to do with the line yet */
        command_t cmds[64];
        int n = parse_line(line, cmds, 64);
        if (n < 0) {
            print_error();
            continue;
        }
        int started = 0;
        for (int i = 0; i < n; i++) {
            if (run_builtin(&cmds[i]))
                continue;
            if (launch(&cmds[i]) > 0)
                started++;
        }
        while (started-- > 0)
            wait(NULL);
    }
    return 0;
}