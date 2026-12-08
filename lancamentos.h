#ifndef LANCAMENTOS_H
#define LANCAMENTOS_H
#include "conta.h"
#include "partidas.h"
#include <stdio.h>
#include <stdint.h>

typedef struct Lancamento {
    struct Lancamento *prox;
    struct Lancamento *ant;
    int quantidade_partidas;
    uint32_t atributos;
    int data_dia;
    int data_mes;
    int data_ano;
    int data_total;
    Partida *partidas;
    char descricao[100];
} Lancamento;



void lancamento_inserir_ordenado(Lancamento *sentinela, Lancamento *novo);

Lancamento *lancamentos_criar_sentinela(void);

int lancamento_aplicar_saldos(Conta_geral *conta_geral,
                              const Lancamento *lancamento, int reverter);

/* Tira o lancamento da lista, sem liberar a memoria. O no precisa estar na
   lista e nao pode ser a sentinela. Depois da chamada, ant e prox ficam NULL
   ate o no ser reinserido. */
void lancamentos_desligar(Lancamento *lancamento);

/*Cria um lancamento e o insere na lista.
Retorna NULL para falha e o lancamento para sucesso*/
Lancamento *lancamentos_criar(Conta_geral *conta_geral, Lancamento *sentinela);

void lancamentos_listar(Lancamento *sentinela, uint32_t obrigatorias, uint32_t proibidas);

void lancamentos_liberar(Lancamento *sentinela);

int lancamento_salvar(Lancamento *sentinela,FILE * arq);

int lancamento_carregar(Lancamento *sentinela, FILE *arq);

int lancamentos_atende_filtro(uint32_t atributos, uint32_t obrigatorias, uint32_t proibidas);

#endif