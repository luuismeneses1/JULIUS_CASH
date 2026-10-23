#include <stdio.h>
#include <stdlib.h>
#include "conta.h"
#include "lancamentos.h"

void saida_liberacao(Conta_geral *conta_origem, Lancamento *sentinela){
    conta_geral_liberar(conta_origem);
    lancamentos_liberar(sentinela);
}