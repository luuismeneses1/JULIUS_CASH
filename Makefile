CC = gcc
CFLAGS = -Wall -Wextra -g -std=c11
OBJ = main.o auxiliares.o conta.o lancamentos.o extrato.o menu.o saida.o

JULIUS_CASH: $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o JULIUS_CASH

main.o: main.c menu.h conta.h lancamentos.h partidas.h saida.h
auxiliares.o: auxiliares.h auxiliares.c
conta.o: conta.c conta.h auxiliares.h
lancamentos.o: lancamentos.c lancamentos.h  partidas.h conta.h auxiliares.h
menu.o: menu.c menu.h 
saida.o: saida.c saida.h
extrato.o : extrato.c extrato.h
.PHONY: clean
clean:
	rm -f $(OBJ) JULIUS_CASH