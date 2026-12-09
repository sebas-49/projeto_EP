/* =====================================================================
 * ui.h — Contrato do ECRÃ
 * Tudo o que é ncurses vive aqui e só aqui.
 * ===================================================================== */
#ifndef UI_H
#define UI_H

#include <stdbool.h>
#include <ncurses.h>            /* Biblioteca do terminal (dá-nos WINDOW, A_BOLD, ...). */
#include "board.h"

#define UI_CELL_WIDTH   9       /* Cada célula ocupa sempre 9 caracteres.              */
#define UI_MIN_COLS    95       /* Largura mínima do terminal para caber o tabuleiro.  */
#define UI_BOARD_LINES 14       /* Altura da janela de cima (board_win).               */
#define UI_CMD_LINES    6       /* Altura da janela de baixo (cmd_win).                */

/* As duas "molduras" do ecrã.                                              */
typedef struct {
    WINDOW *board_win;          /* Em cima: o tabuleiro 9x9.                           */
    WINDOW *cmd_win;            /* Em baixo: mensagens e prompt "> ".                 */
} UI;

/* Liga o ncurses e cria as duas janelas. false se o terminal for pequeno.  */
bool ui_init(UI *ui);

/* Desenha o tabuleiro. Se game_active for false, mostra só a moldura
 * vazia com instruções (ainda não há jogo).                                 */
void ui_draw_board(UI *ui, const GameBoard *g, bool game_active);

/* Mostra uma mensagem de estado ou de erro na janela de baixo.
 * Dica: sem acentos (o ncurses simples não os mostra bem).                  */
void ui_show_message(UI *ui, const char *msg);

/* Mostra o prompt "> " e lê uma linha para buffer (no máximo size-1 chars). */
void ui_read_command(UI *ui, char *buffer, int size);

/* Apaga as janelas e devolve o terminal ao estado normal (endwin).         */
void ui_end(UI *ui);

#endif /* UI_H */
