#include "extrato.h"
#include <stdio.h>
#include <string.h>
#include "auxiliares.h"
#include "conta.h"
#include "partidas.h"

void Menu_Extrato(int *caso_escolhido_extrato)
{
    printf("\n========== EXTRATO ==========\n");
    printf("======== Escolha uma das opcoes abaixo: ======== \n");
    printf("Opcao 1 : Listar todos os lancamentos\n");
    printf("Opcao 2 : Consultar por conta\n");
    printf("Opcao 3 : Voltar ao menu principal\n");
    printf("==================================================================="
           "=========================\n");

    int r = scanf("%d", caso_escolhido_extrato);
    auxiliares_verificar_letra(caso_escolhido_extrato, r);
}

static int lancamento_tem_conta(const Lancamento *lancamento,
                                const char *codigo_conta)
{
    for (int i = 0; i < lancamento->quantidade_partidas; i++) {
        if (strcmp(lancamento->partidas[i].codigo_conta, codigo_conta) == 0) {
            return 1;
        }
    }

    return 0;
}

static Lancamento *proximo_lancamento_conta(Lancamento *atual,
                                            Lancamento *sentinela,
                                            const char *codigo_conta)
{
    Lancamento *p = atual->prox;

    while (p != sentinela) {
        if (lancamento_tem_conta(p, codigo_conta)) {
            return p;
        }

        p = p->prox;
    }

    return NULL;
}

static Lancamento *anterior_lancamento_conta(Lancamento *atual,
                                             Lancamento *sentinela,
                                             const char *codigo_conta)
{
    Lancamento *p = atual->ant;

    while (p != sentinela) {
        if (lancamento_tem_conta(p, codigo_conta)) {
            return p;
        }

        p = p->ant;
    }

    return NULL;
}

void extrato_consultar_conta(Lancamento *sentinela)
{
    char conta_origem[20];

    printf("Digite o codigo da Conta Origem (ex: 1.1.2): ");
    if (scanf("%19s", conta_origem) != 1) {
        return;
    }

    // Procura o primeiro lançamento da conta.
    Lancamento *atual = sentinela->prox;

    while (atual != sentinela && !lancamento_tem_conta(atual, conta_origem)) {
        atual = atual->prox;
    }

    // Verifica se encontrou algum lançamento.
    if (atual == sentinela) {
        printf("\nNenhum lancamento encontrado para essa conta.\n");
        auxiliares_delay(1000);
        return;
    }

    int escolha = 0;
    int pagina = 1;

    while (escolha != 3) {

        printf("\n----- Lancamento encontrado -----\n");
        printf("Pagina: %d\n", pagina);

        printf("Data: %02d/%02d/%04d\n", atual->data_dia, atual->data_mes,
               atual->data_ano);

        printf("Descricao: %s\n", atual->descricao);

        for (int i = 0; i < atual->quantidade_partidas; i++) {
            printf("Conta: %s | Tipo: %s | Valor: R$ ",
                   atual->partidas[i].codigo_conta, atual->partidas[i].tipo);

            conta_imprimir_dinheiro(atual->partidas[i].valor_centavos);
        }

        printf("\n1 - Proxima pagina\n");
        printf("2 - Pagina anterior\n");
        printf("3 - Voltar ao menu\n");
        printf("Escolha: ");

        if (scanf("%d", &escolha) != 1) {
            printf("Entrada invalida.\n");
            auxiliares_delay(1000);
            return;
        }

        switch (escolha) {

        case 1: {
            Lancamento *proximo =
                proximo_lancamento_conta(atual, sentinela, conta_origem);

            if (proximo != NULL) {
                atual = proximo;
                pagina++;
            } else {
                printf("\nVoce ja esta na ultima pagina.\n");
                auxiliares_delay(1000);
            }
            break;
        }

        case 2: {
            Lancamento *anterior =
                anterior_lancamento_conta(atual, sentinela, conta_origem);

            if (anterior != NULL) {
                atual = anterior;
                pagina--;
            } else {
                printf("\nVoce ja esta na primeira pagina.\n");
                auxiliares_delay(1000);
            }
            break;
        }

        case 3:
            printf("\nVoltando ao menu...");
            auxiliares_delay(1000);
            break;

        default:
            printf("\nOpcao invalida.\n");
            auxiliares_delay(1000);
        }
    }
}
void Casos_Extrato(int opc, Lancamento *sentinela)
{
    switch (opc) {
    case 1:
        lancamentos_listar(sentinela);
        break;

    case 2:
        extrato_consultar_conta(sentinela);
        break;

    case 3:
        printf("Voltando ao menu principal...\n");
        break;

    default:
        printf("Opcao invalida\n");
    }
}

void Extrato(Lancamento *sentinela)
{
    int caso_escolhido_extrato = 0;
    while (caso_escolhido_extrato != 3) {
        Menu_Extrato(&caso_escolhido_extrato); // Menu De Extrato
        Casos_Extrato(caso_escolhido_extrato, sentinela);
    }
}