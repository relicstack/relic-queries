#include <string.h>
namespace storage {
void clear(char (&buffer)[8]) {
    memset(buffer, 0, sizeof(buffer));
    __builtin_memset(buffer, 1, 4);
    __builtin___memcpy_chk(buffer, "abc", 4, sizeof(buffer));
}
}
