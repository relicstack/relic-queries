#include <string.h>
void my_strcpy(char *, const char *);
void append(char *dst, const char *src) {
    char *(*copy)(char *, const char *) = strcpy;
    copy(dst, src);
    strcat(dst, src); strcat(dst, src);
    my_strcpy(dst, src);
    (void)strcmp(dst, src);
    __builtin_strcpy(dst, src);
    __builtin_memcpy(dst, src, 2);
    (void)__builtin_strcmp(dst, src);
}
