int count = 3;
int width(void) { return sizeof(count); }
int read_count(void) { return count; }
int array_size(void) { return sizeof(int[count]); }
