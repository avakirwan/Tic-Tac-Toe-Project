//test_board.c - Unit tests for board.c
//Build: gcc -Wall -Wextra -g board.c test_board.c -o test_board

#include <stdio.h>
#include "board.h"

static int passed = 0;
static int failed = 0;

static void check(const char *name, int cond)
{
    if (cond) { printf("PASS: %s\n", name); passed++; }
    else      { printf("FAIL: %s\n", name); failed++; }
}

//Place a list of moves for one player//
static void put(Board *b, char p, int n, const int rc[][2])
{
    int i;
    for (i = 0; i < n; i++) board_place(b, rc[i][0], rc[i][1], p);
}

int main(void)
{
    Board b;
    int row;
    int col;

    //Initialisation//
    check("init 3x3", board_init(&b, 3) && b.size == 3 && b.moves == 0);
    check("init 4x4", board_init(&b, 4) && b.size == 4 && b.moves == 0);
    check("init rejects size 2", board_init(&b, 2) == 0);
    check("init rejects size 5", board_init(&b, 5) == 0);

    //Move validation (3x3)//
    board_init(&b, 3);
    check("valid move OK",        board_validate_move(&b, 1, 1) == MOVE_OK);
    check("row -1 out of range",  board_validate_move(&b, -1, 0) == MOVE_OUT_OF_RANGE);
    check("col 3 out of range",   board_validate_move(&b, 0, 3) == MOVE_OUT_OF_RANGE);
    board_place(&b, 1, 1, 'X');
    check("occupied cell rejected", board_place(&b, 1, 1, 'O') == MOVE_OCCUPIED);
    check("rejected move keeps board", b.cells[1][1] == 'X' && b.moves == 1);

    //4x4 accepts index 3 but 3x3 does not//
    board_init(&b, 4);
    check("4x4 accepts (3,3)", board_validate_move(&b, 3, 3) == MOVE_OK);
    check("4x4 rejects (4,0)", board_validate_move(&b, 4, 0) == MOVE_OUT_OF_RANGE);

    //Position conversion//
    board_init(&b, 3);
    check("pos 1 -> (0,0)", board_pos_to_rc(&b, 1, &row, &col) && row == 0 && col == 0);
    check("pos 9 -> (2,2)", board_pos_to_rc(&b, 9, &row, &col) && row == 2 && col == 2);
    check("pos 10 invalid on 3x3", board_pos_to_rc(&b, 10, &row, &col) == 0);
    check("pos 0 invalid", board_pos_to_rc(&b, 0, &row, &col) == 0);

    //3x3 wins//
    {
        const int r[3][2] = {{1,0},{1,1},{1,2}};
        board_init(&b, 3); put(&b, 'X', 3, r);
        check("3x3 row win", board_check_rows(&b, 'X') && board_check_win(&b, 'X'));
        check("3x3 row win not for O", !board_check_win(&b, 'O'));
    }
    {
        const int c[3][2] = {{0,2},{1,2},{2,2}};
        board_init(&b, 3); put(&b, 'O', 3, c);
        check("3x3 column win", board_check_cols(&b, 'O'));
    }
    {
        const int d[3][2] = {{0,0},{1,1},{2,2}};
        board_init(&b, 3); put(&b, 'X', 3, d);
        check("3x3 main diagonal win", board_check_diagonals(&b, 'X'));
    }
    {
        const int d[3][2] = {{0,2},{1,1},{2,0}};
        board_init(&b, 3); put(&b, 'X', 3, d);
        check("3x3 anti diagonal win", board_check_diagonals(&b, 'X'));
    }
    {
        const int two[2][2] = {{0,0},{0,1}};
        board_init(&b, 3); put(&b, 'X', 2, two);
        check("3x3 two in a row is not a win", !board_check_win(&b, 'X'));
    }

    //4x4 wins (need all 4)//
    {
        const int three[3][2] = {{0,0},{0,1},{0,2}};
        board_init(&b, 4); put(&b, 'X', 3, three);
        check("4x4 three in a row is not a win", !board_check_win(&b, 'X'));
        board_place(&b, 0, 3, 'X');
        check("4x4 row win", board_check_rows(&b, 'X'));
    }
    {
        const int c[4][2] = {{0,3},{1,3},{2,3},{3,3}};
        board_init(&b, 4); put(&b, 'O', 4, c);
        check("4x4 column win", board_check_cols(&b, 'O'));
    }
    {
        const int d[4][2] = {{0,0},{1,1},{2,2},{3,3}};
        board_init(&b, 4); put(&b, 'X', 4, d);
        check("4x4 main diagonal win", board_check_diagonals(&b, 'X'));
    }
    {
        const int d[4][2] = {{0,3},{1,2},{2,1},{3,0}};
        board_init(&b, 4); put(&b, 'O', 4, d);
        check("4x4 anti diagonal win", board_check_diagonals(&b, 'O'));
    }

    //Draw (3x3)//
    {
        // X O X
        // X O O
        // O X X   -> full, no winner //
        const int xs[5][2] = {{0,0},{0,2},{1,0},{2,1},{2,2}};
        const int os[4][2] = {{0,1},{1,1},{1,2},{2,0}};
        board_init(&b, 3);
        put(&b, 'X', 5, xs); put(&b, 'O', 4, os);
        check("3x3 board full", board_is_full(&b));
        check("3x3 draw detected", board_status(&b, 'X') == GAME_DRAW);
    }

    //Status//
    board_init(&b, 3);
    board_place(&b, 0, 0, 'X');
    check("status in progress", board_status(&b, 'X') == GAME_IN_PROGRESS);

    {
        // Win on the very last move must be WIN, not DRAW
        //  X X X
        //  O O X
        //  O X O //
        const int xs[5][2] = {{0,0},{0,1},{0,2},{1,2},{2,1}};
        const int os[4][2] = {{1,0},{1,1},{2,0},{2,2}};
        board_init(&b, 3);
        put(&b, 'O', 4, os); put(&b, 'X', 5, xs);
        check("win on last move beats draw", board_status(&b, 'X') == GAME_WIN);
    }

    //Display test//
    board_init(&b, 4);
    board_place(&b, 0, 0, 'X');
    board_place(&b, 1, 1, 'O');
    board_print(&b);

    printf("\nResults: %d passed, %d failed\n", passed, failed);
    return failed ? 1 : 0;
}
