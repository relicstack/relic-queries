extern "C" void *malloc(unsigned long bytes);
char *reserve(unsigned long n) {
    return static_cast<char *>(malloc(n + 1));
}
