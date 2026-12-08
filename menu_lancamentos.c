#include "menu_lancamentos.h"
#include <stdio.h>
#include <stdint.h>
#include "atributos.h"
#include "auxiliares.h"
#include "conta.h"
#include "historico.h"
#include "lancamentos.h"

static uint32_t menu_lancamentos_escolher_atributo(void)
{
    int op = 0;
    printf("\nEscolha o atributo:\n");
    printf("1 - Conciliado\n");
    printf("2 - Estornado\n");
    printf("3 - Agendado\n");
    printf("4 - Importado\n");
    printf("5 - Revisao\n");
    printf("0 - Cancelar\n");
    printf("Opcao: ");

    int r = scanf("%d", &op);
    auxiliares_verificar_letra(&op, r);

    switch (op) {
        case 1: return ATRIBUTO_CONCILIADO;
        case 2: return ATRIBUTO_ESTORNADO;
        case 3: return ATRIBUTO_AGENDADO;
        case 4: return ATRIBUTO_IMPORTADO;
        case 5: return ATRIBUTO_REVISAO;
        default: return 0u;
    }
}


static void menu_lancamentos_alterar_atributos(Lancamento *sentinela)
{
    if (sentinela == NULL || sentinela->prox == sentinela) {
        printf("Nenhum lancamento registrado.\n");
        auxiliares_delay(1000);
        return;
    }

    int total = 0;
    Lancamento *p = sentinela->prox;
    printf("\n--- Lancamentos disponiveis ---\n");
    while (p != sentinela) {
        total++;
        printf("%d - %02d/%02d/%04d | %s\n",
               total, p->data_dia, p->data_mes, p->data_ano, p->descricao);
        p = p->prox;
    }

    int indice = 0;
    printf("Escolha o numero do lancamento (0 para cancelar): ");
    int r = scanf("%d", &indice);
    auxiliares_verificar_letra(&indice, r);

    if (indice <= 0 || indice > total) {
        printf("Operacao cancelada ou indice invalido.\n");
        auxiliares_delay(1000);
        return;
    }

    Lancamento *alvo = sentinela->prox;
    for (int i = 1; i < indice; i++) {
        alvo = alvo->prox;
    }

    int acao = 0;
    printf("\n1 - Marcar atributo\n");
    printf("2 - Desmarcar atributo\n");
    printf("3 - Alternar atributo\n");
    printf("0 - Cancelar\n");
    printf("Escolha: ");

    r = scanf("%d", &acao);
    auxiliares_verificar_letra(&acao, r);

    if (acao < 1 || acao > 3) {
        printf("Operacao cancelada.\n");
        auxiliares_delay(1000);
        return;
    }

    uint32_t masc = menu_lancamentos_escolher_atributo();
    if (masc == 0u) {
        printf("Operacao cancelada.\n");
        auxiliares_delay(1000);
        return;
    }

    if (acao == 1) {
        atributos_marcar(&alvo->atributos, masc);
        printf("Atributo marcado com sucesso.\n");
    } else if (acao == 2) {
        atributos_desmarcar(&alvo->atributos, masc);
        printf("Atributo desmarcado com sucesso.\n");
    } else if (acao == 3) {
        atributos_alternar(&alvo->atributos, masc);
        printf("Atributo alternado com sucesso.\n");
    }
    auxiliares_delay(1000);
}

static void menu_lancamentos_submenu(int *lancamento_escolhido)
{
    printf("========== Lancamento ==========\n");
    printf("======== Escolha uma das opcoes abaixo: ======== \n");
    printf("Opcao 1 : Fazer um Lancamento\n");
    printf("Opcao 2:  Desfazer\n");
    printf("Opcao 3:  Refazer\n");
    printf("Opcao 4:  Alterar atributos de um lancamento\n");
    printf("Opcao 5:  Voltar ao menu principal\n");
    printf("==================================================================="
           "=========================\n");

    int r = scanf("%d", lancamento_escolhido);
    auxiliares_verificar_letra(lancamento_escolhido, r);
}

static void menu_lancamentos_casos(int opc, Conta_geral *conta_origem,
                                   Lancamento *sentinela, Historico *historico)
{
    switch (opc) {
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
        menu_lancamentos_alterar_atributos(sentinela);
        break;

    case 5:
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
    while (lancamento_escolhido != 5) {
        menu_lancamentos_submenu(&lancamento_escolhido);
        menu_lancamentos_casos(lancamento_escolhido, conta_origem, sentinela,
                               historico);
    }
}


