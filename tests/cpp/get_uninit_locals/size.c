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
