#include"atributos.h"
#include <stddef.h>

void atributos_marcar(uint32_t *atributos, uint32_t mascara){
    if(atributos == NULL) return;

    *atributos |= mascara;
}

void atributos_desmarcar(uint32_t *atributos, uint32_t mascara){
    if (atributos == NULL) return;

    *atributos &= ~mascara;
}

void atributos_alternar(uint32_t *atributos, uint32_t mascara){
    if (atributos == NULL) return;

    *atributos ^= mascara;
}

int atributos_tem_todas(uint32_t atributos, uint32_t mascara) {
    return (atributos & mascara) == mascara;
}

int atributos_tem_alguma(uint32_t atributos, uint32_t mascara) {
    return (atributos & mascara) != 0u;
}