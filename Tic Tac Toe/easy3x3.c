#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "easy3x3.h"
#include "tough3x3.h"

//Selects a random position available on the board
int easy(){
    int ch;

    do{
        ch = (rand()%9) + 1; //random number between 1 and 9

    }while(num[ch] != '1' + (ch - 1)); //check if the position is already used

    return ch; //return the random number
}

