#include <stdio.h>
#include <stdlib.h>

namespace input {
struct Request {
    char command[64];
    const char *fallback;
};
void run(FILE *stream, Request &req, Request &other) {
    req.fallback = getenv("DEFAULT");
    if (fgets(req.command, sizeof req.command, stream))
        system(req.command);
    system(req.fallback);
    system(other.command);
    system(other.fallback);
}
}
