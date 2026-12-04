#include "pieces.h"
#include <cstdlib> // need this to get the absolute value of an int

// Rook Constructor

Rook::Rook (Color color) : Piece(color){ 

}

// Get symbol

char Rook::getSymbol() const{ 
    

    if(color_ == WHITE){ 
        return 'R';
    }

    else{ 
        return 'r';
    }
}

// Validate movement 

bool Rook::isValidMove(Position from, Position to) const{ 


    int dr = to.row - from.row; //change in row 
    int dc = to.col - from.col; // change in col 

    // At least one coordinate must remain unchanged b/c a rook can only move hor or vert
    return (dr == 0 || dc == 0) && (dr!= 0 || dc != 0);
}

// Bishop moves diagonally, so much move the same number of rows and cols 

Bishop::Bishop(Color color): Piece(color){ 

}

char Bishop::getSymbol() const{ 
    

    if(color_ == WHITE){ 
        return 'B';
    }

    else{ 
        return 'b';
    }
}

bool Bishop::isValidMove(Position from, Position to)const{ 

    int dr = to.row - from.row; 
    int dc = to.col - from.col; 

    return std::abs(dr) == std::abs(dc) && dr != 0; 

    // the dr!= makes sure the bishop doesn't stay in place 
}


// Pawn, movement depends on its color

Pawn::Pawn(Color color) : Piece(color){ 

}

char Pawn::getSymbol() const{ 
    

    if(color_ == WHITE){ 
        return 'P';
    }

    else{ 
        return 'p';
    }
}



bool Pawn::isValidMove(Position from, Position to) const{ 

    int dr = to.row - from.row; 
    int dc = to.col - from.col; 

    int direction;

    if(color_ == WHITE){ 
    
        direction = -1; 
    }

    else{

        direction = 1; 
    }

    // Check if pawn moves one row foward
    if(dr != direction){ 
        return false; 
    }

    // Check if pawn moves straight or diagonal 
    if( dc == 0 || dc == 1 || dc == -1){ // 0 = forward, 1 = diagonal right, -1 = diagonal left
        return true; 
    }

    return false;

}

// Knight, moves in an L shape

Knight::Knight (Color color) : Piece(color){ 

}


char Knight::getSymbol() const{ 
    
// King uses K so we can use N 

    if(color_ == WHITE){ 
        return 'N';
    }

    else{ 
        return 'n';
    }
}


bool Knight::isValidMove(Position from, Position to) const{ 

    int dr = std::abs(to.row - from.row); 
    int dc = std::abs(to.col - from.col);

    if(dr == 2 && dc ==1){ 
        return true; 
    }

    if(dr == 1 && dc == 2){ 
        return true; 
    }

    return false;
}


// King moves one square in any direction

King::King (Color color) : Piece(color){ 

}

// Get symbol

char King::getSymbol() const{ 
    

    if(color_ == WHITE){ 
        return 'K';
    }

    else{ 
        return 'k';
    }
}


bool King::isValidMove(Position from, Position to) const{ 

    int dr = std::abs(to.row - from.row); 
    int dc = std::abs(to.col - from.col);

    // Make sure the king doesn't stay in place 
    
    if( dr == 0 && dc == 0){ 
        return false; 
    }

    // The king can move at most one row and one col 

    if(dr <= 1 && dc <= 1){ 
        return true;
    }

    return false;
    
}

