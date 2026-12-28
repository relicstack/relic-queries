#define ENCODE(a, b) \
    ((a) + \
     (b))
#define ENABLED
#if 0
#define UNUSED 8
#endif
#define SIZE 16
#undef SIZE
#define SIZE 32
int capacity(void) { return ENCODE(SIZE, 1); }
