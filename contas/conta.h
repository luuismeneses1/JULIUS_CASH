#ifndef CONTA_H
#define CONTA_H
#include <stdio.h>

typedef struct Conta_geral Conta_geral;

Conta_geral *contas_criar(void);


int Conta_quantidade(Conta_geral *conta_geral);

int conta_atualizar_saldo(Conta_geral *Conta_geral, char codigo[],
                          long long valor_centavos, int origem,
                          char tipo_lancamento[8]);

int conta_tem_filhos(char codigo[], const Conta_geral *conta_geral);

long long conta_ler_valor_centavos(void);

const char *conta_obter_nome(const Conta_geral *conta_origem, char codigo[]);

void conta_imprimir_dinheiro(long long valor_centavos);

void conta_imprimir_dinheiro_em(FILE *saida,long long valor_centavos);

int conta_encontrar(char codigo[], const Conta_geral *conta_geral);

const char *conta_codigo_indice(Conta_geral *conta_geral, int indice);

const char *conta_nome_indice(Conta_geral *conta_geral, int indice);

void conta_cadastrar(Conta_geral *conta_geral);

void conta_listar(Conta_geral *conta_geral);

void conta_saldo(Conta_geral *conta_geral);

void conta_geral_liberar(Conta_geral *conta_origem);

int conta_salvar_contas(const Conta_geral *conta_origem,FILE *arq);

int conta_carregar_contas(Conta_geral *conta_origem, FILE *arq);

#endif