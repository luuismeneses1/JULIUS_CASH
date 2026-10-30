#ifndef AUXILIARES_H
#define AUXILIARES_H
#include <stddef.h>

void *auxiliares_realocar_memoria(int *capacidade, int*qnt,void * endereco_antigo,size_t tipo);
void delay(int segundos);

#endif