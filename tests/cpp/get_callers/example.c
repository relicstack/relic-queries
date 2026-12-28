void emit(int);
void send_pair(void) {
    emit(1); emit(2);
}
void retry(int i) {
    if (i) retry(i - 1);
}
void publish(void) {
    void (*callback)(int) = emit;
    callback(3);
}
void idle(void) {}
