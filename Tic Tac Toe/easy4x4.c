#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "easy4x4.h"

//Selects a random position available on the board
int easy4x4(Board *b){
    int ch, row, col;

    do{
        ch = (rand() % 16) + 1; //random number between 1 and 16

        row = (ch - 1)/4; //converting to coordinates
        col = (ch - 1)%4;

    }while(b->cells[row][col]!= EMPTY_CELL); //check if the position is already used

    return ch; //return the random number

}


