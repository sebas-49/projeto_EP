#include <stdlib.h>
#include "board.h"
#include "storage.h"
#include "parser.h"
#include "ui.h"

int main(void)
{
    GameBoard game = {0};
    Stack stack;
    UI ui;
    Command cmd;
    char line[MAX_LINE];

    stack_init(&stack);
    if (!ui_init(&ui))
        return EXIT_FAILURE;

    ui_show_message(&ui, "Os modulos estao todos ligados!");
    ui_draw_board(&ui, &game, false);
    ui_read_command(&ui, line, sizeof line);
    parse_command(line, &cmd); // por agora devolve sempre CMD_QUIT

    stack_clear(&stack);
    ui_end(&ui);
    return EXIT_SUCCESS;
}
