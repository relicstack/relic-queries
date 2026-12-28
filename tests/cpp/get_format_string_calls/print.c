#include <stdio.h>
void report(char *out, size_t n, const char *fmt, int code) {
    printf("error: %d", code);
    fprintf(stderr, fmt, code);
    snprintf(out, n, ("%s"), fmt);
    printf("");
    puts(fmt);
}
