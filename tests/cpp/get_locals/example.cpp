namespace cache {
int next(int initial) {
    static int value = initial;
    auto previous = value++;
    return previous;
}
}
