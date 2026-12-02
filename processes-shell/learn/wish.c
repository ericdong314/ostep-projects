#define _GNU_SOURCE
#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include "parse.h"

static FILE *in = NULL;
static char *line = NULL;
static size_t cap = 0;
static char* paths[64];
static int npaths = 0;

static void print_error(void) {
    char msg[30] = "An error has occurred\n";
    write(STDERR_FILENO, msg, strlen(msg));
}

static void free_paths(void) {
    for (int i = 0; i < npaths; i++) {
        free(paths[i]);
        paths[i] = NULL;
    }
    npaths = 0;
}

static void cleanup(void) {
    free_paths();
    free(line);
    line = NULL;
    if (in && in != stdin)
        fclose(in);
}


/* Starts one command. Returns the child's pid, or -1 on error. */
static pid_t launch(command_t *cmd) {
    char exe[4096];
    int found = 0;
    for (int i = 0; i < npaths && !found; i++) {
        snprintf(exe, sizeof exe, "%s/%s", paths[i], cmd->argv[0]);
        found = (access(exe, X_OK) == 0);
    }
    
    if (!found) {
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


/* Returns 1 if cmd was a built-in (and handled), 0 otherwise. */
static int run_builtin(command_t *cmd) {
    if (strcmp(cmd->argv[0], "exit") == 0) {
        if (cmd->argc != 1)
            print_error();            /* exit takes no arguments */
        else {
            cleanup();
            exit(0);
        }
        return 1;                     /* signals that a builtin cmd has been handled */
    }
    if (strcmp(cmd->argv[0], "cd") == 0) {
        if (cmd->argc != 2 || chdir(cmd->argv[1]) != 0)
            print_error();
        return 1;
    }
    if (strcmp(cmd->argv[0], "path") == 0) {
        free_paths();
        for (int i = 1; i < cmd->argc && npaths < 64; i++)
            paths[npaths++] = strdup(cmd->argv[i]);
        return 1;
    }

    return 0;
}

int main(int argc, char *argv[]) {
    if (argc > 2) {
        print_error();
        exit(1);
    }
    in = (argc == 2) ? fopen(argv[1], "r") : stdin;
    if (in == NULL) {
        print_error();
        exit(1); 
    }

    paths[npaths++] = strdup("/bin");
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

    cleanup();
    return 0;
}