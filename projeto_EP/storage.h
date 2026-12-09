/* =====================================================================
 * storage.h — Contrato do ARMAZÉM
 * A pilha de "fotografias" (push/pop) e a gravação em ficheiros.
 * ===================================================================== */
#ifndef STORAGE_H
#define STORAGE_H

#include <stdbool.h>
#include "board.h"              /* Precisamos de GameBoard e de BOARD_SIZE.            */

/* Um nó ("prato") da pilha: uma cópia do tabuleiro + seta para o de baixo.  */
typedef struct StackNode {
    unsigned int snapshot[BOARD_SIZE][BOARD_SIZE]; /* Fotografia de board.           */
    struct StackNode *next;                        /* Nó de baixo, ou NULL se é o último. */
} StackNode;

/* A pilha: basta saber onde está o prato do topo.                          */
typedef struct {
    StackNode *top;             /* NULL quando a pilha está vazia.                     */
    int        size;            /* Quantos nós existem (útil para mensagens).          */
} Stack;

/* Põe a pilha vazia. Chamar uma vez antes de usar.                          */
void stack_init(Stack *s);

/* Guarda uma cópia de g->board no topo. false se não houver memória.        */
bool stack_push(Stack *s, const GameBoard *g);

/* Repõe g->board com o topo e liberta esse nó. false se a pilha estiver vazia. */
bool stack_pop(Stack *s, GameBoard *g);

/* Liberta TODOS os nós (usar no new, no load e no quit).                   */
void stack_clear(Stack *s);

/* Grava dificuldade + initial + board num ficheiro de texto.
 * Devolve false se não conseguir abrir ou escrever o ficheiro.              */
bool storage_save(const char *path, const GameBoard *g);

/* Lê um ficheiro gravado por storage_save. Só altera *g se o ficheiro
 * estiver todo correto. Devolve false em caso de erro.                      */
bool storage_load(const char *path, GameBoard *g);

#endif /* STORAGE_H */
