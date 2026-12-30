void visit(int i);
#define PAIR(i) (visit(i), visit(i))
#define TWICE(expr) ((expr), (expr))

void repeat(int n) {
    while (n--) {
        PAIR(n);
        for (int i = 0; i < n; ++i)
            TWICE(visit(i));
    }
    PAIR(n);
}

#define BOTH(a, b) ((a), (b))

void separate(int n) {
    while (n--) {
        BOTH(visit(n),
             visit(n + 1));
    }
}
