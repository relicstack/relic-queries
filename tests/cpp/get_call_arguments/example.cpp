namespace metrics {
void add(int) {}
void add(int, int) {}
void record(int n) { add(n); add(n, 2); }
}
