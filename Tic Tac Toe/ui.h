//Summary:
//ui.h - user interface (Member 3)
// Lists the screens and menus that ui.c has.

#include "board.h"//needs Board, MoveResult and GameStatus from member 1
#define max_name_length 21//names can be up to 20 characters (+1 for '\0')

//game modes:
#define mode_player_vs_player 1//player vs player
#define mode_player_vs_computer 2//player vs computer

//computer difficulty:
#define level_easy 1//random moves
#define level_medium 2//blocks the user
#define level_tough 3//hardest

//main menu options:
#define menu_single 1//single game
#define menu_tournament 2//tournament
#define menu_tutorial 3//how to play
#define menu_quit 4//quit

//everything about 1 player:
typedef struct {
    char name[max_name_length];//players name
    char mark;//'x' or 'o'
    int is_computer;//1 = computer, 0 = person
    int wins;//number of tournament wins
} Player;

//open and close the window:
void ui_init();//opens window
void ui_close();//closes window

//menus (each one returns the option clicked):
int ui_main_menu();//returns 1 to 4
int ui_ask_board_size();//returns 3 or 4
int ui_ask_game_mode();//returns 1 (player vs player) or 2 (player vs computer)
int ui_ask_difficulty();//returns 1, 2 or 3
int ui_ask_series_length();//returns 3,5 or 7

//username (letters, numbers and spaces only):
void ui_read_name(const char title[], char name[], const char default_name[]);

//game screens:
void ui_show_game_header(int game_number, int series_length, const Player *first_player, const Player *second_player);//game 1 out of 3 screen
int ui_ask_move(const Board *board, const Player *player);//returns square clicked
void ui_show_move_error(MoveResult result);//"already taken"
void ui_show_game_result(const Board *board, GameStatus status, const Player *winner);//win or draw

//tournament screens:
void ui_show_scoreboard(const Player *player1, const Player *player2, int draws, int games_played, int series_length);//shows the scores
void ui_show_tournament_winner(const Player *winner);//NULL means a draw

//how to play screen:
void ui_show_tutorial();
