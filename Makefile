CC = gcc
CFLAGS = -Wall -Wextra -g -std=c11
OBJ = main.o auxiliares.o conta.o lancamentos.o extrato.o menu.o saida.o menu_lancamentos.o historico.o atributos.o persistencia.o leitor.o

JULIUS_CASH: $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o JULIUS_CASH

main.o: main.c menu.h conta.h lancamentos.h partidas.h menu_lancamentos.h saida.h extrato.h auxiliares.h historico.h persistencia.h leitor.h
auxiliares.o: auxiliares.h auxiliares.c
conta.o: conta.c conta.h auxiliares.h
lancamentos.o: lancamentos.c lancamentos.h  partidas.h conta.h auxiliares.h atributos.h
menu.o: menu.c menu.h auxiliares.h
saida.o: saida.c saida.h conta.h lancamentos.h partidas.h historico.h
extrato.o : extrato.c extrato.h lancamentos.h partidas.h conta.h auxiliares.h atributos.h
menu_lancamentos.o : menu_lancamentos.c menu_lancamentos.h conta.h lancamentos.h partidas.h historico.h auxiliares.h atributos.h
historico.o : historico.c historico.h lancamentos.h partidas.h conta.h
atributos.o : atributos.c atributos.h
persistencia.o: persistencia.c persistencia.h conta.h lancamentos.h partidas.h auxiliares.h
leitor.o: leitor.c leitor.h conta.h lancamentos.h partidas.h auxiliares.h atributos.h

clean:
	rm -f $(OBJ) JULIUS_CASH