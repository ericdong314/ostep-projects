#include <stdint.h>
#include <stdio.h>
int main(int argc, char* argv[]) {
  if (argc < 2) {
    puts("wzip: file1 [file2 ...]");
    return 1;
  }

  char prev = EOF;
  uint32_t count = 0;
  char c;
  for (size_t i = 1; i < argc; i++) {
    char* filename = argv[i];
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
      puts("wzip: cannot open file");
      return 1;
    }

    while ((c = fgetc(fp)) != EOF) {
      if (c == prev) {
        count += 1;
      } else {
        if (count > 0) {
          fwrite(&count, sizeof count, 1, stdout);
          fwrite(&prev, sizeof prev, 1, stdout);
        }
        count = 0;
        count += 1;
      }
      prev = c;
    }
    fclose(fp);
  }
  if (count > 0) {
    fwrite(&count, sizeof count, 1, stdout);
    fwrite(&prev, sizeof prev, 1, stdout);
  }
}