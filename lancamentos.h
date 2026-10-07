#ifndef LANCAMENTOS_H
#define LANCAMENTOS_H
#include "partidas.h"
#include "conta.h"

typedef struct {
    int quantidade_partidas;
    Partida *partidas; 
    char descricao[100];
    char data[11];

} Lancamento;

void lancamentos_criar(Conta v_contas[], int qnt_contas, Lancamento *lancamento,int *qnt_lancamentos,int *lanc_capacidade,Lancamento **cofre_lancamentos);

void lancamentos_listar(int *qnt_lancamentos, Lancamento **cofre_lancamentos);

#endif