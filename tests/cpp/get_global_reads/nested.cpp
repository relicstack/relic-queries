namespace board {
struct Tile { int color; };
Tile grid[2][4];
int row;
Tile *selected;
void paint() {
    grid[row][1].color = 5;
    selected[1].color = grid[0][1].color;
}
int *cell() {
    return &grid[row][2].color;
}
}
