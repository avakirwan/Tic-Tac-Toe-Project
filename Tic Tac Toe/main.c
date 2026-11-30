/*
    C Tic Tac Toe Game
    Original Author: Vibhutesh Kumar Singh
    Adapted from C++ to C by Vibhutesh Kumar Singh
    Original Version Written in November 2013
    Source: http://cncpp.divilabs.com/2013/11/c-tic-tac-toe-game-project-with-source.html
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "easy3x3.h"
#include "medium3x3.h"
#include "tough3x3.h"
#include "win.h"
#include "board - Copy.h"
#include "easy4x4.h"
#include "medium4x4.h"
#include "game4x4.h"
#include "game3x3.h"


int main()
{
    srand(time(NULL)); //for generating random moves

    int game_mode, difficulty, board_size;

    printf("Select Game Mode: ");
    printf("\n1. Player vs Player");
    printf("\n2. Player vs Computer\n");

    printf("\nEnter choice: ");
    scanf("%d", &game_mode);

    printf("\nSelect Board Size: ");
    printf("\n1. 3x3");
    printf("\n2. 4x4\n");
    printf("\nEnter choice: ");
    scanf("%d", &board_size);

    if(game_mode == 2){
        printf("\nSelect game difficulty (1. Easy, 2. Medium, 3. Tough): ");
        scanf("%d", &difficulty);
    }

    if(board_size == 2){
        game_4x4(game_mode, difficulty);
        return 0;
    }

    if(board_size == 1){
        game_3x3(game_mode, difficulty);
        return 0;
    }
}
