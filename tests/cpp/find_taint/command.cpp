#include <stdlib.h>
namespace shell {
const char *source() { return getenv("CMD"); }
void pass() {
    system(source());
}
}
