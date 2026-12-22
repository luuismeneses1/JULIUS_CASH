#ifndef EXTRATO_H
#define EXTRATO_H
#include "lancamentos.h"

void Extrato(Lancamento *sentinela);
void Menu_Extrato(int *opcao);
void Casos_Extrato(int opc, Lancamento *sentinela);

/*Gera e imprime o extrato de conta por periodo*/
void extrato_consultar_periodo(FILE*saida,Lancamento *sentinela,
                               const char *codigo_conta,
                               int data_inicio,
                               int data_fim);

#endif