#define _GNU_SOURCE
#include <string.h>
#include "parse.h"

int split_args(char *line, char **argv, int max) {
    int n = 0;
    char *tok;
    while (n < max - 1 && (tok = strsep(&line, " \t\n")) != NULL) {
        if (*tok == '\0') continue;           /* skip empty words */
        argv[n++] = tok;
    }
    argv[n] = NULL;
    return n;
}

int parse_redirect(char *line, char **outfile) {
    *outfile = NULL;
    char *right = line;
    strsep(&right, ">");                      /* cuts line at '>' */
    if (!right) return 0;                     /* no redirect (NULL pointer) */
    if (strchr(right, '>')) return -1;        /* second '>' */
    char *files[3];
    if (split_args(right, files, 3) != 1) return -1;   /* need exactly one file */
    *outfile = files[0];
    return 0;
}

int parse_line(char *line, command_t *cmds, int max_cmds) {
    int n = 0;
    char *seg;
    while ((seg = strsep(&line, "&")) != NULL) {
        command_t c;
        if (parse_redirect(seg, &c.outfile) < 0) return -1;
        c.argc = split_args(seg, c.argv, MAX_ARGS);
        if (c.argc == 0) {
            if (c.outfile) return -1;         /* "> out" with no command */
            continue;                         /* empty piece, skip it */
        }
        if (n >= max_cmds) return -1;
        cmds[n++] = c;
    }
    return n;
}