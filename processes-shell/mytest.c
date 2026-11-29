#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
  FILE* p = popen("./wish mytest.in", "r");
  assert(p);
  char buf[64] = {0};
  fgets(buf, sizeof buf, p);
  int status = pclose(p);
  // ==============================

  if (!(strcmp(buf, "hello") == 0)) {
    printf("buf: %d");
  }

  assert(status == 0);  // use WEXITSTATUS(status) for the exit code
  return 0;
}