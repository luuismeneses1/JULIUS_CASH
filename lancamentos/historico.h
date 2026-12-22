#ifndef HISTORICO_H
#define HISTORICO_H
#include "lancamentos.h"

typedef struct Historico Historico;

/* Cria um histórico vazio e retorna-o*/
Historico *historico_criar(void);

/* Anota que um lancamento foi criado, mas o lancamento continua pertencendo ao
tipo Lancamento e limpa a pilha de refazer. Retorna 0 para falha e 1 para
sucesso*/
int historico_registrar_inclusao(Historico *historico, Lancamento *lancamento);

/*desfaz a ultima operação.
Retorna 0 para falha e 1 para sucesso.*/
int historico_desfazer(Historico *historico, Conta_geral *conta_geral,
                       Lancamento *sentinela);

/*Refaz a ultima operação desfeita.
Retorna 0 para falha e 1 para sucesso.*/
int historico_refazer(Historico *historico, Conta_geral *conta_geral,
                      Lancamento *sentinela);

/*Libera o historico*/
void historico_liberar(Historico *historico);

#endif