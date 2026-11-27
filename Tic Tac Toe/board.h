   //board.h - Board and game rules for Tic-Tac-Toe (3x3 and 4x4)
   //Member 1: Board & Game Rules

#ifndef BOARD_H
#define BOARD_H

#define MIN_SIZE 3
#define MAX_SIZE 4
#define EMPTY_CELL ' '

//Result of placing a move//
typedef enum {
    MOVE_OK = 0,
    MOVE_OUT_OF_RANGE,   //row/col/position outside the board//
    MOVE_OCCUPIED        //cell already holds a mark//
} MoveResult;

//Condition of the game after a move//
typedef enum {
    GAME_IN_PROGRESS = 0,
    GAME_WIN,
    GAME_DRAW
} GameStatus;

//Board structure: replaces the old fixed 1D array.
//Only the top-left size x size part of cells[][] is used.
typedef struct {
    int  size;                          //3 or 4//
    int  moves;                         //number of marks placed so far//
    char cells[MAX_SIZE][MAX_SIZE];     //'X', 'O' or EMPTY_CELL//
} Board;

//Set up an empty board. Returns 1 on success, 0 if size is not 3 or 4.//
int board_init(Board *b, int size);

//Print the board with cell numbers (1..size*size) in empty cells.//
void board_print(const Board *b);

//Convert a 1-based cell number to 0-based row/col. Returns 1 if valid.//
int board_pos_to_rc(const Board *b, int pos, int *row, int *col);

//Check a move (0-based row/col) without changing the board.//
MoveResult board_validate_move(const Board *b, int row, int col);

//Validate and place a mark (0-based row/col). Board is unchanged on error.//
MoveResult board_place(Board *b, int row, int col, char player);

//Win checks: each returns 1 if `player` fills a whole line, else 0.//
int board_check_rows(const Board *b, char player);
int board_check_cols(const Board *b, char player);
int board_check_diagonals(const Board *b, char player);
int board_check_win(const Board *b, char player);

//Returns 1 if every cell is occupied.//
int board_is_full(const Board *b);

//Combined result after `player` has moved: WIN, DRAW or IN_PROGRESS.//
GameStatus board_status(const Board *b, char player);

#endif //BOARD_H//
