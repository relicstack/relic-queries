#define SCALE(x) ((x) * 2)
#ifdef SCALE
int total(int n) { return SCALE(n) + SCALE(n + 1); }
#endif
#ifndef OPTIONAL
int fallback;
#endif
int SCALE;
#define UNUSED 4
