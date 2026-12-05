#include <stdio.h>
#include "persistencia.h"
#include "auxiliares.h"
#include "conta.h"
#include "lancamentos.h"

#define num_magico "CASH"
#define versao 15061718
#define ARQ_FINAL "julius_arq"
#define ARQ_TEMP  "julius_arq.tmp"

static int gravar_tudo(FILE *arq, Conta_geral *conta_origem,Lancamento *sentinela)
{
    int v = versao;

    if (fwrite(num_magico, sizeof(char) * 4, 1, arq) != 1) {
        return 0;
    }
    if (fwrite(&v, sizeof(int), 1, arq) != 1) {
        return 0;
    }
    if (conta_salvar_contas(conta_origem, arq) == 0) {
        return 0;
    }
    if (lancamento_salvar(sentinela, arq) == 0) {
        return 0;
    }
    return 1;
}

int persistencia_salvar_estado(Conta_geral *conta_origem,Lancamento *sentinela){

    printf("Voce deseja salvar seu programa ate o momento atual e encerrar o programa?\n");
    printf("1 - Sim\n");
    printf("0 - Nao\n");
    int escolha;
    int r = scanf("%d", &escolha);
    auxiliares_verificar_letra(&escolha, r);
    if(escolha == 1){
        FILE *arq = fopen(ARQ_TEMP, "wb");
        if (arq == NULL) {
            return 0;
        }

        int ok = gravar_tudo(arq, conta_origem, sentinela);

        if (fclose(arq) != 0) {   
            ok = 0;
        }

        if (ok == 0) {
            remove(ARQ_TEMP); 
            return 0;
        }
        if (rename(ARQ_TEMP, ARQ_FINAL) != 0) {
                remove(ARQ_FINAL);
                if (rename(ARQ_TEMP, ARQ_FINAL) != 0) {
                    remove(ARQ_TEMP);
                    return 0;
                }
            }
    }
    return 1;
}