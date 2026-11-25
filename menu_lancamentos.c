#include "menu_lancamentos.h"
#include <stdio.h>
#include "auxiliares.h"
#include "conta.h"
#include "historico.h"
#include "lancamentos.h"

static void menu_lancamentos_submenu(int *lancamento_escolhido)
{
    printf("========== Lancamento ==========\n");
    printf("======== Escolha uma das opcoes abaixo: ======== \n");
    printf("Opcao 1 : Fazer um Lancamento\n");
    printf("Opcao 2:  Desfazer\n");
    printf("Opcao 3:  Refazer\n");
    printf("Opcao 4:  Voltar ao menu principal\n");
    printf("==================================================================="
           "=========================\n");

    int r = scanf("%d", lancamento_escolhido);
    auxiliares_verificar_letra(lancamento_escolhido, r);
}

static void menu_lancamentos_casos(int opc, Conta_geral *conta_origem,
                                   Lancamento *sentinela, Historico *historico)
{
    switch (opc) {
    // CRia o lancamento e o insere na pilha de desfazer
    case 1: {
        Lancamento *lancamento = lancamentos_criar(conta_origem, sentinela);
        if (lancamento != NULL) {
            if (!historico_registrar_inclusao(historico, lancamento)) {
                printf("Erro de memória: O lancamento não foi registrado na "
                       "pilha de desfazer.\n");
                auxiliares_delay(1000);
            }
        }

        break;
    }

    // Desfaz o ultimo lacamaneto criado
    case 2: {
        if (historico_desfazer(historico, conta_origem, sentinela)) {
            printf("Lancamento desfeito\n");
            auxiliares_delay(1000);
        } else {
            printf("Nada para desfazer\n");
            auxiliares_delay(1000);
        }
        break;
    }

    // Refaz o ultimo lancamento desfeito
    case 3: {
        if (historico_refazer(historico, conta_origem, sentinela)) {
            printf("Lancamento refeito\n");
            auxiliares_delay(1000);
        } else {
            printf("Nada para refazer\n");
            auxiliares_delay(1000);
        }
        break;
    }

    case 4:
        printf("Voltando ao menu principal...\n");
        auxiliares_delay(1000);
        break;

    default:
        printf("Opcao invalida\n");
        auxiliares_delay(1000);
    }
}

// Inicia o menu
void menu_lancamentos_iniciar(Conta_geral *conta_origem, Lancamento *sentinela,
                              Historico *historico)
{
    int lancamento_escolhido = 0;
    while (lancamento_escolhido != 4) {
        menu_lancamentos_submenu(&lancamento_escolhido);
        menu_lancamentos_casos(lancamento_escolhido, conta_origem, sentinela,
                               historico);
    }
}
