#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "board.h"

static const char *solution = "534678912672195348198342567859761423426853791713924856961537284287419635345286179";

int main(void)
{
    GameBoard g;
    int row, col;

    // bits
    assert(board_count_bits(0) == 0);
    assert(board_count_bits(BIT_VAL(1) | BIT_VAL(7)) == 2);
    assert(board_count_bits(ALL_BITS_MASK) == 9);
    assert(board_single_value(BIT_VAL(5)) == 5);
    assert(board_single_value(BIT_VAL(1) | BIT_VAL(7)) == 0);
    assert(board_single_value(0) == 0);
    printf("bits: OK\n");

    // coordenadas
    assert(board_coord_from_chars('c', '4', &row, &col) && row == 2 && col == 3);
    assert(board_coord_from_chars('a', '1', &row, &col) && row == 0 && col == 0);
    assert(board_coord_from_chars('i', '9', &row, &col) && row == 8 && col == 8);
    assert(!board_coord_from_chars('j', '4', &row, &col));
    assert(!board_coord_from_chars('c', '0', &row, &col));
    printf("coordenadas: OK\n");

    // novo jogo e celulas fixas
    board_new_game(&g, DIFF_EASY);
    assert(g.initial[0][0] == BIT_VAL(5));
    assert(board_is_fixed(&g, 0, 0));
    assert(!board_is_fixed(&g, 0, 2));
    printf("novo jogo: OK\n");

    // escrever em celulas
    assert(board_set_cell(&g, 0, 0, BIT_VAL(1)) == CELL_ERR_FIXED);
    assert(board_set_cell(&g, 9, 0, BIT_VAL(1)) == CELL_ERR_RANGE);
    assert(board_set_cell(&g, 0, 2, 1024) == CELL_ERR_MASK);
    assert(board_set_cell(&g, 0, 2, BIT_VAL(1) | BIT_VAL(7)) == CELL_OK);
    assert(g.board[0][2] == 65);
    assert(board_set_cell(&g, 0, 2, 0) == CELL_OK && g.board[0][2] == 0);
    printf("set_cell: OK\n");

    // check
    assert(board_check(&g, &row, &col) == 0);
    board_set_cell(&g, 0, 2, BIT_VAL(5)); // ja ha um 5 em a1
    assert(board_check(&g, &row, &col) == 2);
    assert(row == 0 && col == 0);
    board_set_cell(&g, 0, 2, BIT_VAL(1) | BIT_VAL(5)); // candidatos nao contam
    assert(board_check(&g, &row, &col) == 0);
    printf("check: OK\n");

    // reset
    board_set_cell(&g, 4, 4, BIT_VAL(5));
    board_reset(&g);
    assert(memcmp(g.board, g.initial, sizeof g.board) == 0);
    printf("reset: OK\n");

    // resolver o puzzle todo
    assert(!board_is_solved(&g));
    for (int r = 0; r < BOARD_SIZE; r++)
        for (int c = 0; c < BOARD_SIZE; c++)
            if (!board_is_fixed(&g, r, c))
                board_set_cell(&g, r, c, BIT_VAL(solution[r * 9 + c] - '0'));
    assert(board_is_solved(&g));
    printf("is_solved: OK\n");

    // dificuldade
    Difficulty d;
    assert(strcmp(board_difficulty_name(DIFF_MEDIUM), "medium") == 0);
    assert(board_difficulty_from_name("hard", &d) && d == DIFF_HARD);
    assert(!board_difficulty_from_name("banana", &d));
    printf("dificuldade: OK\n");

    printf("\nTodos os testes passaram!\n");
    return 0;
}
