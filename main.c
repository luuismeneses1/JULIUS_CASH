#include <stdio.h>
#include "funcoes.c"

void casos(int opc, Conta **v_contas, int *qnt_contas,int *capacidade){
switch (opc){
    case 1: Cadastrar_conta(v_contas,qnt_contas,capacidade);break;
<<<<<<< HEAD
    case 2: 
    Lancamento lancamento; /*Cria um lançamento e inicializa as partidas */
    lancamento.partidas = NULL; /*Começa vazio e vai aumentando*/
    lancamento.quantidade_partidas = 0;
    Fazer_lancamento(v_contas, *qnt_contas, &lancamento); /*Chama Fazer_lancamento*/
    free(lancamento.partidas);/*Libera a Memoria usada pelas partidas*/
    break;
    case 3: Listar_contas(v_contas,*qnt_contas);break;
=======
    // case 2: Fazer Lancamento();break;
    case 3: Listar_contas(*v_contas,*qnt_contas);break;
>>>>>>> 48cd0555d88f187b28c56a0ef91a2ee99aaef8a9
    // case 4: Consultar_saldo();break;
    // case 5: Listar_lancamentos(); break;
    case 6: printf("Saindo do programa...");break;
    default : printf("Opcao invalida\n");
}}

int main(){
    int capacidade = 20;
    int qnt_contas = 0;
    Conta *v_contas = (Conta*) malloc(capacidade * sizeof(Conta));
    if(v_contas == NULL){
        printf("erro de memoria");
        return 1;
    }
    int caso_escolhido = 0;
    while(caso_escolhido!=6){
    printf("============================================================================================\n");
    printf("Iniciando Contabilidade Pessoal !!\n");
    printf("============================================================================================\n");

    printf("------- Escolha uma das opcoes abaixo: ---------- \n");
    printf("Opcao 1 : Cadastrar uma nova conta\n");
    printf("Opcao 2 : Fazer lancamento\n");
    printf("Opcao 3 : Listar Contas \n");
    printf("Opcao 4 : \n");
    printf("Opcao 5 : \n");
    printf("Opcao 6 : Sair do programa\n");
    printf("----------------------------------------------------------------------------------------------\n");
    scanf("%d",&caso_escolhido);
<<<<<<< HEAD
    casos(caso_escolhido, v_contas, &qnt_contas, &capacidade);
=======
    casos(caso_escolhido, &v_contas, &qnt_contas,&capacidade);
>>>>>>> 48cd0555d88f187b28c56a0ef91a2ee99aaef8a9
    }
    free(v_contas);
    return 0;
}