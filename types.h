#ifndef TYPES_H
#define TYPES_H


const int BOARD_SIZE = 5; 

enum Color{ 

    WHITE, 
    BLACK

};


struct Position{ 

    int row; 
    int col; 

}; 


struct Move{ 

    Position from;
    Position to; 

};

#endif