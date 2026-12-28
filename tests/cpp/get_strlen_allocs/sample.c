#include <stdlib.h>
#include <string.h>

void *copy_buffer(const char *s, int pad) {
    size_t n = strlen(s);
    void *a = malloc(n + 1);
    void *b = malloc(1 + n);
    void *c = malloc(n + sizeof(char));
    void *d = malloc(n + 0);
    void *e = calloc(strlen(s), 1);
    return malloc(pad ? n + 1 : n);
}
