#include <stdlib.h>
struct Request { const char *cmd, *label; };

void dispatch(struct Request *a, struct Request *b) {
    struct Request first = {.label = "safe", .cmd = getenv("REQUEST")};
    struct Request second = {"safe", getenv("NAME")};
    struct Request local;
    local.cmd = getenv("LOCAL");
    a->cmd = getenv("REMOTE");
    system(first.cmd);
    system(first.label);
    system(second.cmd);
    system(second.label);
    system(local.cmd);
    system(a->cmd);
    system(b->cmd);
    system(a->label);
}
