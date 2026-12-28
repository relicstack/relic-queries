struct Pair { int left, right; };
void fill(int *out);

int maybe(int flag) {
    int n;
    if (flag) n = 1;
    return n;
}
int ready(void) {
    int x, y;
    static int z;
    x = 1;
    fill(&y);
    return x + y + z;
}
int partial(void) {
    struct Pair p;
    int a[2];
    p.left = 1;
    a[0] = 2;
    return p.right + a[1];
}
int early(void) {
    int x;
    int first = x;
    x = 5;
    return first;
}
int unused(void) {
    int n;
    return sizeof(n + 1);
}
