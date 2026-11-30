#include <stdio.h>
#include "board.h"

//Setup
int board_init(Board *b, int size)
{
    int r;
    int c;

    if (b == NULL || size < MIN_SIZE || size > MAX_SIZE) {
        return 0;
    }

    b->size  = size;
    b->moves = 0;

    for (r = 0; r < MAX_SIZE; r++) {
        for (c = 0; c < MAX_SIZE; c++) {
            b->cells[r][c] = EMPTY_CELL;
        }
    }
    return 1;
}

//Display
void board_print(const Board *b)
{
    int r; //rows
<<<<<<< Updated upstream
    int c; //columns
=======
    int c; columns
>>>>>>> Stashed changes
    int n;

    if (b == NULL) {
        return;
    }

    printf("\n");
    for (r = 0; r < b->size; r++) {
        for (c = 0; c < b->size; c++) {
            if (b->cells[r][c] == EMPTY_CELL) {
<<<<<<< Updated upstream
                n = r * b->size + c + 1;
=======
                n = r * b->size + c + 1;      
>>>>>>> Stashed changes
                printf(" %2d ", n);
            } else {
                printf("  %c ", b->cells[r][c]);
            }
            if (c < b->size - 1) printf("|");
        }
        printf("\n");
        if (r < b->size - 1) {
            for (c = 0; c < b->size; c++) {
                printf("----");
                if (c < b->size - 1) printf("+");
            }
            printf("\n");
        }
    }
    printf("\n");
}

//Moves
int board_pos_to_rc(const Board *b, int pos, int *row, int *col)
{
<<<<<<< Updated upstream
    if (pos < 1 || pos > b->size * b->size) {
        return 0;
    }
=======
    if (b == NULL || row == NULL || col == NULL) {
        return 0;
    }
    if (pos < 1 || pos > b->size * b->size) {
        return 0;
    }
>>>>>>> Stashed changes
    *row = (pos - 1) / b->size;
    *col = (pos - 1) % b->size;
    return 1;
}

MoveResult board_validate_move(const Board *b, int row, int col)
{
<<<<<<< Updated upstream
=======
    if (b == NULL) {
        return MOVE_INVALID;
    }
>>>>>>> Stashed changes
    if (row < 0 || row >= b->size || col < 0 || col >= b->size) {
        return MOVE_OUT_OF_RANGE;
    }
    if (b->cells[row][col] != EMPTY_CELL) {
        return MOVE_OCCUPIED;
    }
    return MOVE_OK;
}

MoveResult board_place(Board *b, int row, int col, char player)
{
    MoveResult res; 
    
    if (b == NULL || (player != PLAYER_X && player != PLAYER_O)) {
        return MOVE_INVALID;
    }

    res= board_validate_move(b, row, col);

    if (res == MOVE_OK) {
        b->cells[row][col] = player;
        b->moves++;
    }
    return res;
}

//Win or draw checks
int board_check_rows(const Board *b, char player)
{
    int r;
    int c;
    int full;

    for (r = 0; r < b->size; r++) {
        full = 1;
        for (c = 0; c < b->size; c++) {
            if (b->cells[r][c] != player) { full = 0; break; }
        }
        if (full) return 1;
    }
    return 0;
}

int board_check_cols(const Board *b, char player)
{
    int r;
    int c;
    int full;

<<<<<<< Updated upstream
    for (c = 0; c < b->size; c++) {
        full = 1;
        for (r = 0; r < b->size; r++) {
=======
    if (b == NULL) return 0;

    for (c = 0; c < b->size; c++) {
        full = 1;
        for (r = 0; r < b_size; r++) {
>>>>>>> Stashed changes
            if (b->cells[r][c] != player) { full = 0; break; }
        }
        if (full) return 1;
    }
    return 0;
}

int board_check_diagonals(const Board *b, char player)
{
    int i;
    int main_diag = 1;
    int anti_diag = 1;

<<<<<<< Updated upstream
=======
    if (b == NULL) return 0;

>>>>>>> Stashed changes
    for (i = 0; i < b->size; i++) {
        if (b->cells[i][i] != player)                  main_diag = 0;
        if (b->cells[i][b->size - 1 - i] != player)    anti_diag = 0;
    }
    return main_diag || anti_diag;
}

int board_check_win(const Board *b, char player)
{
    return board_check_rows(b, player)
        || board_check_cols(b, player)
        || board_check_diagonals(b, player);
}

int board_is_full(const Board *b)
{
<<<<<<< Updated upstream
=======
    if (b == NULL) return 0;
>>>>>>> Stashed changes
    return b->moves >= b->size * b->size;
}

GameStatus board_status(const Board *b, char player)
{
    if (board_check_win(b, player)) return GAME_WIN;
    if (board_is_full(b))           return GAME_DRAW;
    return GAME_IN_PROGRESS;
}
