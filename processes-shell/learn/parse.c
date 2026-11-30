#define _GNU_SOURCE
#include <string.h>
#include "parse.h"

int split_args(char *line, char **argv, int max) {
    int n = 0;
    char *tok;
    while (n < max - 1 && (tok = strsep(&line, " \t\n")) != NULL)
        argv[n++] = tok;
    argv[n] = NULL;
    return n;
}