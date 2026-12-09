#include <string.h>
#include "parser.h"

void parse_command(const char *line, Command *cmd)
{
    (void) line; // ainda nao usado
    memset(cmd, 0, sizeof *cmd);
    cmd->type = CMD_QUIT; // por agora qualquer coisa faz sair
}
