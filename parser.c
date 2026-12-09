#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "parser.h"

#define MAX_WORDS 12 // c4 1 2 3 4 5 6 7 8 9 tem 10 palavras

static void set_error(Command *cmd, const char *msg)
{
    cmd->type = CMD_INVALID;
    snprintf(cmd->error, sizeof cmd->error, "%s", msg);
}

static void to_lower_word(char *word)
{
    for (int i = 0; word[i] != '\0'; i++)
        word[i] = (char) tolower((unsigned char) word[i]); // C4 passa a c4
}

static void parse_cell(char *words[], int n, Command *cmd)
{
    int row, col;
    unsigned int mask = 0;
    bool has_zero = false;

    if (strlen(words[0]) != 2 || !board_coord_from_chars(words[0][0], words[0][1], &row, &col)) {
        set_error(cmd, "Celula invalida. Usa de a1 ate i9.");
        return;
    }
    if (n < 2) {
        set_error(cmd, "Falta o valor. Exemplo: c4 5");
        return;
    }

    for (int i = 1; i < n; i++) {
        for (int k = 0; words[i][k] != '\0'; k++) {
            char ch = words[i][k];
            if (ch < '0' || ch > '9') {
                set_error(cmd, "O valor so pode ter digitos de 0 a 9.");
                return;
            }
            if (ch == '0')
                has_zero = true;
            else
                mask |= BIT_VAL(ch - '0'); // '7' - '0' = 7
        }
    }

    if (has_zero && mask != 0) {
        set_error(cmd, "O 0 limpa a celula, nao se mistura com outros valores.");
        return;
    }

    cmd->type = CMD_SET_CELL;
    cmd->row = row;
    cmd->col = col;
    cmd->mask = mask; // 0 quer dizer limpar
}

static void parse_new(char *words[], int n, Command *cmd)
{
    Difficulty d;

    cmd->type = CMD_NEW;
    cmd->has_difficulty = false; // new ou new game usam a ultima dificuldade
    if (n == 1)
        return;

    to_lower_word(words[1]);
    if (n == 2 && strcmp(words[1], "game") == 0)
        return;
    if (n == 2 && board_difficulty_from_name(words[1], &d)) {
        cmd->has_difficulty = true;
        cmd->difficulty = d;
        return;
    }
    set_error(cmd, "Usa: new, new game, new easy, new medium ou new hard");
}

static void parse_path(char *words[], int n, Command *cmd, CommandType type)
{
    if (n == 1) {
        set_error(cmd, "Falta o nome do ficheiro. Exemplo: save jogo.txt");
        return;
    }
    if (n > 2) {
        set_error(cmd, "O nome do ficheiro nao pode ter espacos.");
        return;
    }
    cmd->type = type;
    snprintf(cmd->path, sizeof cmd->path, "%s", words[1]); // copia sem passar do tamanho
}

static bool is_simple(const char *word, const char *name, int n, Command *cmd, CommandType type)
{
    if (strcmp(word, name) != 0)
        return false; // nao e este comando
    if (n == 1)
        cmd->type = type;
    else
        set_error(cmd, "Este comando nao leva mais nada a seguir.");
    return true;
}

void parse_command(const char *line, Command *cmd)
{
    char copy[MAX_LINE];
    char *words[MAX_WORDS];
    int n = 0;

    memset(cmd, 0, sizeof *cmd); // comeca tudo a zero
    snprintf(copy, sizeof copy, "%s", line); // strtok estraga a string, por isso usamos uma copia
    copy[strcspn(copy, "\r\n")] = '\0'; // tira o enter do fim

    for (char *tok = strtok(copy, " \t"); tok != NULL; tok = strtok(NULL, " \t")) {
        if (n == MAX_WORDS) {
            set_error(cmd, "Comando com palavras a mais.");
            return;
        }
        words[n++] = tok;
    }

    if (n == 0) {
        cmd->type = CMD_EMPTY; // so carregou no enter
        return;
    }

    to_lower_word(words[0]);

    if (strcmp(words[0], "new") == 0)
        parse_new(words, n, cmd);
    else if (strcmp(words[0], "load") == 0)
        parse_path(words, n, cmd, CMD_LOAD);
    else if (strcmp(words[0], "save") == 0)
        parse_path(words, n, cmd, CMD_SAVE);
    else if (is_simple(words[0], "push", n, cmd, CMD_PUSH)) {}
    else if (is_simple(words[0], "pop", n, cmd, CMD_POP)) {}
    else if (is_simple(words[0], "reset", n, cmd, CMD_RESET)) {}
    else if (is_simple(words[0], "check", n, cmd, CMD_CHECK)) {}
    else if (is_simple(words[0], "quit", n, cmd, CMD_QUIT)) {}
    else if (isalpha((unsigned char) words[0][0]) && isdigit((unsigned char) words[0][1]))
        parse_cell(words, n, cmd); // parece uma celula tipo c4
    else
        set_error(cmd, "Comando desconhecido.");
}

#ifdef TESTE_PARSER
static const char *type_names[] = {"VAZIO", "INVALIDO", "NEW", "LOAD", "CELULA", "SAVE", "PUSH", "POP", "RESET", "CHECK", "QUIT"};

static void show(const char *line)
{
    Command cmd;
    parse_command(line, &cmd);

    printf("%-16s -> %-8s", line, type_names[cmd.type]);
    if (cmd.type == CMD_NEW && cmd.has_difficulty)
        printf(" dificuldade %s", board_difficulty_name(cmd.difficulty));
    else if (cmd.type == CMD_NEW)
        printf(" ultima dificuldade");
    else if (cmd.type == CMD_SET_CELL)
        printf(" linha %d coluna %d mask %u", cmd.row, cmd.col, cmd.mask);
    else if (cmd.type == CMD_LOAD || cmd.type == CMD_SAVE)
        printf(" ficheiro %s", cmd.path);
    else if (cmd.type == CMD_INVALID)
        printf(" %s", cmd.error);
    printf("\n");
}

int main(void)
{
    show("new easy");
    show("new");
    show("new game");
    show("NEW Hard");
    show("new banana");
    show("c4 1 7");
    show("c4 17");
    show("C4 7 1");
    show("c4 5");
    show("c4 0");
    show("c4 1 0");
    show("c4 x");
    show("c4");
    show("j4 5");
    show("c0 5");
    show("c10 5");
    show("save jogo.txt");
    show("save");
    show("load Jogos/A.txt");
    show("   push   ");
    show("pop 3");
    show("reset");
    show("check");
    show("quit");
    show("");
    show("banana");
    return 0;
}
#endif
