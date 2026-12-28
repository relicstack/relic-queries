enum Mode { OFF, ON, ACTIVE = ON };
int status(enum Mode mode) {
    switch ((mode)) { case OFF: return 0; case ON: return 1; }
    return -1;
}
void nested(int code, int subcode) {
    switch (code) {
    case 1:
        switch (subcode) { default: break; }
    }
    switch (code) {} switch (code) {}
}
void partial(enum Mode mode) {
    switch (mode) { case OFF: break; }
}
