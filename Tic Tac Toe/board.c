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

    b_size  = size;
    b_moves = 0;

    for (r = 0; r < MAX_SIZE; r++) {
        for (c = 0; c < MAX_SIZE; c++) {
            b_cells[r][c] = EMPTY_CELL;
        }
    }
    return 1;
}

//Display
void board_print(const Board *b)
{
    int r; \\rows
    int c; \\columns
    int n;

    printf("\n");
    for (r = 0; r < b_size; r++) {
        for (c = 0; c < b_size; c++) {
            if (b_cells[r][c] == EMPTY_CELL) {
                n = r * b_size + c + 1;      
                printf(" %2d ", n);
            } else {
                printf("  %c ", b_cells[r][c]);
            }
            if (c < b_size - 1) printf("|");
        }
        printf("\n");
        if (r < b_size - 1) {
            for (c = 0; c < b_size; c++) {
                printf("----");
                if (c < b_size - 1) printf("+");
            }
            printf("\n");
        }
    }
    printf("\n");
}

//Moves
int board_pos_to_rc(const Board *b, int pos, int *row, int *col)
{
    if (pos < 1 || pos > b_size * b_size) {
        return 0;
    }
    *row = (pos - 1) / b_size;
    *col = (pos - 1) % b_size;
    return 1;
}

MoveResult board_validate_move(const Board *b, int row, int col)
{
    if (row < 0 || row >= b_size || col < 0 || col >= b_size) {
        return MOVE_OUT_OF_RANGE;
    }
    if (b_cells[row][col] != EMPTY_CELL) {
        return MOVE_OCCUPIED;
    }
    return MOVE_OK;
}

MoveResult board_place(Board *b, int row, int col, char player)
{
    MoveResult res = board_validate_move(b, row, col);

    if (res == MOVE_OK) {
        b_cells[row][col] = player;
        b_moves++;
    }
    return res;
}

//Win or draw checks
int board_check_rows(const Board *b, char player)
{
    int r;
    int c;
    int full;

    for (r = 0; r < b_size; r++) {
        full = 1;
        for (c = 0; c < b_size; c++) {
            if (b_cells[r][c] != player) { full = 0; break; }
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

    for (c = 0; c < b_size; c++) {
        full = 1;
        for (r = 0; r < b_size; r++) {
            if (b_cells[r][c] != player) { full = 0; break; }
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

    for (i = 0; i < b_size; i++) {
        if (b_cells[i][i] != player)                  main_diag = 0;
        if (b_cells[i][b_size - 1 - i] != player)    anti_diag = 0;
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
    return b_moves >= b_size * b_size;
}

GameStatus board_status(const Board *b, char player)
{
    if (board_check_win(b, player)) return GAME_WIN;   
    if (board_is_full(b))           return GAME_DRAW;
    return GAME_IN_PROGRESS;
}
