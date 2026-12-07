#ifndef LEITOR_H
#define LEITOR_H

#include "conta.h"
#include "lancamentos.h"

// le o extrato data;descricao;valor e cria os lancamentos

int leitura(char *Nome, Conta_geral *conta_geral, Lancamento *sentinela);

#endif