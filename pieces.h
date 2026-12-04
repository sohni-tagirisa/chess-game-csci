#ifndef PIECES_H 
#define PIECES_H 


#include "piece.h"

class Pawn : public Piece{ 
    public: 
        Pawn(Color color); 
        char getSymbol() const override; 
        bool isValidMove(Position from, Position to) const override;

};
class Bishop : public Piece{
    
    public: 
        Bishop(Color color); 
        char getSymbol() const override; 
        bool isValidMove(Position from, Position to) const override;

};

class Knight : public Piece{ 
    
    public: 
        Knight(Color color); 
        char getSymbol() const override; 
        bool isValidMove(Position from, Position to) const override;

};


class Rook : public Piece{ 

    public: 
        Rook(Color color); 
        char getSymbol() const override; 
        bool isValidMove(Position from, Position to) const override; 
    
}; 

class King : public Piece{ 

    public: 
        King(Color color); 
        char getSymbol() const override; 
        bool isValidMove(Position from, Position to) const override;

};


#endif