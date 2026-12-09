#include <stdio.h>
#include <string.h>
#include "board.h"

static const char *base_puzzle = "530070000600195000098000060800060003400803001700020006060000280000419005000080079"; // 0 = celula vazia
static const char *difficulty_names[] = {"easy", "medium", "hard"};

int board_count_bits(unsigned int mask)
{
    int count = 0;
    for (int v = 1; v <= 9; v++) {
        if ((mask & BIT_VAL(v)) != 0)
            count++; // mais um valor possivel
    }
    return count;
}

int board_single_value(unsigned int mask)
{
    if (board_count_bits(mask) != 1)
        return 0; // vazia ou com varios candidatos
    for (int v = 1; v <= 9; v++) {
        if (mask == BIT_VAL(v))
            return v;
    }
    return 0;
}

bool board_coord_from_chars(char row_letter, char col_digit, int *row, int *col)
{
    if (row_letter < 'a' || row_letter > 'i')
        return false;
    if (col_digit < '1' || col_digit > '9')
        return false;
    *row = row_letter - 'a'; // 'c' - 'a' = 2
    *col = col_digit - '1'; // '4' - '1' = 3
    return true;
}

bool board_is_fixed(const GameBoard *g, int row, int col)
{
    return g->initial[row][col] != 0; // so os numeros do puzzle original nao sao 0
}

CellResult board_set_cell(GameBoard *g, int row, int col, unsigned int mask)
{
    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE)
        return CELL_ERR_RANGE;
    if (board_is_fixed(g, row, col))
        return CELL_ERR_FIXED;
    if ((mask & ~ALL_BITS_MASK) != 0)
        return CELL_ERR_MASK; // bits ligados fora dos valores 1 a 9
    g->board[row][col] = mask;
    return CELL_OK;
}

void board_reset(GameBoard *g)
{
    memcpy(g->board, g->initial, sizeof g->board); // destino, origem, bytes
}

void board_new_game(GameBoard *g, Difficulty d)
{
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            int v = base_puzzle[r * BOARD_SIZE + c] - '0'; // caracter para numero
            if (v == 0)
                g->initial[r][c] = 0;
            else
                g->initial[r][c] = BIT_VAL(v);
        }
    }
    board_reset(g);
    g->difficulty = d;
}

static bool has_conflict(const GameBoard *g, int row, int col)
{
    int v = board_single_value(g->board[row][col]);
    if (v == 0)
        return false; // so comparamos valores definitivos

    int box_row = (row / BOX_SIZE) * BOX_SIZE; // canto do quadrado 3x3
    int box_col = (col / BOX_SIZE) * BOX_SIZE;

    for (int i = 0; i < BOARD_SIZE; i++) {
        if (i != col && board_single_value(g->board[row][i]) == v)
            return true; // repetido na linha
        if (i != row && board_single_value(g->board[i][col]) == v)
            return true; // repetido na coluna

        int r = box_row + i / BOX_SIZE; // i percorre as 9 celulas do quadrado
        int c = box_col + i % BOX_SIZE;
        if ((r != row || c != col) && board_single_value(g->board[r][c]) == v)
            return true; // repetido no quadrado
    }
    return false;
}

static bool is_invalid(const GameBoard *g, int row, int col)
{
    if ((g->board[row][col] & ~ALL_BITS_MASK) != 0)
        return true; // lixo nos bits de cima
    if (board_is_fixed(g, row, col) && g->board[row][col] != g->initial[row][col])
        return true; // numero de origem foi alterado
    return false;
}

int board_check(const GameBoard *g, int *bad_row, int *bad_col)
{
    int count = 0;
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            if (is_invalid(g, r, c) || has_conflict(g, r, c)) {
                if (count == 0) {
                    *bad_row = r; // guarda a primeira celula com problemas
                    *bad_col = c;
                }
                count++;
            }
        }
    }
    return count;
}

bool board_is_solved(const GameBoard *g)
{
    int bad_row, bad_col;
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            if (board_single_value(g->board[r][c]) == 0)
                return false; // ainda ha celulas por decidir
        }
    }
    return board_check(g, &bad_row, &bad_col) == 0;
}

const char *board_difficulty_name(Difficulty d)
{
    return difficulty_names[d];
}

bool board_difficulty_from_name(const char *name, Difficulty *d)
{
    for (int i = 0; i < 3; i++) {
        if (strcmp(name, difficulty_names[i]) == 0) {
            *d = (Difficulty) i;
            return true;
        }
    }
    return false; // nome desconhecido
}

#ifdef TESTE
static void print_line(const char *left, const char *thin, const char *thick, const char *right, const char *fill)
{
    printf("   %s", left);
    for (int c = 0; c < BOARD_SIZE; c++) {
        printf("%s%s%s", fill, fill, fill); // largura de uma celula
        if (c == BOARD_SIZE - 1)
            printf("%s\n", right);
        else if (c % 3 == 2)
            printf("%s", thick); // fim de um quadrado 3x3
        else
            printf("%s", thin);
    }
}

static void print_board(const GameBoard *g)
{
    printf("     1   2   3   4   5   6   7   8   9\n");
    print_line("╔", "╤", "╦", "╗", "═");
    for (int r = 0; r < BOARD_SIZE; r++) {
        printf(" %c ║", 'a' + r);
        for (int c = 0; c < BOARD_SIZE; c++) {
            int n = board_count_bits(g->board[r][c]);
            if (n == 0)
                printf(" . "); // vazia
            else if (n == 1)
                printf(" %d ", board_single_value(g->board[r][c]));
            else
                printf(" ? "); // varios candidatos
            if (c % 3 == 2)
                printf("║");
            else
                printf("│");
        }
        printf("\n");
        if (r == BOARD_SIZE - 1)
            print_line("╚", "╧", "╩", "╝", "═");
        else if (r % 3 == 2)
            print_line("╠", "╪", "╬", "╣", "═"); // separador entre quadrados
        else
            print_line("╟", "┼", "╫", "╢", "─");
    }
}

int main(void)
{
    GameBoard g;
    int row, col;

    board_new_game(&g, DIFF_EASY);
    print_board(&g);

    board_coord_from_chars('c', '4', &row, &col);
    printf("\nc4 -> linha %d, coluna %d\n", row, col);

    board_set_cell(&g, row, col, BIT_VAL(1) | BIT_VAL(7));
    printf("c4 1 7 -> mask = %u, valores possiveis = %d\n", g.board[row][col], board_count_bits(g.board[row][col]));
    print_board(&g); // c4 aparece com ?

    if (board_set_cell(&g, 0, 0, BIT_VAL(1)) == CELL_ERR_FIXED)
        printf("a1 e fixa, nao deixou alterar\n");

    board_set_cell(&g, 0, 2, BIT_VAL(5)); // ja existe um 5 em a1
    printf("a3 = 5 -> check encontrou %d celulas em conflito\n", board_check(&g, &row, &col));

    board_reset(&g);
    printf("depois do reset -> check encontrou %d celulas em conflito\n", board_check(&g, &row, &col));
    return 0;
}
#endif
