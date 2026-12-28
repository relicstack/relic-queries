extern "C" void free(void *ptr);
void reset(char *&p) {
    free(p);
    p = nullptr;
}
void abandon(char *&p) {
    free(p);
}
void release_later(char *&p, int &count) {
    free(p);
    ++count;
    p = nullptr;
}
void log_pointer(char *p);
void use_before_clear(char *&p) {
    free(p);
    log_pointer(p);
    p = nullptr;
}

struct Owner {
    char *data;
    void reset() {
        free(data);
        this->data = nullptr;
    }
    void wrong_object(Owner &other) {
        free(this->data);
        other.data = nullptr;
    }
    void abandon() {
        free(data);
    }
};
