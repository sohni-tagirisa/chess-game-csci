#ifndef UI_H
#define UI_H

#include "types.h"
#include <string>

const int UI_BOARD_SIZE = BOARD_SIZE;

class UI{

private:

    static bool parseSquare(const std::string& square, Position& pos);

public:

    void showWelcome() const;

    void showInstructions() const;

    void showBoard(const char grid[UI_BOARD_SIZE][UI_BOARD_SIZE]) const;

    void showTurn(const std::string& playerName) const;

    void showError(const std::string& message) const;

    void showCapture(const std::string& playerName,
                     char capturedSymbol) const;

    void showWinner(const std::string& playerName) const;

    bool getMove(const std::string& playerName, Position& from, Position& to) const;

};

#endif