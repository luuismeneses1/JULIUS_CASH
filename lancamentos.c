#include "lancamentos.h"
#include "conta.h"
#include "partidas.h"
#include "auxiliares.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


void lancamentos_criar(Conta v_contas[], int qnt_contas, Lancamento *lancamento,int *qnt_lancamentos,int *lanc_capacidade,Lancamento **cofre_lancamentos){
    int total_debito = 0;
    int total_credito = 0;
    int continuar = 1;

// verificacao de memoria para armazenar os lancamentos

    *cofre_lancamentos=auxiliares_realocar_memoria(lanc_capacidade,qnt_lancamentos,*cofre_lancamentos,sizeof(*lancamento));


    printf("----------- Novo Lancamento -----------\n");
    printf("Digite a Data (DD/MM/AAAA):\n");  /*Pegando A Data*/
    scanf("%10s", lancamento->data);

    printf("Digite a Descricao: "); /*Pegando a Descrição*/
    scanf(" %99[^\n]", lancamento->descricao);

    lancamento->partidas = NULL;  /*Inicializa o Vetor Partidas zerado*/
    lancamento->quantidade_partidas = 0;

    while(continuar){
        Partida nova_partida;

        printf("\n----------- NOVA PARTIDA -----------\n");
        printf("Digite o codigo da conta:");
        scanf("%19s", nova_partida.codigo_conta);
        
        while (conta_igual(nova_partida.codigo_conta, v_contas, qnt_contas) == 0){  /*Procura a Conta*/
           printf("Conta inexistente:");
           printf("Digite Novamente o Codigo da Conta ou 0 Para sair:");
           scanf("%19s", nova_partida.codigo_conta);
           if (strcmp(nova_partida.codigo_conta, "0") == 0){    /*Cancela o lançamento */
            printf("Lancamento cancelado.\n");
            return;
           }
        }
        printf("Digite o tipo (Credito/Debito):"); /*Pega o Tipo */
        scanf("%7s", nova_partida.tipo);
        
        while(strcmp(nova_partida.tipo, "Credito") != 0 && strcmp(nova_partida.tipo, "Debito") != 0){  /*Verifica o Tipo*/
            printf("Tipo invalido!\n");
            printf("Digite debito ou credito: ");
            scanf("%7s", nova_partida.tipo);
        }
        printf("Digite Valor: ");
        scanf("%d", &nova_partida.valor); /*Pega o Valor*/
        
        while(nova_partida.valor <= 0){   /*Verifica o Valor */
            printf("Valor invalido, o valor deve ser maior que zero\n");
            printf("Digite Novamente:");
            scanf("%d", &nova_partida.valor);
        }
        
        Partida *novo = realloc(lancamento->partidas,(lancamento->quantidade_partidas + 1) *sizeof(Partida));  /*Aumenta os Vetores de Partidas */
        
        if(novo == NULL){   /*Verifica */
            printf("Erro de memoria\n");
            free(lancamento->partidas);
            lancamento->partidas = NULL;
            return;
        }

        lancamento->partidas = novo;
        lancamento->partidas[lancamento->quantidade_partidas] = nova_partida;
        lancamento->quantidade_partidas++;

        if(strcmp(nova_partida.tipo, "Debito") == 0){  /*Atualiza os Totais  */
            total_debito += nova_partida.valor;
        }
        else
        {
            total_credito += nova_partida.valor;
        }
        printf("\nTotal de Debitos: %d\n", total_debito); 
        printf("Total de Credito: %d\n", total_credito);
        printf("\nDeseja adicionar outra partida?\n");  /*Pergunta se quer outro lançamento(Precisa de 2 no minimo)*/
        printf("1 - Sim\n");
        printf("0 - Nao\n");
        scanf("%d", &continuar);
    }
    
    if(lancamento->quantidade_partidas < 2)  /*Verifica se teve duas partidas Pelo menos*/
    {
        printf("\nUm lancamento precisa ter pelo menos duas partidas.\n");
        free(lancamento->partidas);
        lancamento->partidas = NULL;
        lancamento->quantidade_partidas = 0;

        return;
    }

    if (total_debito != total_credito)  /*Verifica Se não é igual */
    {
        printf("\n========================================\n");
        printf("LANCAMENTO INVALIDO!\n");
        printf("Debitos:  %d\n", total_debito);
        printf("Creditos: %d\n", total_credito);
        printf("Os valores precisam ser iguais.\n");
        printf("========================================\n");

        free(lancamento->partidas);
        lancamento->partidas = NULL;
        lancamento->quantidade_partidas = 0;

        return;
    }
    for (int i = 0; i < lancamento->quantidade_partidas; i++){  /*Atualiza o Saldo, como? Faz um for onde percorre todas as partidas do lançamento. */
        int posicao = conta_encontrar( lancamento->partidas[i].codigo_conta,  v_contas,  qnt_contas ); /*Encontra a conta e passa a posiçao, como? lancamento que aponta para lancamento, dentro dele partidas e dentro de partidas ele acha o codigo_conta.  */
        if (posicao != -1){ 
            conta_atualizar_saldo( &v_contas[posicao], lancamento->partidas[i].valor);/*Aqui atualiza o saldo, dependendo do tipo da conta */

           /*/ printf("Conta: %s | Saldo: %lf\n", v_contas[posicao].nome, v_contas[posicao].saldo);Print temporario só para eu confirma,  fala tudo e como é dentro de um for fala tudo de cada conta */
        }
    }

    printf("\nLancamento realizado com sucesso!\n");
    // o local onde vou guardar as lancamentos, o indice e o lancamento
    // sempre lembrar de desempacotar
    (*cofre_lancamentos)[*qnt_lancamentos]=*lancamento;
    // O cofre agora e dono das partidas Zero o ponteiro daqui pro free do main
    lancamento->partidas = NULL;  
    // pra atualizar o contador da main
    (*qnt_lancamentos)++;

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
            printf("  %s | %s | %d\n", l->partidas[j].codigo_conta, l->partidas[j].tipo, l->partidas[j].valor);
        }
    }
}