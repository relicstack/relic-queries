#include <stdlib.h>
struct Buffer { char *data; };
void my_free(char *p);

void release(struct Buffer *buffer, char *p, int flag) {
    void (*drop)(void *) = free;
    drop(buffer->data);
    if (flag) free(p); else free(p);
    my_free(p);
    free(0);
}
