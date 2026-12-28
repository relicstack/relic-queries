void sink(void) {}
void orphan(void) {}
void fast(void) { sink(); }
void slow(void) { sink(); }
void start(void) { fast(); slow(); orphan(); }
void retry(void);
void repeat(void) { retry(); }
void retry(void) { repeat(); }
