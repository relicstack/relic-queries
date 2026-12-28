#include <stdlib.h>

void nested(char *p, int c) {
    if (c) { free(p); p = 0; }
}
void clear(char *p) {
    free(p);
    ((p) = NULL);
}
void conditional(char *p, int c) {
    free(p);
    if (c) p = NULL;
}
void conditional_zero(char *p, int c) {
    free(p);
    if (c) p = 0;
}
void release(char *p, int c) {
    if (c) free(p);
}
void later(char *p, char *q) {
    free(p);
    q = NULL;
    p = NULL;
}
void early_exit(char *p, int c) {
    free(p);
    if (c) return;
    p = NULL;
}
void clear_before(char *p, char *q) {
    p = NULL;
    p = q;
    free(p);
}

struct Buffer { char *data, *aux; };
void wrong_object(struct Buffer *a, struct Buffer *b) {
    free(a->data);
    b->data = NULL;
}
void wrong_field(struct Buffer *a) {
    free(a->data);
    a->aux = NULL;
}
void clear_field(struct Buffer *a) {
    free(a->data);
    a->aux = NULL;
    a->data = 0;
}
void clear_dot(struct Buffer b) {
    free(b.data);
    b.data = NULL;
}
void conditional_field(struct Buffer b, int c) {
    free(b.data);
    if (c) b.data = NULL;
}
void rebind(struct Buffer *a, struct Buffer *b) {
    free(a->data);
    a = b;
    a->data = NULL;
}
