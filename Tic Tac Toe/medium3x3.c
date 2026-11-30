#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "easy3x3.h"
#include "medium3x3.h"
#include "tough3x3.h"
#include "win.h"

//Checks if the player has a winning move and blocks it
int medium(){
    char winner; //stores winning symbol

    for(int i = 1; i <= 9; i++){

        if(num[i] == '1' + (i - 1)){
                num[i] = player_symbol;//temporarilly places player's symbol

                if(win(&winner) == 1){  //check if player will win
                    num[i] = '1' + (i - 1);  //reset position if so

                    return i;  //blocking the player's winning move
                }

                num[i] = '1' + (i - 1);  //reset position if no win
        }
    }
    return easy();  //if there is no close wins by player, return random move
}

