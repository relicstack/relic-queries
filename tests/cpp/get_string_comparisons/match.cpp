#include <string.h>
namespace packet {
bool pair(const char *a, const char *b) {
    return strcmp(a, b) == 0 || strcmp(b, a) == 0;
}
}
