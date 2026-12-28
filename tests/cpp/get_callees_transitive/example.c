void encode(void) {}
void queue(void) { encode(); }
void transmit(void) { encode(); }
void send_packet(void) { queue(); transmit(); }
void idle(void) {}
void reset(void);
void retry(void) { reset(); }
void reset(void) { retry(); }
