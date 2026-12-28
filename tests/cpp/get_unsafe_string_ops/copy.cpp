#include <stdio.h>
namespace output {
void label(char (&buf)[64], int id) {
    snprintf(buf, sizeof(buf), "%d", id);
    __builtin_snprintf(buf, sizeof(buf), "%d", id);
    __builtin___strcpy_chk(buf, "ok", sizeof(buf));
    __builtin_memset(buf, 0, 2);
}
}
