#include <stdio.h>
#include "funções.c"
void casos(int opc, Conta v_contas[], int *qnt_contas){
switch (opc){
    case 1: Cadastrar_conta(v_contas,qnt_contas);break;
    // case 2: Fazer Lancamento();break;
    case 3: Listar_contas(v_contas,*qnt_contas);break;
    // case 4: Consultar_saldo();break;
    // case 5: Listar_lancamentos();break;
    case 6: printf("Saindo do programa...");break;
    default : printf("Opcao invalida\n");
}}

int main(){
    Conta v_contas [100];
    int qnt_contas = 0;
    int caso_escolhido = 0;
    while(caso_escolhido!=6){
    printf("============================================================================================\n");
    printf("Iniciando Contabilidade Pessoal !!\n");
    printf("============================================================================================\n");

    printf("------- Escolha uma das opcoes abaixo: ---------- \n");
    printf("Opcao 1 : Cadastrar uma nova conta\n");
    printf("Opcao 2 : \n");
    printf("Opcao 3 : Listar Contas \n");
    printf("Opcao 4 : \n");
    printf("Opcao 5 : \n");
    printf("Opcao 6 : Sair do programa\n");
    printf("----------------------------------------------------------------------------------------------\n");
    scanf("%d",&caso_escolhido);
    casos(caso_escolhido, v_contas, &qnt_contas);
    }
    return 0;
}