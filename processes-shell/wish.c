#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

int main(int argc, char* argv[]) {
  // ASSUME a file is passed
  FILE* f = fopen(argv[1], "r");
  if (f == NULL) {
    fprintf(stderr, "Cannot open the file %s", argv[1]);
  }

  char* buffer = NULL;
  size_t cap = 0;
  while (getline(&buffer, &cap, f) != EOF) {
    printf("%s", buffer);
  }

  return 0;
}