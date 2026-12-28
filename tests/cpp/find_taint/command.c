#include <stdlib.h>
#include <stdio.h>
char *__test_sanitize_taint(char *);
#define RUN_ENV() system(getenv("RUN"))
void trace(void) {
    char *cmd = getenv("COMMAND");
    system(cmd);
    popen(cmd, "r");
    popen("true", cmd);
    system(&"true"[sizeof(*cmd)]);
    system(__test_sanitize_taint(cmd));
    RUN_ENV();
    system("true");
}
