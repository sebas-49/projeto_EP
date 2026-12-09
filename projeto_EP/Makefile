# =====================================================================
# Makefile — receita para compilar o projeto
# Uso:  make          -> compila tudo e cria ./sudoku
#       make run      -> compila e corre
#       make valgrind -> corre com o valgrind (resultado em valgrind.log)
#       make clean    -> apaga ficheiros gerados
# ATENÇÃO: as linhas de comando (as indentadas) começam com um TAB.
# =====================================================================

# Compilador a usar.
CC      = gcc

# Opções: -Wall -Wextra (todos os avisos), -g (informação para depurar),
# -std=c11 (versão da linguagem C).
CFLAGS  = -Wall -Wextra -g -std=c11

# Bibliotecas a ligar no fim: a do ncurses.
LDLIBS  = -lncurses

# Nome do executável final.
TARGET  = sudoku

# Ficheiros objeto (.o): um por cada .c.
OBJS    = main.o board.o storage.o parser.o ui.o

# Primeiro alvo = o que corre com "make" sozinho.
all: $(TARGET)

# Juntar todos os .o num executável. As bibliotecas vão DEPOIS dos .o.
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDLIBS)

# Regra genérica: cada X.o faz-se a partir de X.c.
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Dependências dos .h: se um .h mudar, recompila quem o inclui.
main.o:    main.c board.h storage.h parser.h ui.h
board.o:   board.c board.h
storage.o: storage.c storage.h board.h
parser.o:  parser.c parser.h board.h
ui.o:      ui.c ui.h board.h

# Compilar e correr.
run: $(TARGET)
	./$(TARGET)

# Procurar fugas de memória. O relatório vai para valgrind.log para não
# se misturar com o ecrã do ncurses.
valgrind: $(TARGET)
	valgrind --leak-check=full --show-leak-kinds=all --log-file=valgrind.log ./$(TARGET)

# Apagar tudo o que foi gerado (bom antes de entregar).
clean:
	rm -f $(OBJS) $(TARGET) valgrind.log

# Estes alvos não são ficheiros.
.PHONY: all run valgrind clean
