#pragma once

#include "Game.h"
#include "ConsoleView.h"
#include "UniverseSaver.h"
#include <string>
#include <ostream>
#include <istream>

using std::istream;
using std::string;
using std::ostream;

class GameEngine {
public:
    GameEngine(const Universe& universe);

    void online(istream& input, ostream& output);
    void offline(int iterations, const string& filename);

    void tick(int iterations);
    void print(ostream& output) const;

    void dump(const string& filename) const;
private:
    Game game;
    ConsoleView view;
    UniverseSaver saver;
};