namespace wire {
void advance(const char *p, const char *end, unsigned n, int (&items)[2]) {
    while ((p != end) && *p) ++p;
    while (n--) {}
    for (auto item : items) (void)item;
    while (p != nullptr) ++p;
    while (p != end) ++n;
}
}
