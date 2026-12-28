int start(void), next(void), step(int i);
void visit(int i);

void scan(void) {
    visit(-1);
    while (next()) {
        for (int i = start(); i < 10; i = step(i)) {
            visit(i); visit(i);
        }
    }
    do visit(0); while (next());
}
