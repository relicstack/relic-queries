void scan(const char *p, int n) {
    while (*p) ++p;
    for (int i = 0; i < n && p[i]; ++i) {}
    for (;;) { if (!*p++) break; }
    while (*p) ++p; while (*p) ++p;
}
