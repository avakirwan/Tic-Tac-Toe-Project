#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "tough3x3.h"
#include "win.h"

char num[10] = {'0','1','2','3','4','5','6','7','8','9'};
char computer_symbol = 'O';
char player_symbol = 'X';


//Checks for any empty positions left on board
int moves_left(){
    for(int i = 1; i <= 9; i++){
        if(num[i]=='1'+(i-1)){
            return 1;
        }
    }
    return 0;
}

//Checks the board and returns score on who has won
int evaluate(){
    char winner; //stores X or O

    if(win(&winner) == 1){  //check which symbol has won
        if(winner == computer_symbol)
            return 10; //computer won

        else if(winner == player_symbol)
            return -10; //player won
    }
    return 0; //draw

}

/* Examines all possible moves and returns the best score.
   Depth is used for the computer to win as quick as possible.  */
int minimax(int depth, int turn){
    int score = evaluate();

    //check if game has ended
    if(score == 10)
        return score - depth;

    else if(score == -10)
        return score + depth;

    else if(moves_left() == 0)
        return 0;

    //Computer's turn: selects the move with highest score
    if(turn == 1){
        int best = -1000; //initialise at lowest score

        for(int i = 1; i <= 9; i++){

            if(num[i] == '1' + (i - 1)){   //check if position is empty
                num[i] =  computer_symbol;
                int value = minimax(depth +1, 0);
                num[i] = '1' + (i - 1); //retract move

                if(value > best) //use highest scoring move
                    best = value;
            }
        }
        return best;
    }

    //Player's turn: minimising score
    else{
        int best = 1000;

        for(int i = 1; i <= 9; i++){

            if(num[i] == '1' + (i - 1)){
                num[i] = player_symbol;
                int value = minimax(depth+1, 1);
                num[i] = '1' + (i - 1); //retract move

                if(value<best) //use the lowest scoring move
                    best=value;
            }
        }
        return best;
    }
}

//Checks all available positions and returns the highest score
int best_move(){
    int best_score = -1000, best_move = 0; //stores highest score & position of best move

    for(int i = 1; i <= 9; i++){

        if(num[i] == '1' + (i - 1)){
            num[i]= computer_symbol;
            int move_val = minimax(0,0); //find the score of move
            num[i] = '1' + (i - 1);

            if(move_val > best_score){ //update variables with best score & move
                best_score = move_val;
                best_move = i;
            }
        }
    }
    return best_move;
}

