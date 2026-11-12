#include "extrato.h"
#include "partidas.h"
#include "auxiliares.h"
#include "conta.h"
#include <string.h>
#include <stdio.h>


void Menu_Extrato(int *caso_escolhido_extrato){
    printf("\n========== EXTRATO ==========\n");
    printf("======== Escolha uma das opcoes abaixo: ======== \n");
    printf("Opcao 1 : Listar todos os lancamentos\n");
    printf("Opcao 2 : Consultar por conta\n");
    printf("Opcao 3 : Voltar ao menu principal\n");
    printf("============================================================================================\n");

    scanf("%d", caso_escolhido_extrato );
}


void extrato_consultar_conta(Lancamento *sentinela ){
    char conta_origem[20];
    int encontrar_conta = 0;
    printf("Digite a codigo da Conta Origem(ex: 1.1.2):");
    scanf("%19s", conta_origem);
    Lancamento *contas = sentinela->prox; 
    while(contas != sentinela){
        int pertence_conta = 0;
        for(int i = 0; i < contas->quantidade_partidas; i++){
            if(strcmp(contas->partidas[i].codigo_conta, conta_origem) == 0){
                pertence_conta = 1;
                break;
            }
        }
        if (pertence_conta == 1){
            int num_lanc = 1;
            int escolha = 0;
            while(escolha != 3){
                encontrar_conta = 1;
                printf("\n----- Lancamento encontrado -----\n\n");
                printf("Data: %02d/%02d/%04d\n", contas->data_dia,contas->data_mes,contas->data_ano);
                printf("Descricao: %s\n", contas->descricao);

                for(int i = 0; i < contas->quantidade_partidas; i++){
                    printf("Conta: %s | Tipo: %s | Valor: R$ ", contas->partidas[i].codigo_conta, contas->partidas[i].tipo);
                    conta_imprimir_dinheiro(contas->partidas[i].valor_centavos);
                }
                printf("\n1 - Proxima pagina\n");
                printf("2 - Pagina anterior\n");
                printf("3 - Voltar ao menu\n");
                printf("Escolha: ");    
                scanf("%d", &escolha);
                switch (escolha) {
                        case 1:
                            if (contas->prox != sentinela) {
                                contas = contas->prox;
                                num_lanc++;
                                printf("passando...\n");
                                auxiliares_delay(1000);
                            } else {
                                printf("Voce ja esta na ultima pagina.\n");
                                auxiliares_delay(1000);
                            }
                            break;

                        case 2:
                            if (contas->ant != sentinela) {
                                contas = contas->ant;
                                num_lanc--;
                                printf("voltando...\n");
                                auxiliares_delay(1000);
                            } else {
                                printf("Voce ja esta na primeira pagina.\n");
                            }
                            break;

                        case 3:
                        printf("Voltando ao menu...");
                            auxiliares_delay(1000);
                            break;

                        default:
                            printf("Opcao invalida.\n");
                    }
                 }
            }
            contas = contas->prox; 
        }
    if (encontrar_conta == 0) {
        printf("\nNenhum lancamento encontrado para essa conta.\n");
        auxiliares_delay(1000);
    }
}
void Casos_Extrato(int opc, Lancamento *sentinela ){
    switch (opc)
    {
    case 1:lancamentos_listar(sentinela);break;
     
    case 2:extrato_consultar_conta(sentinela); break;

    case 3:printf("Voltando ao menu principal...\n");break;

    default : printf("Opcao invalida\n");
}}

void Extrato(Lancamento *sentinela){
    int caso_escolhido_extrato = 0;
    while(caso_escolhido_extrato!= 3){
        Menu_Extrato(&caso_escolhido_extrato); // Menu De Extrato
        Casos_Extrato(caso_escolhido_extrato, sentinela);
    }
}