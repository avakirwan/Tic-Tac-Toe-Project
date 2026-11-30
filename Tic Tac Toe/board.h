#ifndef BOARD_H
#define BOARD_H

#define MIN_SIZE 3
#define MAX_SIZE 4
#define EMPTY_CELL ' '

\\the players
#define PLAYER_X 'X'
#define PLAYER_O 'O'

//Result of a move
typedef enum {
    MOVE_OK = 0,
    MOVE_OUT_OF_RANGE,   
    MOVE_OCCUPIED,
    MOVE_INVALID       \\NULL board or player that is not X or O        
} MoveResult;

//Status of the game after a turn
typedef enum {
    GAME_IN_PROGRESS = 0,
    GAME_WIN,
    GAME_DRAW
} GameStatus;

//Board structure: Only the top-left size x size part of cells are used
typedef struct {
    int  size;                        
    int  moves;                         
    char cells[MAX_SIZE][MAX_SIZE];     
} Board;

//Set up an empty board: Returns 1 on success, 0 if size is not 3 or 4
int board_init(Board *b, int size);

void board_print(const Board *b);

int board_pos_to_rc(const Board *b, int pos, int *row, int *col);

MoveResult board_validate_move(const Board *b, int row, int col);

MoveResult board_place(Board *b, int row, int col, char player);

int board_check_rows(const Board *b, char player);
int board_check_cols(const Board *b, char player);
int board_check_diagonals(const Board *b, char player);
int board_check_win(const Board *b, char player);

int board_is_full(const Board *b);

GameStatus board_status(const Board *b, char player);

#endif 
