void skip(const char *&cursor, const char *end) {
    while (cursor < end && *cursor) ++cursor;
    do { ++cursor; } while (*cursor);
}
