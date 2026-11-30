#include <stdlib.h>
#include <time.h>

#include "easy4x4.h"
#include "board - Copy.h"
#include "medium4x4.h"
#include "tough3x3.h"

//Checks if the player has a winning move
int winning_move(Board *b, int pos, char player){
    int row, col;

    board_pos_to_rc(b, pos, &row, &col);

    if(b->cells[row][col] == EMPTY_CELL){
        b->cells[row][col] = player; //temporarilly place symbol

        if(board_check_win(b, player)){
            b->cells[row][col] = EMPTY_CELL; //retract move
            return 1;
        }

        b->cells[row][col] = EMPTY_CELL;//retract move
    }

    return 0;
}


//Blocks player's winning move
int medium4x4(Board *b){

    for(int i = 1; i <= 16; i++){

        if(winning_move(b, i, player_symbol))
            return i;
    }

    return easy4x4(b);  //if there is no close wins by player, return random move
}
