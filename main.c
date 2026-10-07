#include <stdio.h>
#include "funcoes.c"





void casos(int opc, Conta **v_contas, int *qnt_contas, int *capacidade, int *qnt_lancamentos, int *lanc_capacidade, Lancamento **cofre_lancamentos){
switch (opc){
    case 1: Cadastrar_conta(v_contas,qnt_contas,capacidade);break;
    case 2: {
    Lancamento lancamento; /*Cria um lançamento e inicializa as partidas */
    lancamento.partidas = NULL; /*Começa vazio e vai aumentando*/
    lancamento.quantidade_partidas = 0;
     Fazer_lancamento(*v_contas, *qnt_contas, &lancamento, qnt_lancamentos, lanc_capacidade, cofre_lancamentos); /*Chama Fazer_lancamento*/
    free(lancamento.partidas);/*Libera a Memoria usada pelas partidas*/
    break;}
    case 3: Listar_contas(*v_contas,*qnt_contas);break;
    case 4: Consultar_saldo(*v_contas,*qnt_contas);break;
    case 5: Listar_lancamentos(qnt_lancamentos,cofre_lancamentos); break;
    case 6: printf("Saindo do programa...");break;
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
    printf("============================================================================================\n");
    printf("Iniciando Contabilidade Pessoal !!\n");
    printf("============================================================================================\n");

    printf("------- Escolha uma das opcoes abaixo: ---------- \n");
    printf("Opcao 1 : Cadastrar uma nova conta\n");
    printf("Opcao 2 : Fazer lancamento\n");
    printf("Opcao 3 : Listar Contas \n");
    printf("Opcao 4 : Consultar Saldo \n");
    printf("Opcao 5 :  Listar lancamento \n");
    printf("Opcao 6 : Sair do programa\n");
    printf("----------------------------------------------------------------------------------------------\n");
    scanf("%d",&caso_escolhido);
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