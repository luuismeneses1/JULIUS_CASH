#ifndef SAIDA_H
#define SAIDA_H
#include "conta.h"
#include "historico.h"
#include "lancamentos.h"

void saida_liberacao(Conta_geral *conta_geral, Lancamento *sentinela,
                     Historico *historico);
#endif
