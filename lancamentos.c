#include "lancamentos.h"
#include "conta.h"
#include "partidas.h"
#include "auxiliares.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


void lancamentos_criar(Conta v_contas[], int qnt_contas, Lancamento *lancamento,int *qnt_lancamentos,int *lanc_capacidade,Lancamento **cofre_lancamentos){
    char conta_origem[20];
    char conta_destino[20];
    int pos_origem;
    int pos_destino;
    long long valor_centavos;
    long long total_debito = 0;
    long long total_credito = 0;
    int continuar = 1;

    *cofre_lancamentos=auxiliares_realocar_memoria(lanc_capacidade,qnt_lancamentos,*cofre_lancamentos,sizeof(*lancamento));
    
    printf("----------- Novo Lancamento -----------\n");
    printf("Digite a Data (DD/MM/AAAA):\n");  //Pegando A Data 
    scanf("%10s", lancamento->data);

    printf("Digite a Descricao: "); //Pegando a Descrição
    scanf(" %99[^\n]", lancamento->descricao);    

    while(continuar){
        
        printf("\n----------- NOVA PARTIDA -----------\n");
        
        printf("Digite o codigo da conta de origem ou 0 para cancelar:");
        scanf("%19s", conta_origem);
        if (strcmp(conta_origem, "0") == 0) {
                     goto cancelar;
        }

        pos_origem = conta_encontrar(conta_origem, v_contas, qnt_contas);

        while (pos_origem == -1 ||
                conta_tem_filhos(conta_origem, v_contas, qnt_contas)) {

                if (pos_origem == -1) {
                    printf("Conta de origem inexistente.\n");
                } else {
                    printf("A conta de origem possui contas filhas.\n");
                }

                printf("Digite outro codigo de origem ou 0 para cancelar: ");
                scanf("%19s", conta_origem);

                if (strcmp(conta_origem, "0") == 0) {
                     goto cancelar;
                }

                pos_origem = conta_encontrar(conta_origem,v_contas,qnt_contas);
            }
        printf("Digite o codigo da conta de destino: ");
        scanf("%19s", conta_destino);

        pos_destino = conta_encontrar(
            conta_destino,
            v_contas,
            qnt_contas
        );

        while (pos_destino == -1 ||
            conta_tem_filhos(conta_destino, v_contas, qnt_contas) ||
            pos_destino == pos_origem) {

            if (pos_destino == -1) {
                printf("Conta de destino inexistente.\n");
            } else if (pos_destino == pos_origem) {
                printf("Origem e destino devem ser contas diferentes.\n");
            } else {
                printf("A conta de destino possui contas filhas.\n");
            }

            printf("Digite outro codigo de destino ou 0 para cancelar: ");
            scanf("%19s", conta_destino);

            if (strcmp(conta_destino, "0") == 0) {
                 goto cancelar;
            }

            pos_destino = conta_encontrar(
                conta_destino,
                v_contas,
                qnt_contas
            );
        }

        printf("\n");
        valor_centavos = conta_ler_valor_centavos();
        
        while(valor_centavos <= 0){   /*Verifica o Valor */
            printf("Valor invalido, o valor deve ser maior que zero\n");
            printf("Digite Novamente:");
            valor_centavos = conta_ler_valor_centavos();
        }
        int indice = lancamento->quantidade_partidas;
        Partida *novo = realloc( lancamento->partidas, (indice + 2) * sizeof(Partida) );
        
        if (novo == NULL)
        {
            printf("Erro ao reservar memoria para as partidas.\n");
            goto cancelar;
        }

        lancamento->partidas = novo;

        /* Partida da origem: DEBITO = perde (de onde o valor sai) */
        strcpy(lancamento->partidas[indice].codigo_conta, conta_origem);
        lancamento->partidas[indice].valor_centavos = valor_centavos;
        strcpy(lancamento->partidas[indice].tipo, "Debito");

        /* Partida do destino: CREDITO = ganha (para onde o valor vai) */
        strcpy(lancamento->partidas[indice + 1].codigo_conta, conta_destino);
        lancamento->partidas[indice + 1].valor_centavos = valor_centavos;
        strcpy(lancamento->partidas[indice + 1].tipo, "Credito");

        lancamento->quantidade_partidas += 2;


    printf("\nDeseja adicionar outra partida?\n");  //Pergunta se quer outro lançamento(Precisa de 2 no minimo)
    printf("1 - Sim\n");
    printf("0 - Nao\n");
    scanf("%d", &continuar);
    }   
        for (int i = 0; i < lancamento->quantidade_partidas; i++) {
        if (strcmp(lancamento->partidas[i].tipo, "Debito") == 0)
            total_debito += lancamento->partidas[i].valor_centavos;
        else if (strcmp(lancamento->partidas[i].tipo, "Credito") == 0)
            total_credito += lancamento->partidas[i].valor_centavos;
    }
    if (total_debito != total_credito) {
        printf("\nTotal de debitos (R$");
        printf("%lld,%02lld", total_debito / 100, total_debito % 100);
        printf(") diferente do total de creditos (R$");
        printf("%lld,%02lld", total_credito / 100, total_credito % 100);
        printf(").\n");
        goto cancelar;
    }

    for (int i = 0; i < lancamento->quantidade_partidas; i++) {
        int posicao = conta_encontrar(
            lancamento->partidas[i].codigo_conta,
            v_contas,
            qnt_contas
        );
        int perde = (strcmp(lancamento->partidas[i].tipo, "Debito") == 0);

        if (!conta_atualizar_saldo(&v_contas[posicao],
                             lancamento->partidas[i].valor_centavos,
                             perde ? 1 : 0,
                             lancamento->partidas[i].tipo)) {
            printf("Erro ao atualizar o saldo da conta %s.\n",
                   lancamento->partidas[i].codigo_conta);
            goto cancelar;
        }   
    }
    printf("\n========== RESUMO DO LANCAMENTO ==========\n");

    printf("Data: %s\n", lancamento->data);
    printf("Descricao: %s\n", lancamento->descricao);

    for (int i = 0; i < lancamento->quantidade_partidas; i++)
    {
        int posicao = conta_encontrar(
            lancamento->partidas[i].codigo_conta,
            v_contas,
            qnt_contas
        );

        printf("\nConta: %s - %s\n",
               lancamento->partidas[i].codigo_conta,
               v_contas[posicao].nome);

        int recebendo = (strcmp(lancamento->partidas[i].tipo, "Credito") == 0);

        printf("Tipo: %s (%s)\n",
               lancamento->partidas[i].tipo,
               recebendo ? "RECEBENDO - saldo aumenta" : "SAINDO - saldo diminui");

        printf("Valor: ");
        conta_imprimir_dinheiro(lancamento->partidas[i].valor_centavos);
        printf("\n");
    }

    printf("\n");
    printf("\nLancamento realizado com sucesso!\n");

    // Guardar o lancamento 
    (*cofre_lancamentos)[*qnt_lancamentos] = *lancamento;
    (*qnt_lancamentos)++;

    return;

    cancelar:
        printf("\nLancamento cancelado.\n");

        free(lancamento->partidas);
        lancamento->partidas = NULL;
        lancamento->quantidade_partidas = 0;    
}
    
    
void lancamentos_listar(int *qnt_lancamentos, Lancamento **cofre_lancamentos){

    if(*qnt_lancamentos == 0){
        printf("Nenhum lancamento registrado.\n");
        return;
    }

    printf("-------------- LISTANDO LANCAMENTOS -----------\n");

    for(int i = 0; i < *qnt_lancamentos; i++){
        // é so um apelido pra eu nao reescreever a bomba de baixo
        Lancamento *l = &(*cofre_lancamentos)[i];

        printf("------ Lancamento %d ------\n", i + 1);

        printf("Data: %s\n", l->data);
        printf("Descricao: %s\n", l->descricao);

        // o for das partidas
        for(int j = 0; j < l->quantidade_partidas; j++){
            printf("  %s | %s | Valor: R$", l->partidas[j].codigo_conta, l->partidas[j].tipo);  
            conta_imprimir_dinheiro(l->partidas[j].valor_centavos);      
        }  
    }
}