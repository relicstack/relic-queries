void archive(void) {}
void save(void) { archive(); }
void flush(void) { save(); }
void close_log(void) { flush(); save(); }
void idle(void) {}
void reset(void);
void retry(void) { reset(); }
void reset(void) { retry(); }
