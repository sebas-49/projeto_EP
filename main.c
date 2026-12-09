#include <stdio.h>
#include <stdlib.h>
#include <time.h>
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
    char msg[PARSER_MAX_MSG];
    bool active = false; // ainda nao ha jogo
    bool running = true;
    Difficulty last = DIFF_EASY; // usada no new sem dificuldade

    srand((unsigned int) time(NULL)); // so uma vez
    stack_init(&stack);
    if (!ui_init(&ui))
        return EXIT_FAILURE;

    ui_show_message(&ui, "Escreve: new easy | new medium | new hard | load <ficheiro> | quit");

    while (running) {
        ui_draw_board(&ui, &game, active);
        ui_read_command(&ui, line, sizeof line);
        parse_command(line, &cmd);

        if (!active && (cmd.type == CMD_SET_CELL || cmd.type == CMD_SAVE || cmd.type == CMD_PUSH ||
                        cmd.type == CMD_POP || cmd.type == CMD_RESET || cmd.type == CMD_CHECK)) {
            ui_show_message(&ui, "Ainda nao ha jogo. Usa new ou load primeiro.");
            continue;
        }

        switch (cmd.type) {
        case CMD_NEW:
            if (cmd.has_difficulty)
                last = cmd.difficulty;
            board_new_game(&game, last);
            stack_clear(&stack); // fotografias do jogo antigo ja nao servem
            active = true;
            snprintf(msg, sizeof msg, "Novo jogo (%s). Exemplo: c4 5", board_difficulty_name(last));
            ui_show_message(&ui, msg);
            break;

        case CMD_LOAD:
            if (storage_load(cmd.path, &game)) {
                last = game.difficulty;
                stack_clear(&stack);
                active = true;
                ui_show_message(&ui, "Jogo carregado.");
            } else {
                ui_show_message(&ui, "Erro: nao consegui ler esse ficheiro.");
            }
            break;

        case CMD_SET_CELL: {
            CellResult r = board_set_cell(&game, cmd.row, cmd.col, cmd.mask);
            if (r == CELL_ERR_FIXED)
                ui_show_message(&ui, "Erro: essa celula faz parte do puzzle original.");
            else if (r != CELL_OK)
                ui_show_message(&ui, "Erro: celula ou valor invalido.");
            else if (board_is_solved(&game))
                ui_show_message(&ui, "PARABENS! Sudoku resolvido!");
            else
                ui_show_message(&ui, "OK.");
            break;
        }

        case CMD_SAVE:
            if (storage_save(cmd.path, &game))
                ui_show_message(&ui, "Jogo guardado.");
            else
                ui_show_message(&ui, "Erro ao guardar.");
            break;

        case CMD_PUSH:
            if (stack_push(&stack, &game))
                ui_show_message(&ui, "Estado guardado na pilha.");
            else
                ui_show_message(&ui, "Erro: nao foi possivel guardar na pilha.");
            break;

        case CMD_POP:
            if (stack_pop(&stack, &game))
                ui_show_message(&ui, "Estado recuperado.");
            else
                ui_show_message(&ui, "A pilha esta vazia.");
            break;

        case CMD_RESET:
            board_reset(&game);
            ui_show_message(&ui, "Tabuleiro reposto ao inicio.");
            break;

        case CMD_CHECK: {
            int bad_row = 0, bad_col = 0;
            int n = board_check(&game, &bad_row, &bad_col);
            if (n == 0)
                ui_show_message(&ui, "Sem conflitos.");
            else {
                snprintf(msg, sizeof msg, "%d celula(s) com problemas. Exemplo: %c%d", n, 'a' + bad_row, bad_col + 1);
                ui_show_message(&ui, msg);
            }
            break;
        }

        case CMD_QUIT:
            running = false;
            break;

        case CMD_EMPTY:
            break; // so carregou no enter

        case CMD_INVALID:
        default:
            ui_show_message(&ui, cmd.error);
            break;
        }
    }

    stack_clear(&stack); // liberta a memoria da pilha
    ui_end(&ui);
    return EXIT_SUCCESS;
}
