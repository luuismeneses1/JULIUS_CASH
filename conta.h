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

int conta_atualizar_saldo(Conta *conta, long long valor_centavos, int origem, char tipo_lancamento[8]);

int conta_tem_filhos(char codigo[], const Conta v_contas[], int qnt_contas);

long long conta_ler_valor_centavos(void);

void conta_imprimir_dinheiro(long long valor_centavos);

int conta_encontrar(char codigo[], const Conta v_contas[], int qnt_contas);

void conta_cadastrar(Conta **v_contas,int *num_de_contas,int *capacidade);

void conta_listar(Conta v_contas[],int num);

void conta_saldo(Conta* v_contas,const int num_de_contas);


#endif