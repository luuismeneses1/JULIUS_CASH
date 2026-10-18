#ifndef LANCAMENTOS_H
#define LANCAMENTOS_H
#include "partidas.h"
#include "conta.h"

typedef struct Lancamento {
    struct Lancamento *prox;
    int quantidade_partidas;
    int data_dia;
    int data_mes;
    int data_ano;
    int data_total;
    Partida *partidas; 
    char descricao[100];

} Lancamento;

void lancamento_inserir_ordenado(Lancamento **inicio, Lancamento *novo);

void lancamentos_criar(Conta v_contas[], int qnt_contas, Lancamento *lancamento,int *qnt_lancamento,Lancamento **cofre_lancamentos);

void lancamentos_listar(int *qnt_lancamentos, Lancamento **cofre_lancamentos);

#endif