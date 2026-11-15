#include <stdio.h>
#include <string.h>

static int process_file(char* searchterm, FILE* fp);

int main(int argc, char* argv[]) {
  /* no parameter passed */
  if (argc == 1) {
    puts("wgrep: searchterm [file ...]");
    return 1;
  }
  char* searchterm = argv[1];

  /* no file passed */
  if (argc == 2) {
    process_file(searchterm, stdin);
    return 0;
  }

  /* at least one file passed */
  for (int i = 2; i < argc; i++) {
    char* filename = argv[i];
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
      puts("wgrep: cannot open file");
      return 1;
    }
    process_file(searchterm, fp);
  }
  return 0;
}

static int process_file(char* searchterm, FILE* fp) {
  // read the file fp points to line by line.
  char* line = NULL;
  size_t cap = 0;
  while (getline(&line, &cap, fp) != EOF) {
    // check if the word is in it.
    if (strstr(line, searchterm)) {
      printf(line);
    }
  }
  fclose(fp);
}