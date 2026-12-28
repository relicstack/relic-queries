int counter;
static int total;

int update(int value) {
    ((counter)) = value;
    (counter)++; (counter)++;
    total += counter;
    return total;
}
void shadow(int counter) {
    counter = 0;
}
