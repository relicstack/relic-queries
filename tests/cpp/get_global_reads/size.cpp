namespace layout {
int index;
int values[8];
int width() { return sizeof(values[index]); }
int value() { return values[index]; }
}

template<class T>
unsigned element_size(T *p) {
    return sizeof(p[layout::index]);
}

template<int N>
unsigned array_cast_size() {
    return sizeof(reinterpret_cast<int (&)[N]>(layout::values[layout::index]));
}
