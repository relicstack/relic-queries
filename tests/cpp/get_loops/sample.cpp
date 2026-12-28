int sum(int (&values)[3]) {
    int total = 0;
    for (int value : values)
        total += value;
    return total;
}
