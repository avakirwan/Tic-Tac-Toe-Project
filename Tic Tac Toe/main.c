//Main.c - glue to the code
//Memeber 3
//SUmmary^

#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "board.h"
#include "easy3x3.h"  
#include "medium3x3.h" 
#include "tough3x3.h" 
#include "easy4x4.h"
#include "medium4x4.h"
#include "tough4x4.h"
#include "ui.h"

//connects the game to avas code.

//returns the square number the computer picks
int computer_get_move(const Board *board, char computer_mark, int difficulty)
{
    Board board_copy;
    int   position, row, column;

    board_copy.size  = board->size;//copy the size
    board_copy.moves = board->moves;//copy the number of moves
    for (row = 0; row < MAX_SIZE; row++) {//copy every square
        for (column = 0; column < MAX_SIZE; column++) {
            board_copy.cells[row][column] = board->cells[row][column];
        }
    }

    computer_symbol = computer_mark;
    player_symbol   = (computer_mark == 'X') ? 'O' : 'X';
    //3x3:
    if (board->size == 3) {
        num[0] = '0';//num[0] is not used
        for (position = 1; position <= 9; position++) {
            board_pos_to_rc(board, position, &row, &column);//square no. to row and column
            if (board->cells[row][column] == EMPTY_CELL) {//empty square
                num[position] = '0' + position;//store the number. eg. 5
            } else {// taken square:
                num[position] = board->cells[row][column];//store 'x' or 'o'
            }
        }
        if (difficulty == level_easy)   return easy();//random move
        if (difficulty == level_medium) return medium();//blocks the user
        return tough();//minimax
    }
    //4x4:
    if (difficulty == level_easy)   return easy4x4(&board_copy);//random move
    if (difficulty == level_medium) return medium4x4(&board_copy);//blocks the user
    return tough4x4(&board_copy);//minimax
}

//plays 1 game. x goes first
//returns 1 if first wins, 2 if second wins, 0 for a draw
int play_game(int board_size, Player *first_player, Player *second_player, int difficulty)
{
    Board board;//the game board
    Player *current_player = first_player;//whos turn it is (first starts)
    int position;//square chosen
    int row, column;//same square as row and column
    MoveResult result;
    GameStatus status = GAME_IN_PROGRESS;//win, draw or still playing

    board_init(&board, board_size);

    while (status == GAME_IN_PROGRESS) {

        if (current_player->is_computer) {
            position = computer_get_move(&board, current_player->mark, difficulty);//computer picks square
        } else {//users turn:
            position = ui_ask_move(&board, current_player);//waits for user input
        }

        if (board_pos_to_rc(&board, position, &row, &column) == 0) {//square pciked not valid
            result = MOVE_OUT_OF_RANGE;
        } else {//if valid square picked:
            result = board_place(&board, row, column, current_player->mark);//put it in
        }

        if (result != MOVE_OK) {//move not allowed
            ui_show_move_error(result);//show why
            continue;//if tries again
        }

        status = board_status(&board, current_player->mark);//check if win or draw

        if (status == GAME_IN_PROGRESS) {//game not over
            current_player = (current_player == first_player) ? second_player : first_player;//switch to other player
        }
    }

    if (status == GAME_WIN) {
        ui_show_game_result(&board, status, current_player);//show winner
        return (current_player == first_player) ? 1 : 2;//1 = 1st won, 2 = 2nd won
    }

    ui_show_game_result(&board, status, NULL);
    return 0;//0 = draw
}

//asks for board size, game mode, difficulty, names
void setup_match(int *board_size, int *difficulty, Player *player1, Player *player2)
{
    int mode;//1 = player vs player, 2 = player vs computer

    *board_size = ui_ask_board_size();
    mode  = ui_ask_game_mode();

    *difficulty = level_easy;//default
    if (mode == mode_player_vs_computer) {
        *difficulty = ui_ask_difficulty();//ask what difficulty
    }

    ui_read_name("Player 1 name", player1->name, "Player 1");//player 1 types a name
    player1->is_computer = 0;//player 1 is person
    player1->wins = 0;//no wins

    if (mode == mode_player_vs_player) {//2 users (no computer)
        ui_read_name("Player 2 name", player2->name, "Player 2");//player 2 types a name
        player2->is_computer = 0;
    } else {//player vs computer
        strcpy(player2->name, "Computer");//name computer "computer"
        player2->is_computer = 1;//player 2 is computer unless otherwise
    }
    player2->wins = 0;
}

//menu option 1: one game
void play_single_game()
{
    Player player1, player2;//2 users
    int board_size, difficulty;//board size and difficulty

    setup_match(&board_size, &difficulty, &player1, &player2);//asks all questions

    player1.mark = 'X';//player 1 is x (goes first)
    player2.mark = 'O';//player 2 is o
    play_game(board_size, &player1, &player2, difficulty);//play the game
}

//program start:
int main()
{
    int choice;//main menu option clicked

    srand(time(NULL));//makes computers moves random each game
    ui_init();//game window

    do {//repeat until quit is clicked
        choice = ui_main_menu();//show the main menu

        switch (choice) {
            case menu_single://1. single game
                play_single_game();
                break;
            case menu_tutorial://2. how to play
                ui_show_tutorial();
                break;
            case menu_quit://3. quit
                break;
        }
    } while (choice != menu_quit);//stop when quit is clicked

    ui_close();
    return 0;
}
