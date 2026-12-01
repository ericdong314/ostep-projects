#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "parse.h"

int main(void) {
    char *argv[8];
    char *outfile;
    command_t c[8];

    /* Turns 1 and 2: split_args */
    char a[] = "ls -la /tmp";
    assert(split_args(a, argv, 8) == 3);
    assert(strcmp(argv[0], "ls") == 0);
    assert(strcmp(argv[2], "/tmp") == 0);

    char b[] = "  ls \t -l  \n";
    assert(split_args(b, argv, 8) == 2);
    assert(strcmp(argv[1], "-l") == 0);

    /* Turn 3: parse_redirect */
    char r1[] = "ls -l";
    assert(parse_redirect(r1, &outfile) == 0);
    assert(outfile == NULL);

    char r2[] = "ls > out";
    assert(parse_redirect(r2, &outfile) == 0);
    assert(strcmp(outfile, "out") == 0);
    assert(strcmp(r2, "ls ") == 0);

    char r3[] = "ls>out";
    assert(parse_redirect(r3, &outfile) == 0);
    assert(strcmp(outfile, "out") == 0);

    char f1[] = "ls > a b";   assert(parse_redirect(f1, &outfile) == -1);
    char f2[] = "ls > a > b"; assert(parse_redirect(f2, &outfile) == -1);
    char f3[] = "ls >";       assert(parse_redirect(f3, &outfile) == -1);
    char f4[] = "ls > >";     assert(parse_redirect(f4, &outfile) == -1);

    /* Turn 4: parse_line */
    char p1[] = "ls -la /tmp\n";
    assert(parse_line(p1, c, 8) == 1);
    assert(c[0].argc == 3 && c[0].outfile == NULL);

    char p2[] = "a & b x y & c\n";
    assert(parse_line(p2, c, 8) == 3);
    assert(c[1].argc == 3);
    assert(strcmp(c[2].argv[0], "c") == 0);

    char p3[] = "a&b\n";
    assert(parse_line(p3, c, 8) == 2);

    char p4[] = "ls &\n";
    assert(parse_line(p4, c, 8) == 1);
    char p5[] = "  \n";
    assert(parse_line(p5, c, 8) == 0);

    char p6[] = "a > f & b\n";
    assert(parse_line(p6, c, 8) == 2);
    assert(strcmp(c[0].outfile, "f") == 0);
    assert(c[1].outfile == NULL);

    char e1[] = "> out\n";
    assert(parse_line(e1, c, 8) == -1);
    char e2[] = "a > b c & d\n";
    assert(parse_line(e2, c, 8) == -1);

    puts("all tests passed");
    return 0;
}