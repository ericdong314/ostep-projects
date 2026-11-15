/*
 * memory-user.c
 *
 * Usage: ./memory-user <MB_static> <MB_heap>
 *
 * Reserves MB_static MB in a fixed static array (BSS) and MB_heap MB on the
 * heap via malloc, then continuously touches every byte of both, forever.
 * Ctrl-C to quit.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define STATIC_MB  200
#define STATIC_BYTES ((size_t)STATIC_MB * 1024 * 1024)

static volatile char fixed_array[STATIC_BYTES];   /* 200 MB in BSS */

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <MB_heap>\n", argv[0]);
        return 1;
    }

    long heap_mb = strtol(argv[1], NULL, 10);
    if (heap_mb <= 0) {
        fprintf(stderr, "Error: heap size must be positive (got '%s')\n", argv[1]);
        return 1;
    }
    size_t heap_bytes = (size_t)heap_mb * 1024 * 1024;

    volatile char *heap_array = malloc(heap_bytes);
    if (heap_array == NULL) {
        fprintf(stderr, "Error: malloc(%zu) failed\n", heap_bytes);
        return 1;
    }
    printf("pid: %d\n", getpid());
    printf("sizeof(int)      = %zu bytes\n", sizeof(int));
    printf("static array     = %d MB (%zu bytes) at %p\n",
           STATIC_MB, STATIC_BYTES, (void *)fixed_array);
    printf("heap array       = %ld MB (%zu bytes) at %p\n",
           heap_mb, heap_bytes, (void *)heap_array);
    printf("total            = %ld MB\n", (long)STATIC_MB + heap_mb);
    fflush(stdout);

    while (1) {
        for (size_t i = 0; i < STATIC_BYTES; i++) {
            fixed_array[i] = (char)(i & 0xFF);
        }
        for (size_t i = 0; i < heap_bytes; i++) {
            heap_array[i] = (char)(i & 0xFF);
        }
    }

    /* unreachable */
    free((void *)heap_array);
    return 0;
}