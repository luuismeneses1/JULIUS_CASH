#include<stdio.h>
#include "menu.h"

void menu_inicial(int *caso_escolhido){

         printf("============================================================================================\n");
        printf("Iniciando Contabilidade Pessoal !!\n");
        printf("============================================================================================\n");

        printf("------- Escolha uma das opcoes abaixo: ---------- \n");
        printf("Opcao 1 : Cadastrar uma nova conta\n");
        printf("Opcao 2 : Fazer lancamento\n");
        printf("Opcao 3 : Listar Contas \n");
        printf("Opcao 4 : Consultar Saldo \n");
        printf("Opcao 5 : Listar lancamentos \n");
        printf("Opcao 6 : Sair do programa\n");
        printf("----------------------------------------------------------------------------------------------\n");

        scanf("%d",caso_escolhido);    
    
}