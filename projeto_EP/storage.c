#include <stdlib.h>
#include "storage.h"

void stack_init(Stack *s)
{
    s->top = NULL; // pilha vazia
    s->size = 0;
}

bool stack_push(Stack *s, const GameBoard *g)
{
    (void) s;
    (void) g;
    return false;
}

bool stack_pop(Stack *s, GameBoard *g)
{
    (void) s;
    (void) g;
    return false;
}

void stack_clear(Stack *s)
{
    (void) s;
}

bool storage_save(const char *path, const GameBoard *g)
{
    (void) path;
    (void) g;
    return false;
}

bool storage_load(const char *path, GameBoard *g)
{
    (void) path;
    (void) g;
    return false;
}
