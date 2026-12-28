#include <string.h>
void move_data(char *dst, const char *src, size_t n) {
    memcpy(dst, src, n);
    memmove(dst + 1, dst, n - 1);
    memset(dst, 0, n); memset(dst, 1, (size_t)0);
    (void)strlen(src);
    __builtin_memcpy(dst, src, n);
    __builtin_memmove(dst, src, n);
    (void)__builtin_memcmp(dst, src, n);
}
