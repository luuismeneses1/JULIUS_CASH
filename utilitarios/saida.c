#include "saida.h"
#include <stdio.h>
#include <stdlib.h>
#include "conta.h"
#include "historico.h"
#include "lancamentos.h"
void saida_liberacao(Conta_geral *conta_origem, Lancamento *sentinela,
                     Historico *historico)
{
    conta_geral_liberar(conta_origem);
    historico_liberar(historico);
    lancamentos_liberar(sentinela);
}