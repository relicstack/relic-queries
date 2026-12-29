int count = 3;
int width(void) { return sizeof(count); }
int read_count(void) { return count; }
int array_size(void) { return sizeof(int[count]); }
int nested_size(void) { return sizeof((count + 1) * 2); }
int both(void) { return sizeof(count) + count; }
int nested_bound(void) { return sizeof(int[count + sizeof(count)]); }
int outer_size(void) { return sizeof(sizeof(int[count])); }
int row_size(int n, int (*p)[n]) { return sizeof(p[count]); }
int item_size(int n) { int a[n]; return sizeof(a[count]); }
int alignment(void) { return _Alignof(int[count]); }
enum Limit { MAX_ITEMS = 8 };
enum Limit limit;
int enum_size(void) { return sizeof(int[limit]); }

int block_size(void) {
    return sizeof(({ int x = count; x; }));
}

int block_value(void) {
    return ({ int x = count; x; });
}

int pointer_size(void *q) {
    return sizeof(({ int (*p)[count] = q; 0; }));
}

int nested_pointer_size(void *q) {
    return sizeof(sizeof(*({ int (*p)[count] = q; p; })));
}

int row_bytes(void *q) {
    return sizeof(*({ int (*p)[count] = q; p; }));
}

int expression_width(void *q) {
    return sizeof(({ __typeof__(({ int (*p)[count] = q; p; })) r = q; 0; }));
}

int fixed_type(void *q) {
    __typeof__(({ int (*p)[count] = q; 0; })) r = count;
    return r;
}
