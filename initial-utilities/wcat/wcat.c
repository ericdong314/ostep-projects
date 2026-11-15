#include <stdio.h>

int main(int argc, char* argv[]) {
  /*fo each argument passed to the command*/
  // try opening the file specified by the argument and assign the return value
  // to fp
  /* if the return value of .fopen. is NULL, it means an error had occured when
   * trying to open the file. */
  // in that case, print a error message
  for (int i = 1; i < argc; i++) {
    FILE* fp = fopen(argv[i], "r");
    if (fp == NULL) {
      printf("wcat: cannot open file\n");
      return 1;
    }

    // create an array of size 1024
    char line[1024];
    // keep getting lines from fp till no line is left to get
    // - lines longer than 1023 are read by parts of max length 1023
    // - what is read is immediately printed out on the screen
    while (fgets(line, sizeof line, fp) != NULL) {
      fputs(line, stdout);
    }

    fclose(fp);  // closes the file fp points to.
  }
  return 0;
}
