#include <string.h>
#include "ui.h"

#define GRID_X 3 // coluna onde comeca a grelha, antes ficam as letras a-i
#define GRID_Y 1 // linha onde comeca a grelha, antes fica o cabecalho 1-9
#define CELL_STEP 10 // 9 caracteres da celula + 1 da linha vertical

#define COLOR_LINES 1
#define COLOR_FIXED 2
#define COLOR_CANDS 3

static void mask_to_text(unsigned int mask, char out[UI_CELL_WIDTH + 1])
{
    char digits[10];
    int n = 0;

    for (int v = 1; v <= 9; v++) {
        if ((mask & BIT_VAL(v)) != 0)
            digits[n++] = (char) ('0' + v); // 5 passa a '5'
    }
    if (n == 0)
        digits[n++] = '.'; // celula vazia
    digits[n] = '\0';

    int left = (UI_CELL_WIDTH - n) / 2; // espacos para ficar centrado
    int i = 0;
    while (i < left)
        out[i++] = ' ';
    for (int k = 0; k < n; k++)
        out[i++] = digits[k];
    while (i < UI_CELL_WIDTH)
        out[i++] = ' ';
    out[UI_CELL_WIDTH] = '\0';
}

static chtype junction(int k, int j)
{
    if (k == 0 && j == 0) return ACS_ULCORNER;
    if (k == 0 && j == 9) return ACS_URCORNER;
    if (k == 9 && j == 0) return ACS_LLCORNER;
    if (k == 9 && j == 9) return ACS_LRCORNER;
    if (k == 0) return ACS_TTEE;
    if (k == 9) return ACS_BTEE;
    if (j == 0) return ACS_LTEE;
    if (j == 9) return ACS_RTEE;
    return ACS_PLUS; // cruzamento no meio
}

static chtype line_attr(bool thick)
{
    if (thick)
        return A_BOLD | COLOR_PAIR(COLOR_LINES); // separa os quadrados 3x3
    return A_NORMAL;
}

static void draw_grid(WINDOW *win)
{
    for (int k = 0; k <= 9; k++) {
        int y = GRID_Y + 2 * k; // linha horizontal k
        for (int j = 0; j <= 9; j++) {
            int x = GRID_X + CELL_STEP * j;
            mvwaddch(win, y, x, junction(k, j) | line_attr(k % 3 == 0 || j % 3 == 0));
            if (j < 9) {
                for (int d = 1; d < CELL_STEP; d++)
                    mvwaddch(win, y, x + d, ACS_HLINE | line_attr(k % 3 == 0));
            }
            if (k < 9)
                mvwaddch(win, y + 1, x, ACS_VLINE | line_attr(j % 3 == 0)); // linha vertical da celula
        }
    }
}

bool ui_init(UI *ui)
{
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);

    if (COLS < UI_MIN_COLS || LINES < UI_BOARD_LINES + UI_CMD_LINES) {
        int cols = COLS, lines = LINES;
        endwin(); // volta ao terminal normal antes do printf
        printf("Terminal pequeno: tem %dx%d, precisa de %dx%d. Aumenta a janela.\n",
               cols, lines, UI_MIN_COLS, UI_BOARD_LINES + UI_CMD_LINES);
        return false;
    }

    if (has_colors()) {
        start_color();
        use_default_colors(); // -1 = cor de fundo normal do terminal
        init_pair(COLOR_LINES, COLOR_CYAN, -1);
        init_pair(COLOR_FIXED, COLOR_YELLOW, -1);
        init_pair(COLOR_CANDS, COLOR_GREEN, -1);
    }
    refresh();

    ui->board_win = newwin(UI_BOARD_LINES, UI_MIN_COLS, 0, 0); // altura, largura, y, x
    ui->cmd_win = newwin(UI_CMD_LINES, UI_MIN_COLS, UI_BOARD_LINES, 0);
    return ui->board_win != NULL && ui->cmd_win != NULL;
}

void ui_draw_board(UI *ui, const GameBoard *g, bool game_active)
{
    WINDOW *win = ui->board_win;
    char text[UI_CELL_WIDTH + 1];

    werase(win);
    for (int c = 0; c < BOARD_SIZE; c++)
        mvwprintw(win, 0, GRID_X + 1 + CELL_STEP * c + 4, "%d", c + 1); // numero da coluna ao centro
    draw_grid(win);

    for (int r = 0; r < BOARD_SIZE; r++) {
        int y = GRID_Y + 1 + 2 * r;
        mvwprintw(win, y, 1, "%c", 'a' + r);
        if (!game_active)
            continue; // sem jogo a grelha fica vazia

        for (int c = 0; c < BOARD_SIZE; c++) {
            unsigned int mask = g->board[r][c];
            chtype attr = A_NORMAL;
            if (board_is_fixed(g, r, c))
                attr = A_BOLD | COLOR_PAIR(COLOR_FIXED);
            else if (board_count_bits(mask) > 1)
                attr = COLOR_PAIR(COLOR_CANDS);

            mask_to_text(mask, text);
            wattron(win, attr);
            mvwprintw(win, y, GRID_X + 1 + CELL_STEP * c, "%s", text);
            wattroff(win, attr);
        }
    }
    wrefresh(win);
}

void ui_show_message(UI *ui, const char *msg)
{
    WINDOW *win = ui->cmd_win;
    int width = UI_MIN_COLS - 4; // espaco dentro da moldura

    wmove(win, 1, 2);
    wclrtoeol(win); // apaga a mensagem antiga
    mvwprintw(win, 1, 2, "%.*s", width, msg);
    box(win, 0, 0); // o clrtoeol apaga a moldura do lado direito
    mvwprintw(win, 0, 2, " Comandos ");
    wrefresh(win);
}

void ui_read_command(UI *ui, char *buffer, int size)
{
    WINDOW *win = ui->cmd_win;

    wmove(win, 3, 2);
    wclrtoeol(win);
    box(win, 0, 0);
    mvwprintw(win, 0, 2, " Comandos ");
    mvwprintw(win, 3, 2, "> ");
    wrefresh(win);

    echo(); // mostra o que se escreve
    wgetnstr(win, buffer, size - 1);
    noecho();
}

void ui_end(UI *ui)
{
    delwin(ui->board_win);
    delwin(ui->cmd_win);
    endwin();
}
