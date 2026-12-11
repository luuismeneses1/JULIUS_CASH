#include "menu.h"
#include "auxiliares.h"
#include <stdio.h>

void menu_inicial(int *caso_escolhido)
{

    printf("==================================================================="
           "=========================\n");
    printf("Iniciando Contabilidade Pessoal !!\n");
    printf("==================================================================="
           "=========================\n");

    printf("------- Escolha uma das opcoes abaixo: ---------- \n");
    printf("Opcao 1 : Cadastrar uma nova conta\n");
    printf("Opcao 2 : Fazer lancamento\n");
    printf("Opcao 3 : Listar Contas \n");
    printf("Opcao 4 : Consultar Saldo \n");
    printf("Opcao 5 : Extrato \n");
    printf("Opcao 6: Importar extrato (CSV)\n");
    printf("Opcao 7 : Relatorios\n");
    printf("Opcao 8: Sair do programa e Salvar\n");
    
    printf("-------------------------------------------------------------------"
           "---------------------------\n");

    int r = scanf("%d", caso_escolhido);
    auxiliares_verificar_letra(caso_escolhido, r);
}