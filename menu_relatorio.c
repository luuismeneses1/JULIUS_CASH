#include <stdio.h>
#include "menu_relatorio.h"
#include "relatorio.h"
#include "auxiliares.h"

void relatorio_contas_balancete(Conta_geral *conta_geral, Lancamento *sentinela);
void relatorio_extrato_conta(Conta_geral *conta_geral, Lancamento *sentinela);

void relatorios_menu(Conta_geral *conta_geral, Lancamento *sentinela){
    int opcao = -1;

    while(opcao != 0){
        printf("\n===== RELATORIOS =====\n");
        printf("1 - Balancete de verificacao\n");
        printf("2 - Extrato de conta por periodo\n");
        // 3 - Exportar CSV: entra aqui depois
        printf("0 - Voltar\n");
        printf("Escolha: ");

        int resultado = scanf("%d", &opcao);
        auxiliares_verificar_letra(&opcao, resultado);

        switch(opcao){
            case 1:
                relatorio_contas_balancete(conta_geral, sentinela);
                break;
            case 2:
                break;
            case 0:
                break;
            default:
                printf("Opcao invalida.\n");
        }
    }
}