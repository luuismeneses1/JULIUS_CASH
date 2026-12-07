#ifndef PERSISTENCIA_H
#define PERSISTENCIA_H

#include "conta.h"
#include "lancamentos.h"

int persistencia_salvar_estado (Conta_geral *conta_origem,Lancamento *sentinela); 
int persistencia_carregar_estado(Conta_geral *conta_origem, Lancamento *sentinela);
int persistencia_menu(void);

#endif