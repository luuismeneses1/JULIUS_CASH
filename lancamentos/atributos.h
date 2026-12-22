#ifndef ATRIBUTOS_H
#define ATRIBUTOS_H

#include <stdint.h>

typedef enum {
    ATRIBUTO_CONCILIADO = 1u << 0,
    ATRIBUTO_ESTORNADO = 1u << 1,
    ATRIBUTO_AGENDADO = 1u << 2,
    ATRIBUTO_IMPORTADO = 1u << 3,
    ATRIBUTO_REVISAO = 1u << 4
} Atributos_Lancamento;

void atributos_marcar(uint32_t *atributos, uint32_t mascara);
void atributos_desmarcar(uint32_t *atributos, uint32_t mascara);
void atributos_alternar(uint32_t *atributos, uint32_t mascara);
int  atributos_tem_todas(uint32_t atributos, uint32_t mascara);
int  atributos_tem_alguma(uint32_t atributos, uint32_t mascara);

#endif