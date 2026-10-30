#ifndef LANCAMENTOS_H
#define LANCAMENTOS_H
#include "partidas.h"
#include "conta.h"

typedef struct Lancamento {
    struct Lancamento *prox;
    struct Lancamento *ant;
    int quantidade_partidas;
    int data_dia;
    int data_mes;
    int data_ano;
    int data_total;
    Partida *partidas;
    char descricao[100];
} Lancamento;
void lancamento_inserir_ordenado(Lancamento *sentinela, Lancamento *novo);

Lancamento *lancamentos_criar_sentinela(void);

void lancamentos_criar(Conta_geral *conta_geral, Lancamento *sentinela);

void lancamentos_listar(Lancamento *sentinela);

void lancamentos_liberar(Lancamento *sentinela);

void lancamento(Conta_geral *conta_geral, Lancamento *sentinela);

#endif