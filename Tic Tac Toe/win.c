#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "easy3x3.h"
#include "medium3x3.h"
#include "tough3x3.h"
#include "win.h"


int win(char *winner) //pointer checks which symbol has won, X or O
{
    if (num[1] == num[2] && num[2] == num[3]){
        *winner = num[1]; //Puts the character that won into the pointer winner
        return 1;
    }
    else if (num[4] == num[5] && num[5] == num[6]){
        *winner = num[4];
        return 1;
    }
    else if (num[7] == num[8] && num[8] == num[9]){
        *winner = num[7];
        return 1;
    }
    else if (num[1] == num[4] && num[4] == num[7]){
        *winner = num[1];
        return 1;
    }
    else if (num[2] == num[5] && num[5] == num[8]){
        *winner = num[2];
        return 1;
    }
    else if (num[3] == num[6] && num[6] == num[9]){
        *winner = num[3];
        return 1;
    }
    else if (num[1] == num[5] && num[5] == num[9]){
        *winner = num[1];
        return 1;
    }
    else if (num[3] == num[5] && num[5] == num[7]){
        *winner = num[3];
        return 1;
    }
    else if (num[1] != '1' && num[2] != '2' && num[3] != '3'
             && num[4] != '4' && num[5] != '5' && num[6] != '6'
             && num[7] != '7' && num[8] != '8' && num[9] != '9')
        return 0;
    else
        return -1;
}

