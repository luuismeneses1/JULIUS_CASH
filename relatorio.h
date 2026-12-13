
#ifndef RELATORIOS_H
#define RELATORIOS_H

#include "conta.h"
#include "lancamentos.h"

void relatorio_contas_balancete(FILE *saida,Conta_geral *conta_geral, Lancamento *sentinela);

#endif