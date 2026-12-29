#include "settings.h"
int mode = 1;
int count;

int read_mode(int mode) { return mode; }
int local(void) { int scratch = 2; return scratch; }

#if FLAG
int first;
#else
int second;
#endif
