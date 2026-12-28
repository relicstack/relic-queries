#include <stdlib.h>
void *my_malloc(size_t size);

void allocate(size_t n, void *old) {
    void *(*alloc)(size_t) = malloc;
    void *a = alloc(n);
    void *b = calloc(n, sizeof(int));
    void *c = realloc(old, n + 1);
    void *d = my_malloc(n);
    void *e = malloc(0); void *f = malloc(0);
}
