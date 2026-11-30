#ifndef PARSE_H
#define PARSE_H
int split_args(char *line, char **argv, int max);
int parse_redirect(char *line, char **outfile);
#endif