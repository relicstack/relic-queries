#include <stdlib.h>
namespace shell {
void invoke(const char *command) {
    auto run = system;
    run(command);
}
}
