#include <stdio.h>
#include <stdlib.h>

#include "auxiliares.h"
#include "conta.h"
#include "extrato.h"
#include "historico.h"
#include "lancamentos.h"
#include "menu.h"
#include "menu_lancamentos.h"
#include "saida.h"
#include "persistencia.h"
#include "leitor.h"
#include "menu_relatorio.h"

void casos(int *opc, Conta_geral *conta_origem, Lancamento *sentinela,
           Historico *historico)
{
    switch (*opc) {
    case 1:
        conta_cadastrar(conta_origem);
        break;
    case 2: {
        if (Conta_quantidade(conta_origem) < 2) {
            printf("Cadastre pelo menos duas contas primeiro.\n");
            auxiliares_delay(1500);
            break;
        }
        menu_lancamentos_iniciar(conta_origem, sentinela, historico);
        break;
    }
    case 3:
        conta_listar(conta_origem);
        break;
    case 4:
        conta_saldo(conta_origem);
        break;
    case 5:
        Extrato(sentinela);
        break;
   
    
    case 6: {
        // precisa de pelo menos 2 contas uma do banco e outra da contrapartida
        if (Conta_quantidade(conta_origem) < 2) {
            printf("Cadastre pelo menos duas contas primeiro.\n");
            auxiliares_delay(1500);
            break;
        }

        char nome_arquivo[256];

        printf("Digite o nome do arquivo CSV (ex: extrato.csv): ");
        scanf("%255s", nome_arquivo); // 

        leitura(nome_arquivo, conta_origem, sentinela);
        break;
    }
    case 7:{
    relatorios_menu(conta_origem, sentinela);
    break;
    }
    case 8: {
    int sair = 1;   

    if (persistencia_salvar_estado(conta_origem,sentinela) == 0) {
        printf("Nao foi possivel salvar os dados.\n");
        printf("Deseja sair mesmo assim?\n");
        printf("1 - Sim\n");
        printf("0 - Nao\n");
        scanf("%d", &sair);
    }

    if (sair == 1) {
        printf("Saindo do programa...\n");
        saida_liberacao(conta_origem, sentinela, historico);
       
    }
     else {
    *opc = 0;   
    }
    break;}
       
    default:
        printf("Opcao invalida\n");
    }
    
}

int main(void)
{
    Conta_geral *conta_origem = contas_criar();
    Lancamento *sentinela = lancamentos_criar_sentinela();
    Historico *historico = historico_criar();

    if (conta_origem == NULL || sentinela == NULL || historico == NULL) {
        saida_liberacao(conta_origem, sentinela, historico);

        printf("Erro de memoria\n");

        return 1;
    }
    if(persistencia_menu() == 1){
        persistencia_carregar_estado(conta_origem, sentinela);
    }
    int caso_escolhido = 0;
    while (caso_escolhido != 8) {
        menu_inicial(
            &caso_escolhido); // Chama o menu e recebe a opção selecionada
        casos(&caso_escolhido, conta_origem, sentinela, historico);
        auxiliares_delay(1000);
    }
    return 0;
}