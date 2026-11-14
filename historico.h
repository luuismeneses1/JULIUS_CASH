#ifndef HISTORICO_H
#define HISTORICO_H
#include "lancamentos.h"

typedef struct Historico Historico;

/* Cria um histórico vazio*/
Historico *historico_criar(void);

/* Anota que um lancamento foi criado, mas o lancamento continua pertencendo ao tipo Lancamento*/
int historico_registrar_inclusao(Historico *historico, Lancamento *lancamento);

/*desfaz a ultima operação*/
int historico_desfazer(Historico *historico, Conta_geral *conta_geral, Lancamento *sentinela);

/*Refaz a ultima operação desfeita*/
int historico_refazer(Historico *historico, Conta_geral *conta_geral, Lancamento *sentinela);

/*Libera o historico e tudo que ele guarda*/
void historico_liberar(Historico *historico);

#endif