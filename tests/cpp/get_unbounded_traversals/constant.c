#define ONCE(x) do { (x)++; } while (0)
void constant_guards(int flag) {
    ONCE(flag);
    do ++flag; while ((1 - 1));
    while (0) ++flag;
    for (; 0; ) ++flag;
    while (flag && 0) ++flag;
    while (1) ++flag;
    do ++flag; while (flag || 0);
    while ("0") ++flag;
    while (flag) ONCE(flag);
}
