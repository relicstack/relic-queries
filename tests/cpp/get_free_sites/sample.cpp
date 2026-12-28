extern "C" void free(void *ptr);
struct Owner {
    char *data;
    void release() {
        free(data);
        data = nullptr;
    }
};
