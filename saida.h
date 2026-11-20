#ifndef SAIDA_H
#define SAIDA_H
#include "conta.h"
#include "lancamentos.h"
#include "historico.h"

void saida_liberacao(Conta_geral *conta_geral , Lancamento *sentinela, Historico *historico);
#endif
