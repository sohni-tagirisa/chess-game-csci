#ifndef PIECE_H 
#define PIECE_H 


#include "types.h"


class Piece{ 

    protected: 
        Color color_; 


    public: 
        Piece(Color color); 
        virtual ~Piece() {}

        Color getColor() const; 

        virtual char getSymbol() const = 0; 

        virtual bool isValidMove(Position from, Position to) const = 0; 


};

#endif