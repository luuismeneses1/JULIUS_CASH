#ifndef LANCAMENTOS_H
#define LANCAMENTOS_H
#include "partidas.h"
#include "conta.h"

typedef struct Lancamento Lancamento;

void lancamento_inserir_ordenado(Lancamento *sentinela, Lancamento *novo);

Lancamento *lancamentos_criar_sentinela(void);

void lancamentos_criar(Conta_geral *conta_geral, Lancamento *sentinela);

void lancamentos_listar(Lancamento *sentinela);

void lancamentos_liberar(Lancamento *sentinela);

#endif