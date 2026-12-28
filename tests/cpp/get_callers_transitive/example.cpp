namespace storage {
void write_block() {}
void commit() { write_block(); }
void finish() { commit(); }
}
