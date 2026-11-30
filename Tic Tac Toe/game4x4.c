#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "board.h"
#include "easy4x4.h"
#include "medium4x4.h"
#include "tough4x4.h"
#include "game4x4.h"

// Game for 4x4 board
void game_4x4(int game_mode, int difficulty){

    Board game;

    int player = 1, position, row, col;
    char winner;
    GameStatus status = GAME_IN_PROGRESS;

    board_init(&game, 4);  //initialises board

    do{
        board_print(&game);
        char symbol = (player == 1) ? 'X' : 'O';

        if(game_mode == 1){
            printf("Player %d, enter position: ", player);
            scanf("%d", &position);
        }
        else{
            if(player == 1){    // If it is players turn, get position input
                printf("Your turn, enter a number: ");
                scanf("%d", &position);
            }
            else{  //If computer's turn, get position
                printf("Computer's move now...");

                //Checking which difficulty level
                if(difficulty == 1)
                    position = easy4x4(&game);       //easy

                else if(difficulty == 2)
                    position = medium4x4(&game);     //medium

                else if(difficulty == 3)
                    position = tough4x4(&game);   //tough
                printf("Computer selected position: %d", position);
            }
        }
        //validating input
        int valid_position = (board_pos_to_rc(&game, position, &row, &col));

        if(valid_position == 1){
                if(board_place(&game, row, col, symbol) == MOVE_OK){
                    status = board_status(&game, symbol);

                    if(status == GAME_IN_PROGRESS){
                        if(player == 1)
                            player = 2;
                        else
                            player = 1;
                    }
                }
                else
                    printf("\nInvalid input!");

        }
    }while(status == GAME_IN_PROGRESS);

    board_print(&game);

    if(status == GAME_WIN)
        printf("Player %d wins!", player);

    else
        printf("Game draw!");
}

