/* =====================================================================
 * parser.h — Contrato do TRADUTOR
 * Recebe o texto escrito pelo utilizador e devolve um Command arrumado.
 * Não executa nada: só percebe o que foi pedido.
 * ===================================================================== */
#ifndef PARSER_H
#define PARSER_H

#include <stdbool.h>
#include "board.h"              /* Para Difficulty e board_coord_from_chars.           */

#define MAX_LINE        128     /* Tamanho máximo de uma linha de comando.             */
#define PARSER_MAX_PATH 256     /* Tamanho máximo de um caminho de ficheiro.           */
#define PARSER_MAX_MSG   96     /* Tamanho máximo da mensagem de erro.                 */

/* Todos os tipos de comando que o programa conhece.                        */
typedef enum {
    CMD_EMPTY = 0,              /* Linha vazia (o utilizador só carregou em Enter).    */
    CMD_INVALID,                /* Não se percebeu: ver o campo error.                 */
    CMD_NEW,                    /* new / new game / new easy|medium|hard               */
    CMD_LOAD,                   /* load <path>                                         */
    CMD_SET_CELL,               /* <cell> <value>, ex.: c4 1 7                         */
    CMD_SAVE,                   /* save <path>                                         */
    CMD_PUSH,                   /* push                                                */
    CMD_POP,                    /* pop                                                 */
    CMD_RESET,                  /* reset                                               */
    CMD_CHECK,                  /* check                                               */
    CMD_QUIT                    /* quit                                                */
} CommandType;

/* A "comanda" que o parser entrega ao main. Só alguns campos são usados,
 * dependendo do tipo (ex.: path só interessa em CMD_LOAD e CMD_SAVE).       */
typedef struct {
    CommandType  type;                      /* Que comando é.                          */
    bool         has_difficulty;            /* CMD_NEW: true se veio easy/medium/hard. */
    Difficulty   difficulty;                /* CMD_NEW: qual (se has_difficulty).      */
    int          row;                       /* CMD_SET_CELL: linha 0..8.               */
    int          col;                       /* CMD_SET_CELL: coluna 0..8.              */
    unsigned int mask;                      /* CMD_SET_CELL: valores (0 = limpar).     */
    char         path[PARSER_MAX_PATH];     /* CMD_LOAD / CMD_SAVE: caminho.           */
    char         error[PARSER_MAX_MSG];     /* CMD_INVALID: explicação para o jogador. */
} Command;

/* Analisa line e preenche *cmd. Nunca falha: no pior caso devolve
 * cmd->type = CMD_INVALID com uma mensagem em cmd->error.                   */
void parse_command(const char *line, Command *cmd);

#endif /* PARSER_H */
