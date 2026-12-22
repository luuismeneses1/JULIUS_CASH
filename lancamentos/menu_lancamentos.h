#ifndef MENU_LANCAMENTOS_H
#define MENU_LANCAMENTOS_H
#include "conta.h"
#include "historico.h"
#include "lancamentos.h"

/*Chamada pela main para imprimir e ler entradas do submenu de lancamentos */
void menu_lancamentos_iniciar(Conta_geral *conta_origem, Lancamento *sentinela,
                              Historico *historico);

#endif