#include "menu.h"
#include "conta.h"
#include "lancamentos.h"
#include "saida.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>


void delay(int milissegundos) {
    clock_t inicio = clock();
    while (clock() < inicio + (milissegundos * (CLOCKS_PER_SEC / 1000)));
}


void casos(int opc, Conta **v_contas, int *qnt_contas, int *capacidade, int *qnt_lancamentos, Lancamento **lancamento_origem){
    switch (opc){
        case 1: conta_cadastrar(v_contas,qnt_contas,capacidade);break;
        case 2: { if (*qnt_contas < 2) {
                    printf("Cadastre pelo menos duas contas primeiro.\n");
                    break;
                }
                Lancamento lancamento = {0};
                lancamentos_criar(*v_contas, *qnt_contas, &lancamento,
                                qnt_lancamentos, lancamento_origem);
                break;
            }
        case 3: conta_listar(*v_contas,*qnt_contas);break;
        case 4: conta_saldo(*v_contas,*qnt_contas);break;
        case 5: lancamentos_listar(qnt_lancamentos,lancamento_origem); break;
        case 6: {printf("Saindo do programa...\n");
                saida_liberacao(*v_contas,*lancamento_origem);
                break;}
        default : printf("Opcao invalida\n");
}}





int main(){
    int capacidade = 20;
    int qnt_contas = 0;
    int qnt_lancamentos=0;
    // Armazenamento:

    // cofre das contas
    Conta *v_contas = (Conta*) malloc(capacidade * sizeof(Conta));
    if(v_contas == NULL){
        printf("erro de memoria");
        return 1;
    }
    Lancamento *Lancamento_origem= NULL;

    int caso_escolhido = 0;
    while(caso_escolhido!=6){
        menu_inicial(&caso_escolhido); // Chama o menu e recebe a opção selecionada
        casos(caso_escolhido, &v_contas, &qnt_contas, &capacidade, &qnt_lancamentos,&Lancamento_origem);
        delay(1000);
    }
    return 0;
}