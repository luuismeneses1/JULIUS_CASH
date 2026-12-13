#include "extrato.h"
#include <stdio.h>
#include <string.h>
#include "auxiliares.h"
#include "conta.h"
#include "partidas.h"
#include "atributos.h"

static uint32_t extrato_escolher_atributo(const char *titulo)
{
    int op = 0;
    printf("\n%s\n", titulo);
    printf("0 - Nenhum\n");
    printf("1 - Conciliado\n");
    printf("2 - Estornado\n");
    printf("3 - Agendado\n");
    printf("4 - Importado\n");
    printf("5 - Revisao\n");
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

static int extrato_lancamento_no_periodo(const Lancamento *lanc, int inicio, int fim)
{
    return (lanc->data_total >= inicio && lanc->data_total <= fim);
}


void Menu_Extrato(int *caso_escolhido_extrato)
{
    printf("\n========== EXTRATO ==========\n");
    printf("======== Escolha uma das opcoes abaixo: ======== \n");
    printf("Opcao 1 : Listar todos os lancamentos\n");
    printf("Opcao 2 : Consultar por conta\n");
    printf("Opcao 3 : Listar importados\n");
    printf("Opcao 4 : Listar com filtro personalizado\n");
    printf("Opcao 5 : Voltar ao menu principal\n");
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
        lancamentos_listar(sentinela, 0u, 0u);
        break;

    case 2:
        extrato_consultar_conta(sentinela);
        break;

    case 3:
        lancamentos_listar(sentinela, ATRIBUTO_IMPORTADO, 0u);
        break;

    case 4: {
        uint32_t obrig = extrato_escolher_atributo("Atributo obrigatorio:");
        uint32_t proib = extrato_escolher_atributo("Atributo proibido:");
        lancamentos_listar(sentinela, obrig, proib);
        break;
    }

    case 5:
        printf("Voltando ao menu principal...\n");
        break;

    default:
        printf("Opcao invalida\n");
    }
}

void Extrato(Lancamento *sentinela)
{
    int caso_escolhido_extrato = 0;
    while (caso_escolhido_extrato != 5) {
        Menu_Extrato(&caso_escolhido_extrato);
        Casos_Extrato(caso_escolhido_extrato, sentinela);
    }
}


void extrato_consultar_periodo(FILE *saida,Lancamento *sentinela,
                               const char *codigo_conta,
                               int data_inicio,
                               int data_fim)
{


// verificar qual é a saida
    int csv= (saida!=stdout);
    if (sentinela == NULL || codigo_conta == NULL) {
        return;
    }

    if (data_inicio > data_fim) {
        int tmp = data_inicio;
        data_inicio = data_fim;
        data_fim = tmp;
        
        printf("Aviso: data inicial maior que a final. Intervalo foi ajustado automaticamente.\n");
    }

    long long saldo_acumulado = 0LL;
    int encontrou = 0;

    // cabeçario
    if(csv){
    fprintf(saida,"data;descricao;tipo;valor;saldo\n");}
    else{
    printf("\n--- EXTRATO POR PERIODO (%s) ---\n", codigo_conta);
}
    /*Percorre a lista de lancamentos*/
    for (Lancamento *p = sentinela->prox; p != sentinela; p = p->prox) {
        /*Para o laço quando passa do fim do periodo*/
        if (p->data_total > data_fim) break;

        /*Percorre as partidas do lancamento atual*/
        for (int i = 0; i < p->quantidade_partidas; i++) {
            if (strcmp(p->partidas[i].codigo_conta, codigo_conta) != 0) {
                continue;
            }

            long long delta = 0LL;
            if (strcmp(p->partidas[i].tipo, "Credito") == 0) {
                delta = p->partidas[i].valor_centavos;
            } else if (strcmp(p->partidas[i].tipo, "Debito") == 0) {
                delta = -p->partidas[i].valor_centavos;
            }

            /* Tudo que veio antes do periodo entra no saldo acumulado inicial */
            saldo_acumulado += delta;

            /* So imprime as linhas que estao dentro do periodo informado */
            if (extrato_lancamento_no_periodo(p, data_inicio, data_fim)) {
                encontrou = 1;
                // se estiver ativado
                if(csv){;
                fprintf(saida,"%02d/%02d/%04d;%s;%s;",p->data_dia, p->data_mes, p->data_ano,p->descricao, p->partidas[i].tipo);
                conta_imprimir_dinheiro_em(saida,p->partidas[i].valor_centavos);
               // porque é o separador 
                fprintf(saida,";");
                conta_imprimir_dinheiro_em(saida,saldo_acumulado);
                fprintf(saida,"\n");
                }

               else{fprintf(saida,"%02d/%02d/%04d | %s | %s | ",
                       p->data_dia, p->data_mes, p->data_ano,
                       p->descricao, p->partidas[i].tipo);
                conta_imprimir_dinheiro(p->partidas[i].valor_centavos);
                printf(" | Saldo: ");
                conta_imprimir_dinheiro(saldo_acumulado);
                fprintf(saida,"\n");}
            }
        }
    }

    if (!encontrou) {
        printf("Nenhum lancamento encontrado no periodo.\n");
    }
if(!csv){
    fprintf(saida,"Saldo acumulado ate o fim do periodo: ");}

    if(csv){
        fprintf(saida,"Saldo total;;;;");
    }
    conta_imprimir_dinheiro_em(saida,saldo_acumulado);
    fprintf(saida,"\n");
}