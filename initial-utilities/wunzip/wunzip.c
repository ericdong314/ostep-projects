#include <stdint.h>
#include <stdio.h>

int main(int argc, char* argv[]) {
  if (argc < 2) {
    puts("wunzip: file1 [file2 ...]");
    return 1;
  }

  for (int i = 1; i < argc; i++) {
    char* filename = argv[i];
    FILE* fp = fopen(filename, "rb");
    if (fp == NULL) {
      puts("Cannot open file.");
      return 1;
    }

    uint32_t run_length;
    char c;
    while (fread(&run_length, sizeof run_length, 1, fp) == 1) {
      fread(&c, sizeof c, 1, fp);
      for (uint32_t i = 0; i < run_length; i++) {
        putc(c, stdout);
      }
    }
  }
  return 0;
}
