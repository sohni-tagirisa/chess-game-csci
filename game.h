#ifndef GAME_H
#define GAME_H

#include <string>
#include "board.h"
#include "ui.h"

class Game {
public:
    Game();

    // Run the game and process moves
    void run();
    MoveResult playMove(Position from, Position to);

    // Get information about the current game
    Color getCurrentPlayer() const;
    bool isOver() const;
    Color getWinner() const;
    const Board& getBoard() const;

    void reset();

private:
    // Helper functions
    void switchTurn();
    std::string colorName(Color color) const;
    std::string errorMessage(MoveResult result) const;

    Board board;
    UI ui;

    // Keep track of the state of the game
    Color currentPlayer;
    bool gameOver;
    Color winner;
};

#endif