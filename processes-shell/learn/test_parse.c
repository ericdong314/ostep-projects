#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "parse.h"

int main(void) {
    char *argv[8];

    char a[] = "ls -la /tmp";
    assert(split_args(a, argv, 8) == 3);
    assert(strcmp(argv[0], "ls") == 0);
    assert(strcmp(argv[2], "/tmp") == 0);

    char b[] = "  ls \t -l  \n";
    printf("%d\n", split_args(b, argv, 8));
    assert(split_args(b, argv, 8) == 2);      /* red: extra empty words */
    assert(strcmp(argv[1], "-l") == 0);

    puts("all tests passed");
    return 0;
}