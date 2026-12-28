namespace events {
void emit() {}
void trace() { emit(); }
void begin() { trace(); }
}
