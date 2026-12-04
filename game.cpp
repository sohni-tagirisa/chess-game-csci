#include "game.h"
#include <iostream>

using namespace std;

// set up the board and initialize the game
Game::Game(){
    board.setup();
    currentPlayer = WHITE;
    gameOver = false;
    winner = WHITE;
}

void Game::reset(){
    board.setup();
    currentPlayer = WHITE;
    gameOver = false;
    winner = WHITE;
}

Color Game::getCurrentPlayer() const{
    return currentPlayer;
}

bool Game::isOver() const{
    return gameOver;
}

Color Game::getWinner() const{
    return winner;
}

const Board& Game::getBoard() const{
    return board;
}

// switch between white and black
void Game::switchTurn(){
    if(currentPlayer == WHITE){
        currentPlayer = BLACK;
    }
    else{
        currentPlayer = WHITE;
    }
}

string Game::colorName(Color c) const{
    if(c == WHITE){
        return "White";
    }
    else{
        return "Black";
    }
}

// return an error message based on the move
string Game::errorMessage(MoveResult r) const{
    if(r == MOVE_OUT_OF_BOUNDS){
        return "Position is out of bounds.";
    }
    else if(r == MOVE_SAME_SQUARE){
        return "Move to a different square.";
    }
    else if(r == MOVE_NO_PIECE){
        return "There is no piece at this position.";
    }
    else if(r == MOVE_NOT_YOUR_PIECE){
        return "This is not your piece.";
    }
    else if(r == MOVE_OWN_CAPTURE){
        return "You cannot capture your own piece.";
    }
    else if(r == MOVE_ILLEGAL_PATTERN){
        return "Invalid move for this piece.";
    }
    else if(r == MOVE_PATH_BLOCKED){
        return "There is a piece in the way.";
    }

    return "";
}

MoveResult Game::playMove(Position from, Position to){

    if(gameOver){
        return MOVE_ILLEGAL_PATTERN;
    }

    bool kingCaptured = false;
    char capturedSymbol = '.';

    MoveResult result = board.movePiece(from, to, currentPlayer,
                                       kingCaptured, capturedSymbol);

    // check if the move was valid
    if(result != MOVE_OK){
        return result;
    }

    // end the game if the king was captured
    if(kingCaptured){
        gameOver = true;
        winner = currentPlayer;
    }
    else{
        switchTurn();
    }

    return MOVE_OK;
}

void Game::run(){

    char grid[BOARD_SIZE][BOARD_SIZE];

    ui.showWelcome();
    ui.showInstructions();

    // continue playing until a king is captured
    while(!gameOver){

        board.toCharGrid(grid);
        
        ui.showBoard(grid);

        string name = colorName(currentPlayer);

        ui.showTurn(name);

        Position from;
        Position to;

        // check if the player wants to quit
        if(!ui.getMove(name, from, to)){
            cout << name << " quit the game. No winner." << endl;
            return;
        }

        // get the piece at the destination before moving
        char target = board.getSymbol(to);
        MoveResult result = playMove(from, to);

        if(result != MOVE_OK){
            ui.showError(errorMessage(result));
        }
        else if(target != '.'){
            ui.showCapture(name, target);
        }
    }

    // display the final board and winner
    board.toCharGrid(grid);
    ui.showBoard(grid);
    ui.showWinner(colorName(winner));
}