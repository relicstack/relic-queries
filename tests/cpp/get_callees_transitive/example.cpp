namespace cache {
void release() {}
void evict() { release(); }
void clear() { evict(); }
}
