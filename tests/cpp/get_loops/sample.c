void scan(int n) {
    if (n) n--;
    for (int i = 0; i < n; ++i) {
        while (n > i) --n;
    }
    do { ++n; } while (n < 5);
    while (n) --n; while (n) --n;
}
