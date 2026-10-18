#include <stdio.h>
#include <stdlib.h>
#include "conta.h"
#include "lancamentos.h"

void saida_liberacao(Conta *v_contas,Lancamento *lancamento_origem){
    free(v_contas);
    Lancamento *original= lancamento_origem;
    Lancamento *temp;
    while (original != NULL)
    {
        free(original->partidas);
        temp = original->prox;
        free(original);
        original = temp;
    }

}