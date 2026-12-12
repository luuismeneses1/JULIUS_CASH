#include <stdio.h>
#include "menu_relatorio.h"
#include "relatorio.h"
#include "auxiliares.h"
#include "extrato.h"

void relatorio_contas_balancete(Conta_geral *conta_geral, Lancamento *sentinela);
void relatorio_extrato_conta(Conta_geral *conta_geral, Lancamento *sentinela);


// restante da linha digitada não importa  
static void limpar_entrada(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}
// Retorna a data como AAAAMMDD com aquela continha ali embaixo 
static int ler_data(const char *mensagem)
{
    int dia, mes, ano;

    while (1) {
        printf("%s (dd/mm/aaaa): ", mensagem);
        int lidos = scanf("%d/%d/%d", &dia, &mes, &ano);

        if (lidos == EOF) {
            return 0;
        }

        limpar_entrada();

        if (lidos == 3 && auxiliares_verificar_data(dia, mes, ano)) {
            return ano * 10000 + mes * 100 + dia;
        }

        printf("Data invalida. Tente novamente.\n");
    }
}
// Pergunta a data verifica se existe  limpa a entrada e manda para a funcao de consulta o periodo 
static void menu_extrato_por_periodo(Lancamento *sentinela)
{
    char codigo_conta[20];

    printf("\n================= EXTRATO POR PERIODO =================\n");
    printf("Digite o codigo da conta (ex: 1.1.2): ");
    if (scanf("%19s", codigo_conta) != 1) {
        return;
    }
    limpar_entrada();

    int data_inicio = ler_data("Data inicial");
    if (data_inicio == 0) {
        return;
    }

    int data_fim = ler_data("Data final");
    if (data_fim == 0) {
        return;
    }

    extrato_consultar_periodo(sentinela, codigo_conta, data_inicio, data_fim);
}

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
                menu_extrato_por_periodo(sentinela);
                break;
            case 0:
                break;
            default:
                printf("Opcao invalida.\n");
        }
    }
}