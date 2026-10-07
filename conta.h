#ifndef CONTA_H
#define CONTA_H

typedef struct {
    int saldo_inteiro;
    long long saldo_centavos;
    char nome[50];
    char codigo[20];
    char tipo[20];
} Conta;

int conta_igual(char codigo[],const Conta v[],int n);

void conta_atualizar_saldo(Conta *conta, double valor);

int conta_encontrar(char codigo[], const Conta v_contas[], int qnt_contas);

void conta_cadastrar(Conta **v_contas,int *num_de_contas,int *capacidade);

void conta_listar(Conta v_contas[],int num);

void conta_saldo(Conta* v_contas,const int num_de_contas);


#endif