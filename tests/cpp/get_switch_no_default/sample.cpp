enum class State { initial, final };
void update(State state) {
    switch (state) { case State::initial: case State::final: break; }
    switch (static_cast<int>(state)) { case 0: case 1: break; }
}
