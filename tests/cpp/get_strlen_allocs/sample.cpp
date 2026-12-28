extern "C" unsigned long strlen(const char *text);
extern "C" void *malloc(unsigned long bytes);
void *reserve(const char *s) {
    auto n = strlen(s);
    auto padded = n + 1;
    auto first = malloc(padded);
    return malloc(n);
}
