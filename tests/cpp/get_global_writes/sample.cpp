namespace metrics {
int pending;
void reset() {
    auto old = pending;
    pending = 0;
    ++pending;
}
}
