#include <string.h>
#include "board.h"

void board_new_game(GameBoard *g, Difficulty d)
{
    memset(g, 0, sizeof *g); // por agora fica tudo a zero
    g->difficulty = d;
}

bool board_coord_from_chars(char row_letter, char col_digit, int *row, int *col)
{
    (void) row_letter; // ainda nao usado
    (void) col_digit;
    *row = 0;
    *col = 0;
    return false;
}

CellResult board_set_cell(GameBoard *g, int row, int col, unsigned int mask)
{
    (void) g;
    (void) row;
    (void) col;
    (void) mask;
    return CELL_OK;
}

bool board_is_fixed(const GameBoard *g, int row, int col)
{
    (void) g;
    (void) row;
    (void) col;
    return false;
}

void board_reset(GameBoard *g)
{
    (void) g;
}

int board_count_bits(unsigned int mask)
{
    (void) mask;
    return 0;
}

int board_single_value(unsigned int mask)
{
    (void) mask;
    return 0;
}

int board_check(const GameBoard *g, int *bad_row, int *bad_col)
{
    (void) g;
    *bad_row = 0;
    *bad_col = 0;
    return 0;
}

bool board_is_solved(const GameBoard *g)
{
    (void) g;
    return false;
}

const char *board_difficulty_name(Difficulty d)
{
    (void) d;
    return "easy";
}

bool board_difficulty_from_name(const char *name, Difficulty *d)
{
    (void) name;
    *d = DIFF_EASY;
    return false;
}
