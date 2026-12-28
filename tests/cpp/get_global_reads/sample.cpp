namespace metrics {
int pending;
int take() {
    int old = pending;
    pending = 0;
    return old;
}
}
