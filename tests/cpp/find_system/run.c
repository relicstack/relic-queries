#include <stdlib.h>
void use(const char *);
void review(const char *cmd, int flag) {
    system("true");
    system(getenv("COMMAND"));
    system(flag ? cmd : "true");
    system(cmd + sizeof(flag));
    system(cmd); system(cmd);
    use(cmd);
}
