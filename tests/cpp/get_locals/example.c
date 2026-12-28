int count;
void process(int input) {
    static int calls;
    int a, b = input;
    if (b) { int count = 2; calls += count; }
    a = calls;
}
void empty(int input) {}
