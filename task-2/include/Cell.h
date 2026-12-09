#pragma once

class Cell {
public:
    enum State {
        Dead,
        Alive
    };

    Cell(State initialState = Dead);

    bool isAlive() const;
    void setState(State newState);

private:
    State state;
};
