#include "menu.h"
#include "conta.h"
#include "lancamentos.h"
#include <stdio.h>
#include <stdlib.h>





void casos(int opc, Conta **v_contas, int *qnt_contas, int *capacidade, int *qnt_lancamentos, int *lanc_capacidade, Lancamento **cofre_lancamentos){
    switch (opc){
        case 1: conta_cadastrar(v_contas,qnt_contas,capacidade);break;
        case 2: { if (*qnt_contas < 2) {
                    printf("Cadastre pelo menos duas contas primeiro.\n");
                    break;
                }
                Lancamento lancamento = {0};
                lancamentos_criar(*v_contas, *qnt_contas, &lancamento,
                                qnt_lancamentos, lanc_capacidade, cofre_lancamentos);
                break;
            }
        case 3: conta_listar(*v_contas,*qnt_contas);break;
        case 4: conta_saldo(*v_contas,*qnt_contas);break;
        case 5: lancamentos_listar(qnt_lancamentos,cofre_lancamentos); break;
        case 6: printf("Saindo do programa...\n");break;
        default : printf("Opcao invalida\n");
}}





int main(){
    int capacidade = 20;
    int qnt_contas = 0;
    int qnt_lancamentos=0;
    int lanc_capacidade=20;
    // Armazenamento:

    // cofre das contas
    Conta *v_contas = (Conta*) malloc(capacidade * sizeof(Conta));
    if(v_contas == NULL){
        printf("erro de memoria");
        return 1;
    }

    // cofre dos lancamentos
    Lancamento *cofre_lancamentos=(Lancamento*)malloc(lanc_capacidade*sizeof(Lancamento));
    if(cofre_lancamentos == NULL){
        printf("ERRO DE MEMORIA");
        return 1;
    }



    int caso_escolhido = 0;
    while(caso_escolhido!=6){
        menu_inicial(&caso_escolhido); // Chama o menu e recebe a opção selecionada
        casos(caso_escolhido, &v_contas, &qnt_contas, &capacidade, &qnt_lancamentos, &lanc_capacidade, &cofre_lancamentos);
    }
    // Cada lancamento guardado tem seu proprio array de partidas, entao libero
   // um por um antes de liberar o cofre, de dentro para fora

   for(int k = 0; k < qnt_lancamentos; k++){
    free(cofre_lancamentos[k].partidas);}

    free(v_contas);
    free(cofre_lancamentos);
    return 0;
}