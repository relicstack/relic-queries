void consume(int value);
void walk(int (&values)[3]) {
    for (int value : values)
        consume(value);
}
