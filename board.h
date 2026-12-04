#ifndef BOARD_H
#define BOARD_H

#include "piece.h"
#include "types.h"

enum MoveResult {
    MOVE_OK,
    MOVE_OUT_OF_BOUNDS,
    MOVE_SAME_SQUARE,
    MOVE_NO_PIECE,
    MOVE_NOT_YOUR_PIECE,
    MOVE_OWN_CAPTURE,
    MOVE_ILLEGAL_PATTERN,
    MOVE_PATH_BLOCKED
};

class Board {
public:

    // Constructor and destructor
    Board();
    ~Board();

    // Prevent copying the board
    Board(const Board&) = delete;
    Board& operator=(const Board&) = delete;

    // Set up and clear the board
    void setup();
    void clear();
    void placePiece(Piece* p, Position pos);

    // Get information about a position
    bool inBounds(Position pos) const;
    bool isEmpty(Position pos) const;
    Piece* getPiece(Position pos) const;
    char getSymbol(Position pos) const;

    // Convert the board to a grid of characters
    void toCharGrid(char grid[BOARD_SIZE][BOARD_SIZE]) const;

    // Check if a move is valid and move the piece
    MoveResult validateMove(Position from, Position to, Color player) const;

    MoveResult movePiece(Position from, Position to, Color player, bool& kingCaptured, char& capturedSymbol);

private:

    // Helper functions to check moves
    bool isPathClear(Position from, Position to) const;
    bool isPawnMoveLegal(Position from, Position to, Color player) const;

    static bool isKing(const Piece* p);
    static bool isPawn(const Piece* p);

    // 2D array of pointers to pieces
    Piece* grid[BOARD_SIZE][BOARD_SIZE];
};

#endif