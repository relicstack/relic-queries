int active;
int *selected = &active;
void reset(void) { active = 0; }
int merge(int active) { return active + active; }
void (*on_reset)(void) = reset;
void tick(void) { reset(); }
int unused;
