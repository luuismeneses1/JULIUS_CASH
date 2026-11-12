#include "menu.h"
#include "conta.h"
#include "lancamentos.h"
#include "saida.h"
#include "extrato.h"
#include <stdio.h>
#include <stdlib.h>
#include "auxiliares.h"

void casos(int opc, Conta_geral *conta_origem,Lancamento *sentinela){
    switch (opc){
        case 1: conta_cadastrar(conta_origem);break;
        case 2: { if (Conta_quantidade(conta_origem) < 2) {
                    printf("Cadastre pelo menos duas contas primeiro.\n");
                    break;
                }
                lancamento(conta_origem,sentinela);
                break;
            }
        case 3: conta_listar(conta_origem);break;
        case 4: conta_saldo(conta_origem);break;
        case 5: Extrato(sentinela); break;
        case 6: {printf("Saindo do programa...\n");
                saida_liberacao(conta_origem,sentinela);
                break;}
        default : printf("Opcao invalida\n");
}}

int main(){
    Conta_geral *conta_origem = contas_criar();
    Lancamento *sentinela = lancamentos_criar_sentinela();

    int caso_escolhido = 0;
    while(caso_escolhido!=6){
        menu_inicial(&caso_escolhido); // Chama o menu e recebe a opção selecionada
        casos(caso_escolhido,conta_origem,sentinela);
        auxiliares_delay(1000);
    }
    return 0;
}