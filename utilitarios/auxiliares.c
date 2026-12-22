#include "auxiliares.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void auxiliares_delay(int milissegundos)
{
    if (milissegundos <= 0) return;


    clock_t inicio = clock();

    if (inicio == (clock_t)-1) return;
    
    double alvo = (double)inicio + ((double)milissegundos / 1000.0) * (double)CLOCKS_PER_SEC;
    while ((double)clock() < alvo) {
        ;
    }
}

void *auxiliares_realocar_memoria(int *capacidade, int *qnt,void *endereco_antigo, size_t tipo)
{
    void *enderecotemp;

    if (*capacidade == *qnt) {
        int nova_capacidade = (*capacidade) * 2;
        enderecotemp = realloc(endereco_antigo, (size_t)nova_capacidade * tipo);

        if (enderecotemp == NULL) {
            printf("Problemas no gerencimanento de memoria\n");
            return endereco_antigo;
        }

        *capacidade = nova_capacidade;
        return enderecotemp;
    }

    return endereco_antigo;
}

int auxiliares_eh_bissexto(int ano)
{
    if ((ano % 4 == 0 && ano % 100 != 0) || ano % 400 == 0) {
        return 1;
    }

    return 0;
}

int auxiliares_verificar_data(int dia, int mes, int ano)
{
    int dia_meses[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int limite;
    
    if (ano < 1 || ano > 9999) {
        return 0;
    }
    if (mes < 1 || mes > 12) {
        return 0;
    }

    if (dia < 1) {
        return 0;
    }

    limite = dia_meses[mes];
    if (mes == 2 && auxiliares_eh_bissexto(ano)) {
        limite = 29;
    }

    if (dia > limite) {
        return 0;
    }

    return 1;
}
void auxiliares_verificar_letra(int *valor, int resultado_scanf)
{
    int c;

    if (valor == NULL) {
        return;
    }

    while (1) {
        if (resultado_scanf == EOF) {
            exit(1);
        }

        if (resultado_scanf == 1) {
            c = getchar();
            if (c == '\n' || c == EOF) {
                return;
            }
        } else {
            c = 0;
        }

        while (c != '\n' && c != EOF) {
            c = getchar();
        }

        printf("Entrada invalida. Digite um numero:\n");
        resultado_scanf = scanf("%d", valor);
    }
}