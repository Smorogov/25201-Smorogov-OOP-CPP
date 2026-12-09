#include "Cell.h"

Cell::Cell(State initialState) : state(initialState) {}

bool Cell::isAlive() const {
    return state == Alive;
}

void Cell::setState(State newState) {
    state = newState;
}
