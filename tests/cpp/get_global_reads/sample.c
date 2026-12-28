int counter;
static int total;

int sample(void) {
    counter = 0;
    ((counter))++;
    total += counter;
    return total + total;
}
int shadow(int counter) {
    return counter;
}
