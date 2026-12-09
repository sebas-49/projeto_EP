/* =====================================================================
 * board.h — Contrato do TABULEIRO
 * Tudo o que tem a ver com a matriz 9x9, os bits e as regras do Sudoku.
 * Este módulo NÃO sabe nada de ncurses nem de ficheiros.
 * ===================================================================== */
#ifndef BOARD_H                 /* Porteiro: se BOARD_H ainda não foi definido...     */
#define BOARD_H                 /* ...define-o agora e deixa passar o resto.          */

#include <stdbool.h>            /* Dá-nos o tipo bool (valores true e false).         */

/* ---------- Constantes com nome (em vez de "números mágicos") ---------- */
#define BOARD_SIZE 9            /* O tabuleiro tem 9 linhas e 9 colunas.              */
#define BOX_SIZE   3            /* Cada quadrado pequeno tem 3x3 células.             */

/* Converte um valor do Sudoku (1..9) no bit correspondente.
 * BIT_VAL(1) = 0b000000001 = 1      BIT_VAL(7) = 0b001000000 = 64        */
#define BIT_VAL(v)    (1U << ((v) - 1))

/* Os 9 bits ligados: 0b111111111 = 511. Serve para validar e inverter.  */
#define ALL_BITS_MASK 0x1FFU

/* ---------- Dificuldade do jogo ---------- */
typedef enum {
    DIFF_EASY = 0,              /* "new easy"   */
    DIFF_MEDIUM,                /* "new medium" */
    DIFF_HARD                   /* "new hard"   */
} Difficulty;

/* ---------- O jogo inteiro numa só "ficha" ---------- */
typedef struct GameBoard {
    unsigned int board[BOARD_SIZE][BOARD_SIZE];   /* Estado ATUAL: o que se vê e altera.   */
    unsigned int initial[BOARD_SIZE][BOARD_SIZE]; /* Estado INICIAL: 0 = célula livre.      */
    Difficulty   difficulty;                      /* Dificuldade deste jogo.                */
} GameBoard;

/* ---------- Resultado de tentar escrever numa célula ---------- */
typedef enum {
    CELL_OK = 0,                /* Correu bem.                                         */
    CELL_ERR_RANGE,             /* Linha ou coluna fora de 0..8.                       */
    CELL_ERR_FIXED,             /* É um número de origem: não se pode alterar.         */
    CELL_ERR_MASK               /* A máscara tem bits ligados fora dos valores 1..9.   */
} CellResult;

/* Começa um jogo novo: escolhe ao acaso um tabuleiro base da dificuldade d,
 * baralha-o com permutações válidas e copia-o para initial e board.          */
void board_new_game(GameBoard *g, Difficulty d);

/* Traduz a letra e o dígito de uma coordenada para índices de C.
 * Ex.: ('c', '4') -> *row = 2, *col = 3. Devolve false se forem inválidos.  */
bool board_coord_from_chars(char row_letter, char col_digit, int *row, int *col);

/* Escreve a máscara mask na célula (row, col). mask == 0 limpa a célula.    */
CellResult board_set_cell(GameBoard *g, int row, int col, unsigned int mask);

/* true se a célula pertence ao puzzle original (logo, é fixa).              */
bool board_is_fixed(const GameBoard *g, int row, int col);

/* Repõe o estado inicial: copia initial para board (uma linha de memcpy).   */
void board_reset(GameBoard *g);

/* Quantos bits (candidatos) estão ligados numa máscara: 0..9.               */
int board_count_bits(unsigned int mask);

/* Se a máscara tem exatamente 1 bit ligado, devolve esse valor (1..9).
 * Caso contrário devolve 0.                                                 */
int board_single_value(unsigned int mask);

/* Procura células em conflito ou inválidas. Devolve quantas encontrou
 * (0 = tudo bem). Se houver, guarda a primeira em *bad_row e *bad_col.      */
int board_check(const GameBoard *g, int *bad_row, int *bad_col);

/* true se as 81 células têm um só valor cada e não há conflitos.            */
bool board_is_solved(const GameBoard *g);

/* Conversão entre Difficulty e texto ("easy", "medium", "hard").            */
const char *board_difficulty_name(Difficulty d);
bool board_difficulty_from_name(const char *name, Difficulty *d);

#endif /* BOARD_H */
