#include <ncurses.h>

int main(void)
{
    initscr();                                  /* liga o modo ncurses        */
    printw("Ola Mundo! Carrega numa tecla...");  /* escreve no ecra virtual    */
    refresh();                                  /* mostra no ecra a serio     */
    getch();                                    /* espera por uma tecla       */
    endwin();                                   /* devolve o terminal ao normal */
    return 0;
}

/* Compilar:  gcc -Wall -Wextra -g -std=c11 ola.c -o ola -lncurses
 * Correr:    ./ola                                                        */
