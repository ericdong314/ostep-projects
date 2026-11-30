#define _GNU_SOURCE
#include <string.h>
#include "parse.h"

int split_args(char *line, char **argv, int max) {
    int n = 0;
    char *tok;
    while (n < max - 1 && (tok = strsep(&line, " \t\n")) != NULL) {
        if (*tok == '\0') continue;
        argv[n++] = tok;
    }
    argv[n] = NULL;
    return n;
}

int parse_redirect(char *line, char **outfile) {
    *outfile = NULL;
    char *right = line;
    strsep(&right, ">");                      /* cuts line at '>' */
    if (!right) return 0;                     /* no redirect */ // ???
    if (strchr(right, '>')) return -1;        /* second '>' */
    char *files[3];
    if (split_args(right, files, 3) != 1) return -1;   /* need exactly one file */
    *outfile = files[0];
    return 0;
}