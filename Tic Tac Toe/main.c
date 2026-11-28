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


/*
    Function to return status 1 for game over with a success,
    -1 for game in progress & 0 for game over & draw situation.
*/


// ************* GAME DISPLAY **************

void game() // Function to draw the player's game board along with their input
{
    printf("\n\n\tTic Tac Toe\n\n");
    printf("Player 1 (X)  -  Player 2 (O)\n\n");
    printf("\n");

    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c\n", num[1], num[2], num[3]);
    printf("_____|_____|_____\n");
    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c\n", num[4], num[5], num[6]);
    printf("_____|_____|_____\n");
    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c\n", num[7], num[8], num[9]);
    printf("     |     |     \n\n");
}


// ************* MAIN **************

int main()
{
    srand(time(NULL)); //for generating random moves

    int player = 1, ch, i, game_mode, difficulty;
    char m;

    printf("Select Game Mode: ");
    printf("\n1. Player vs Player");
    printf("\n2. Player vs Computer\n");

    printf("\nEnter choice: ");
    scanf("%d", &game_mode);

    if(game_mode == 2){
        printf("\nPlease select game difficulty (1. Easy, 2. Medium, 3. Tough): ");
        scanf("%d", &difficulty);
    }

    do
    {
        game();
        char winner;

        player = (player % 2) ? 1 : 2;

        if(game_mode == 1){
            printf("Player %d, enter a number: ", player);
            scanf("%d", &ch);
        }

        else{
            if(player == 1){    // If it is players turn, get position input
                printf("Your turn, enter a number: ");
                scanf("%d", &ch);
            }
            else{  //If computer's turn, get random position
                printf("Computer's move now...");

                //Checking which difficulty level
                if(difficulty == 1)
                    ch = easy();       //easy

                else if(difficulty == 2)
                    ch = medium();     //medium

                else if(difficulty == 3)
                    ch = best_move();   //tough

                printf("Computer selected position %d\n", ch);
                _sleep(1000);   //wait 1s
            }
        }

        m = (player == 1) ? 'X' : 'O';

        if (ch == 1 && num[1] == '1')
            num[1] = m;
        else if (ch == 2 && num[2] == '2')
            num[2] = m;
        else if (ch == 3 && num[3] == '3')
            num[3] = m;
        else if (ch == 4 && num[4] == '4')
            num[4] = m;
        else if (ch == 5 && num[5] == '5')
            num[5] = m;
        else if (ch == 6 && num[6] == '6')
            num[6] = m;
        else if (ch == 7 && num[7] == '7')
            num[7] = m;
        else if (ch == 8 && num[8] == '8')
            num[8] = m;
        else if (ch == 9 && num[9] == '9')
            num[9] = m;
        else
        {
            printf("Invalid move ");
            player--;
            while (getchar() != '\n'); //Forget what was typed
            _sleep(900); //wait 900ms
        }
        i = win(&winner);
        player++;

    } while (i == -1);

    game();

    if (i == 1)
        printf("==> Player %d wins!\n", --player);
    else
        printf("==> Game draw\n");

    getchar(); // Wait for user input before exiting
    return 0;
}
