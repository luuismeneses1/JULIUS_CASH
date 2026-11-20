#include <stdio.h>
#include "menu_lancamentos.h"
#include"conta.h"
#include "lancamentos.h"
#include "historico.h"

static void menu_lancamentos_submenu(int *lancamento_escolhido){
    printf("========== Lancamento ==========\n");
    printf("======== Escolha uma das opcoes abaixo: ======== \n");
    printf("Opcao 1 : Fazer um Lancamento\n");
    printf("Opcao 2:  Voltar ao menu principal\n");
    printf("============================================================================================\n");

    scanf("%d", lancamento_escolhido );
}

static void menu_lancamento_casos(int opc, Conta_geral *conta_origem, Lancamento *sentinela ){
    switch (opc)
    {
    case 1:lancamentos_criar(conta_origem, sentinela);break;
    
    case 2:printf("Voltando ao menu principal...\n");break;

    default : printf("Opcao invalida\n");
}}

void menu_lancamentos_iniciar(Conta_geral *conta_origem ,Lancamento *sentinela, Historico *historico){
    int lancamento_escolhido = 0;
    while(lancamento_escolhido != 2){
        menu_lancamentos_submenu(&lancamento_escolhido);
        menu_lancamento_casos(lancamento_escolhido, conta_origem, sentinela);
    }
}
