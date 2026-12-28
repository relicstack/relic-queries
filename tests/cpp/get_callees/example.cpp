namespace service {
void notify(int) {}
void notify(double) {}
void start() { notify(3); notify(2.5); }
}
