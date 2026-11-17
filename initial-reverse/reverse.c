#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

int same_file(FILE* a, FILE* b);
static FILE* openfile(const char*, const char*);

int main(int argc, char* argv[]) {
  FILE* p_in;
  FILE* p_out;
  if (argc > 3) {
    fprintf(stderr, "usage: reverse <input> <output>\n");
    exit(1);
  } else if (argc == 1) {
    p_in = stdin;
    p_out = stdout;
  } else if (argc == 2) {
    char* filename_in = argv[1];
    p_in = openfile(filename_in, "r");
    p_out = stdout;
  } else {
    char* filename_in = argv[1];
    p_in = openfile(filename_in, "r");
    char* filename_out = argv[2];
    p_out = openfile(filename_out,
                     "a");  // avoid truncating the file if same as input file.

    if (same_file(p_in, p_out)) {
      fprintf(stderr, "reverse: input and output file must differ\n");
      exit(1);
    }
    ftruncate(fileno(p_out), 0);
  }

  char** strings = NULL;
  char* line = NULL;
  size_t cap = 0;
  unsigned i = 0;
  while (getline(&line, &cap, p_in) > 0) {
    strings = realloc(strings, (i + 1) * sizeof(char*));
    // strings[i] = malloc(strlen(line) + 1);
    // strcpy(strings[i], line);
    strings[i] = strdup(line);
    i += 1;
  }
  if (i > 0 && strings[i - 1][strlen(strings[i - 1]) - 1] != '\n') {
    strings[i - 1] = realloc(strings[i - 1], strlen(strings[i - 1]) + 2);
    strcat(strings[i - 1], "\n");
  }

  free(line);
  for (int j = i - 1; j >= 0; j--) {
    fputs(strings[j], p_out);
    free(strings[j]);
  }
  free(strings);
  fclose(p_in);
  fclose(p_out);

  return 0;
}

static FILE* openfile(const char* filename, const char* modes) {
  FILE* fp = fopen(filename, modes);
  if (fp == NULL) {
    fprintf(stderr, "reverse: cannot open file '%s'\n", filename);
    exit(1);
  }
  return fp;
}

int same_file(FILE* a, FILE* b) {
  struct stat sa, sb;
  if (fstat(fileno(a), &sa) != 0) return 0;
  if (fstat(fileno(b), &sb) != 0) return 0;
  return sa.st_dev == sb.st_dev && sa.st_ino == sb.st_ino;
}