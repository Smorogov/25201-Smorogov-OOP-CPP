#include "ConsoleView.h"

void ConsoleView::print(const Game& game,
                        ostream& output) const {
    output << "Name: " << game.getName() << "\n";
    output << "Rules: B";
    for (int count : game.getBirthRules()) {
        output << count;
    }
    output << "/S";
    for (int count : game.getSurvivalRules()) {
        output << count;
    }
    output << "\n";
    output << "Generation: "
           << game.getGeneration() << "\n\n";
    const CellBoard& board = game.getBoard();
    for (int y = 0; y < board.getHeight(); ++y) {
        for (int x = 0; x < board.getWidth(); ++x) {
            if (board.getCell(x, y).isAlive()) {
                output << 'O';
            } else {
                output << '.';
            }
        }
        output << '\n';
    }
}