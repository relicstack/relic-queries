void primary(int);
void backup(int);
struct Hooks { void (*send)(int); };
void direct(void) { primary(1); primary(2); }
void designated(void) {
    struct Hooks h = {.send = backup};
    h.send(1);
}
void configure(struct Hooks *h) {
    h->send = primary;
    h->send(2);
}
void table(int i) {
    void (*handlers[])(int) = {primary, backup};
    handlers[i](3);
}
typedef void (*callback)(int);
callback select_cb(void) { callback cb = backup; return cb; }
void chained(void) { select_cb()(4); }
void idle(void) {}
