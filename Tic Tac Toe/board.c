
   //board.c - Board and game rules for Tic-Tac-Toe (3x3 and 4x4)
   //Member 1: Board & Game Rules

   //A win needs a complete line: 3 in a row on 3x3, 4 in a row on 4x4.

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

    // Clear the whole array so unused cells are never wasted //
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
    int r;
    int c;
    int n;

    printf("\n");
    for (r = 0; r < b->size; r++) {
        for (c = 0; c < b->size; c++) {
            if (b->cells[r][c] == EMPTY_CELL) {
                n = r * b->size + c + 1;      //show cell number//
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

//Move handling
int board_pos_to_rc(const Board *b, int pos, int *row, int *col)
{
    if (pos < 1 || pos > b->size * b->size) {
        return 0;
    }
    *row = (pos - 1) / b->size;
    *col = (pos - 1) % b->size;
    return 1;
}

MoveResult board_validate_move(const Board *b, int row, int col)
{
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
    MoveResult res = board_validate_move(b, row, col);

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

    for (c = 0; c < b->size; c++) {
        full = 1;
        for (r = 0; r < b->size; r++) {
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
    return b->moves >= b->size * b->size;
}

GameStatus board_status(const Board *b, char player)
{
    if (board_check_win(b, player)) return GAME_WIN;   //win beats draw//
    if (board_is_full(b))           return GAME_DRAW;
    return GAME_IN_PROGRESS;
}
