#include "ui.h"

bool ui_init(UI *ui)
{
    initscr();
    cbreak();
    ui->board_win = stdscr; // so para testar, depois criamos as 2 janelas
    ui->cmd_win = stdscr;
    return true;
}

void ui_draw_board(UI *ui, const GameBoard *g, bool game_active)
{
    (void) g;
    (void) game_active;
    mvwprintw(ui->board_win, 1, 2, "Sudoku (esboco) - carrega Enter para sair");
    wrefresh(ui->board_win);
}

void ui_show_message(UI *ui, const char *msg)
{
    mvwprintw(ui->cmd_win, 3, 2, "%s", msg);
    wrefresh(ui->cmd_win);
}

void ui_read_command(UI *ui, char *buffer, int size)
{
    wgetnstr(ui->cmd_win, buffer, size - 1);
}

void ui_end(UI *ui)
{
    (void) ui;
    endwin();
}
