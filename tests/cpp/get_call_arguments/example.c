void emit(int, int);
void empty(void);
void process(int n) {
    emit(n, n + 1); emit(1, 2);
    void (*handler)(int, int) = emit;
    handler(n, 3);
    empty();
}
