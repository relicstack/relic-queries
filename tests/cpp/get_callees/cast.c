typedef void (*Action)(int);
void first(int);
void second(unsigned);
struct Entry { Action run; };

void dispatch(int n) {
    Action target;
    if (n) target = (Action)(first);
    else target = (Action)&second;
    (target)(n);
}
void installed(void) {
    Action target = (Action)second;
    target(0);
}
void member(void) {
    struct Entry entry = { (Action)second };
    (entry.run)(1);
}
void indirect(int n) {
    Action target = (Action)second;
    (*target)(n);
}
void no_target(void) {
    Action target = (Action)0;
    if (target) target(1);
}
void address(void) {
    Action target = (Action)&(second);
    target(2);
}
void converted(void) {
    Action target = (Action)(void *)first;
    target(3);
}
void integer(void) {
    unsigned long value = (unsigned long)first;
    Action target = (Action)value;
    target(4);
}
void storage(void) {
    Action slot = first;
    Action target = (Action)(void *)&slot;
    target(5);
}
void backup(int);
void selected(int i) {
    Action choices[] = {first, (Action)second};
    Action unrelated[] = {backup};
    Action target = (Action)choices[i];
    target(i);
    choices[i](i);
    target = choices[i];
    target(i);
}
void roundtrip(int n) {
    Action target = (Action)(unsigned long)first;
    target(n);
}
