#ifndef AUXILIARES_H
#define AUXILIARES_H
#include <stddef.h>

void *auxiliares_realocar_memoria(int *capacidade, int *qnt,
                                  void *endereco_antigo, size_t tipo);
void auxiliares_delay(int milissegundos);
int auxiliares_eh_bissexto(int ano);
int auxiliares_verificar_data(int dia, int mes, int ano);
void auxiliares_verificar_letra(int *valor, int resultado_scanf);
#endif