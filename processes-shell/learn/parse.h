#ifndef PARSE_H
#define PARSE_H

#define MAX_ARGS 64

typedef struct {
    char *argv[MAX_ARGS];
    int argc;
    char *outfile;               /* NULL if no redirection */
} command_t;

int split_args(char *line, char **argv, int max);
int parse_redirect(char *line, char **outfile);

/* Returns number of commands (>= 0), or -1 on syntax error. */
int parse_line(char *line, command_t *cmds, int max_cmds);

#endif