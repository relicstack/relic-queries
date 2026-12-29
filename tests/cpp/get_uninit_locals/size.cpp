int fixed_size() {
    int index;
    int values[4];
    return sizeof(values[index + 1]);
}

template<class T>
unsigned dependent_size() {
    int n;
    return sizeof((n + 1) + T{});
}

template<class T>
unsigned cast_size() {
    int k;
    return sizeof(static_cast<T>(k + 1));
}

template<int N>
unsigned array_cast_size(int *values) {
    int index;
    return sizeof(reinterpret_cast<int (&)[N]>(values[index + 1]));
}
