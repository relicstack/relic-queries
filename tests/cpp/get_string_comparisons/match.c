#include <string.h>
#define STREQ(a, b) (strcmp((a), (b)) == 0)
int matches(const char *left, const char *right) {
    if (STREQ(left, right)) return 1;
    return strncmp(left, "key", 3) == 0;
}
int length(const char *s) { return (int)strlen(s); }
