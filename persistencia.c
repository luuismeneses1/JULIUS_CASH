#include <stdio.h>
#include <string.h>
#include "persistencia.h"
#include "auxiliares.h"
#include "conta.h"
#include "lancamentos.h"

#define num_magico "CASH"
#define versao 15061718
#define ARQ_FINAL "julius_arq"
#define ARQ_TEMP  "julius_arq.tmp"

static int persistencia_gravar_tudo(FILE *arq, Conta_geral *conta_origem,Lancamento *sentinela)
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

        int ok = persistencia_gravar_tudo(arq, conta_origem, sentinela);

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

int persistencia_carregar_estado(Conta_geral *conta_origem, Lancamento *sentinela)
{
    if (conta_origem == NULL || sentinela == NULL) {
        printf("Erro: estruturas de estado invalidas.\n");
        return 0;
    }

    FILE *arq = fopen(ARQ_FINAL, "rb");
    if (arq == NULL) {
        printf("Arquivo '%s' nao encontrado. Iniciando com estado vazio.\n", ARQ_FINAL);
        return 0;
    }

    char magic[4];
    if (fread(magic, sizeof(char), 4, arq) != 4) {
        printf("Erro: arquivo '%s' truncado ao ler numero magico.\n", ARQ_FINAL);
        fclose(arq);
        return 0;
    }

    if (memcmp(magic, num_magico, 4) != 0) {
        printf("Erro: arquivo '%s' corrompido ou formato invalido (magic incorreto).\n",
               ARQ_FINAL);
        fclose(arq);
        return 0;
    }

    int versao_lida = 0;
    if (fread(&versao_lida, sizeof(int), 1, arq) != 1) {
        printf("Erro: arquivo '%s' truncado ao ler versao.\n", ARQ_FINAL);
        fclose(arq);
        return 0;
    }

    if (versao_lida != versao) {
        printf("Erro: versao %d incompativel com a esperada (%d).\n",
               versao_lida, versao);
        fclose(arq);
        return 0;
    }

    if (!conta_carregar_contas(conta_origem, arq)) {
        printf("Erro ao carregar contas de '%s'.\n", ARQ_FINAL);
        fclose(arq);
        return 0;
    }

    if (!lancamento_carregar(sentinela, arq)) {
        printf("Erro ao carregar lancamentos de '%s'.\n", ARQ_FINAL);
        fclose(arq);
        return 0;
    }

    if (fgetc(arq) != EOF) {
        printf("Erro: arquivo '%s' corrompido (bytes extras inesperados).\n",
               ARQ_FINAL);
        fclose(arq);
        return 0;
    }

    fclose(arq);
    printf("Estado carregado de '%s' com sucesso.\n", ARQ_FINAL);
    return 1;
}

int persistencia_menu(){
    int escolha;
    printf("===============================================================================================");
    printf("\nVoce deseja abrir o programa salvo anteriormente?\n");
    printf("1 - Sim\n");
    printf("0 - Nao\n");
    scanf("\n%d",&escolha);
    printf("===============================================================================================\n");
    return escolha;
}