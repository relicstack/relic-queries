int runtime_size(void) {
    int bound;
    return sizeof(int[bound]);
}

int nested_size(void) {
    int unused;
    return sizeof(sizeof(int[unused]));
}

int mixed_size(void) {
    int width;
    int offset;
    return sizeof(int[width + sizeof(offset + 1)]);
}

int block_size(void) {
    int unused;
    return sizeof(({ int x = ({ unused; }); x; }));
}

int block_value(void) {
    int used;
    return ({ int x = ({ used; }); x; });
}

int pointer_size(void *q) {
    int unused;
    return sizeof(({ int (*p)[unused] = q; 0; }));
}

int pointer_value(void *q) {
    int bound;
    int (*p)[bound] = q;
    return 0;
}

int expression_width(void *q) {
    int bound;
    return sizeof(({ __typeof__(({ int (*p)[bound] = q; p; })) r = q; 0; }));
}

int fixed_type(void *q) {
    int bound;
    __typeof__(({ int (*p)[bound] = q; 0; })) r = 0;
    return r;
}
