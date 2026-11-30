#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "parse.h"

int main(void) {
    char *argv[8];
    char *outfile;

    /* split_args (turns 1 and 2) */
    char a[] = "ls -la /tmp";
    assert(split_args(a, argv, 8) == 3);
    char b[] = "  ls \t -l  \n";
    assert(split_args(b, argv, 8) == 2);

    /* parse_redirect: no redirect */
    char c[] = "ls -l";
    assert(parse_redirect(c, &outfile) == 0);
    assert(outfile == NULL);

    /* parse_redirect: valid */
    char d[] = "ls > out";
    assert(parse_redirect(d, &outfile) == 0);
    assert(strcmp(outfile, "out") == 0);
    assert(strcmp(d, "ls ") == 0);            /* left side left for split_args */

    /* parse_redirect: no spaces around > */
    char e[] = "ls>out";
    assert(parse_redirect(e, &outfile) == 0);
    assert(strcmp(outfile, "out") == 0);

    /* parse_redirect: errors */
    char f1[] = "ls > a b";   assert(parse_redirect(f1, &outfile) == -1);
    char f2[] = "ls > a > b"; assert(parse_redirect(f2, &outfile) == -1);
    char f3[] = "ls >";       assert(parse_redirect(f3, &outfile) == -1);
    char f4[] = "ls > >";     assert(parse_redirect(f4, &outfile) == -1);

    puts("all tests passed");
    return 0;
}