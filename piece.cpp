#include "piece.h"


Piece::Piece(Color color) : color_(color){ 

}

Color Piece::getColor() const{ 
    return color_;
}

// No need for destructor b/c already implemented in header file