struct Item { int count; int *cursor; };
struct Page { struct Item slots[3]; };
struct Page page;
struct Item *current;
int numbers[4], index_g;
int *pointer;

void store(void) {
    numbers[index_g] = 1;
    ((page).slots[index_g]).count++;
    current->count = 2;
    pointer[index_g] = 3;
    page.slots[0].cursor[index_g] = 4;
    index_g[numbers] += numbers[0];
}

void save(int *);
void addresses(void) {
    save(&((index_g)));
    save(&page.slots[index_g].count);
    save(&pointer[index_g]);
    save(&current->count);
}

struct Item items[3];
void first(void) {
    *numbers = 1;
    (items)->count++;
    *pointer = 2;
    current->count++;
    numbers[1] = items->count;
}
