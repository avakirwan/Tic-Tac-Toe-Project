#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "tough4x4.h"
#include "tough3x3.h"
#include "board - Copy.h"


//Since the depth can't be too large, start looking at moves in this order
static int order[16] = {6, 7, 10, 11, 1, 4, 13, 16, 2, 3, 5, 8, 9, 12, 14, 15};

//Checks if board is full
int moves_left4x4(Board *b){
    if(board_is_full(b))
        return 0;

    else
        return 1;
}


//Checks the board for wins
int evaluate4x4(Board *b){
    if(board_check_win(b, computer_symbol)) //computer win
        return WIN_SCORE;

    else if(board_check_win(b, player_symbol)) //player win
        return -WIN_SCORE;

    else  //game in progress
        return 0;
}


//Scores each row, column and diagonal
int eval_line(Board *b, int r, int c, int dr, int dc){ // row, column, change row, change col
    int player = 0, computer = 0; //number of positions in a line each has

    for(int i = 0; i < b->size; i++){

        char cell = b->cells[r + i * dr][c + i * dc];

        if(cell == computer_symbol)
            computer++;

        else if(cell == player_symbol)
            player++;
    }

    //both symbols are in the line
    if(computer > 0 && player > 0)
        return 0;

    //computer has positions in the line
    if(computer == 1)
        return 1;

    if(computer == 2)
        return 5;

    if(computer == 3)
        return 25;

    //player has posiitions in the line
    if(player == 1)
        return -1;

    if(player == 2)
        return -5;

    if(player == 3)
        return -25;

    return 0;
}


//Scores the board based on how many positions are taken on each line
int heuristic(Board *b){
    int total = 0;

    for(int i = 0; i < b->size; i++){
        total += eval_line(b, i, 0, 0, 1); //row i
        total += eval_line(b, 0, i, 1, 0); //col i
    }
    total += eval_line(b, 0, 0, 1, 1); //diagonal
    total += eval_line(b, 0, b->size - 1, 1, -1); //anti diagonal

    return total;
}


//Evaluates all possible outcomes
int minimax4x4(Board *b, int depth, int turn){
    int score = evaluate4x4(b); //check if there is a win

    if(score == WIN_SCORE) //higher score the earlier computer wns
        return score - depth;

    else if(score == -WIN_SCORE) //lower score the later it wins
        return score + depth;

    else if(board_is_full(b)) //if game has ended
        return 0;

    if(depth == 6) //stop searching after 6 moves have been checked
        return heuristic(b);

    if(turn == 1){ //computer's turn
        int best = -1000;

        for(int i = 1; i <= 16; i++){
            int row, col;
            board_pos_to_rc(b, i, &row, &col);

            if(b->cells[row][col] == EMPTY_CELL){
                b->cells[row][col] = computer_symbol; //temporarilly place 'O'
                b->moves++;

                int value = minimax4x4(b, depth + 1, 0); //calls minimax for player's turn
                b->cells[row][col] = EMPTY_CELL; //retract move
                b->moves--;

                if(value > best)
                    best = value;
            }
        }
        return best;
    }

    else{ //player's turn
        int best = 1000;

        for(int i = 1; i <= 16; i++){
            int row, col;
            board_pos_to_rc(b, i, &row, &col);

            if(b->cells[row][col] == EMPTY_CELL){
                b->cells[row][col] = player_symbol; //temporarilly place 'X'
                b->moves++;

                int value = minimax4x4(b, depth + 1, 1);  //calls minimax for computer's turn
                b->cells[row][col] = EMPTY_CELL; //retract move
                b->moves--;

                if(value < best)
                    best = value;
            }
        }
        return best;
    }
}


//Selects what move to make
int tough4x4(Board *b){
    int score = -1000, row, col; //stores highest score found
    int move = 0; //stores best position

    for(int i = 0; i < 16; i++){
        int m = order[i]; //finds next position to check

        board_pos_to_rc(b, m, &row, &col);

        if(board_place(b, row, col, computer_symbol) == MOVE_OK){ //check if empty
            int move_val = minimax4x4(b, 1, 0); //find score
            b->cells[row][col] = EMPTY_CELL;
            b->moves--;

            if(move_val > score){
                score = move_val;
                move = m;
            }
        }
    }
    return move;
}



