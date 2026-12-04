#include "board.h"
#include "pieces.h"

#include <cstdlib>
#include <cctype>

static Position makePos(int row, int col){

    Position p;
    p.row = row;
    p.col = col;
    return p;
}

// initialize all positions to nullptr
Board::Board(){

    for(int r = 0; r < BOARD_SIZE; r++){

        for(int c = 0; c < BOARD_SIZE; c++){

            grid[r][c] = nullptr;
        }
    }
}

Board::~Board(){
    clear();
}

// delete all the pieces on the board
void Board::clear(){

    for(int r = 0; r < BOARD_SIZE; r++){

        for(int c = 0; c < BOARD_SIZE; c++){
            delete grid[r][c];
            grid[r][c] = nullptr;
        }
    }
}

// set up the 5x5 board with each piece in its starting position
void Board::setup(){
    clear();

    // black pieces
    grid[0][0] = new Rook(BLACK);
    grid[0][1] = new Knight(BLACK);
    grid[0][2] = new King(BLACK);
    grid[0][3] = new Bishop(BLACK);
    grid[0][4] = new Rook(BLACK);

    // white pieces
    grid[4][0] = new Rook(WHITE);
    grid[4][1] = new Knight(WHITE);
    grid[4][2] = new King(WHITE);
    grid[4][3] = new Bishop(WHITE);
    grid[4][4] = new Rook(WHITE);

    // place the pawns
    for(int c = 0; c < BOARD_SIZE; c++){
        grid[1][c] = new Pawn(BLACK);
        grid[3][c] = new Pawn(WHITE);
    }
}

void Board::placePiece(Piece* p, Position pos){
    if(!inBounds(pos)){

        delete p;
        return;

    }

    if(grid[pos.row][pos.col] != p){

        delete grid[pos.row][pos.col];
    }

    grid[pos.row][pos.col] = p;
}

// make sure the position is within the board
bool Board::inBounds(Position pos) const{
    if(pos.row < 0 || pos.row >= BOARD_SIZE){

        return false;
    }

    if(pos.col < 0 || pos.col >= BOARD_SIZE){

        return false;
    }

    return true;
}

bool Board::isEmpty(Position pos) const{

    return getPiece(pos) == nullptr;
}

Piece* Board::getPiece(Position pos) const{

    if(!inBounds(pos)){

        return nullptr;
    }

    return grid[pos.row][pos.col];
}

// return a period if there is no piece
char Board::getSymbol(Position pos) const{

    Piece* p = getPiece(pos);

    if(p == nullptr){

        return '.';

    }

    return p -> getSymbol();
}

// convert the pieces into characters to display the board
void Board::toCharGrid(char out[BOARD_SIZE][BOARD_SIZE]) const{
    for(int r = 0; r < BOARD_SIZE; r++){
        for(int c = 0; c < BOARD_SIZE; c++){
            out[r][c] = getSymbol(makePos(r, c));
        }
    }
}

bool Board::isKing(const Piece* p){
    if(p == nullptr){
        return false;
    }

    return std::toupper(p->getSymbol()) == 'K';
}

bool Board::isPawn(const Piece* p){

    if(p == nullptr){

        return false;
    }

    return std::toupper(p->getSymbol()) == 'P';
}

// check if there are any pieces between the starting and ending positions
bool Board::isPathClear(Position from, Position to) const{

    int dr = to.row - from.row;
    int dc = to.col - from.col;

    bool straight = false;
    bool diagonal = false;

    if((dr == 0 && dc != 0) || (dc == 0 && dr != 0)){

        straight = true;
    }

    if(dr != 0 && std::abs(dr) == std::abs(dc)){

        diagonal = true;
    }

    // knights do not need a clear path
    if(!straight && !diagonal){

        return true;
    }

    int stepR = 0;
    int stepC = 0;

    // determine which direction to move in
    if(dr > 0){

        stepR = 1;

    }
    else if(dr < 0){

        stepR = -1;
    }

    if(dc > 0){

        stepC = 1;

    }
    else if(dc < 0){

        stepC = -1;

    }

    int r = from.row + stepR;
    int c = from.col + stepC;

    // go through each position until we reach the destination
    while(r != to.row || c != to.col){

        if(grid[r][c] != nullptr){
            return false;
        }

        r += stepR;
        c += stepC;
    }

    return true;
}

bool Board::isPawnMoveLegal(Position from, Position to, Color player) const{

    Piece* pawn = getPiece(from);

    if(pawn == nullptr || !pawn->isValidMove(from, to)){

        return false;
    }

    Piece* target = getPiece(to);

    // a pawn can only move forward if the position is empty
    if(from.col == to.col){

        return target == nullptr;
    }

    // a pawn can move diagonally to capture an opponent's piece
    return target != nullptr && target->getColor() != player;
}

// check all the conditions before moving a piece
MoveResult Board::validateMove(Position from, Position to, Color player) const{

    if(!inBounds(from) || !inBounds(to)){
        return MOVE_OUT_OF_BOUNDS;
    }

    if(from.row == to.row && from.col == to.col){
        return MOVE_SAME_SQUARE;
    }

    Piece* mover = getPiece(from);

    if(mover == nullptr){
        return MOVE_NO_PIECE;
    }

    if(mover->getColor() != player){
        return MOVE_NOT_YOUR_PIECE;
    }

    Piece* target = getPiece(to);

    if(target != nullptr && target->getColor() == player){
        return MOVE_OWN_CAPTURE;
    }

    // pawns have different rules when capturing pieces
    if(isPawn(mover)){
        if(!isPawnMoveLegal(from, to, player)){

            return MOVE_ILLEGAL_PATTERN;
        }
    }
    else if(!mover->isValidMove(from, to)){

        return MOVE_ILLEGAL_PATTERN;
    }

    if(!isPathClear(from, to)){

        return MOVE_PATH_BLOCKED;
    }

    return MOVE_OK;
}

MoveResult Board::movePiece(Position from, Position to, Color player, bool& kingCaptured, char& capturedSymbol){
    
    kingCaptured = false;
    capturedSymbol = '.';

    // make sure the move is valid first
    MoveResult result = validateMove(from, to, player);

    if(result != MOVE_OK){

        return result;
    }

    Piece* target = grid[to.row][to.col];

    // check if a piece is being captured
    if(target != nullptr){

        capturedSymbol = target->getSymbol();
        kingCaptured = isKing(target);
        delete target;

    }

    // move the piece to the new position
    grid[to.row][to.col] = grid[from.row][from.col];

    // the original position is now empty
    grid[from.row][from.col] = nullptr;

    return MOVE_OK;
}