#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "easy3x3.h"
#include "medium3x3.h"
#include "tough3x3.h"
#include "win.h"
#include "board.h"

void display_game() // Function to draw the player's game board along with their input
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

void game_3x3(int game_mode, int difficulty){
    int player = 1, ch, i;
    char m;

    do
        {
            display_game();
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
                        ch = tough();   //tough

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

        display_game();

        if (i == 1)
            printf("==> Player %d wins!\n", --player);
        else
            printf("==> Game draw\n");

        getchar(); // Wait for user input before exiting
}
