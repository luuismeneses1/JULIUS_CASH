#include"atributos.h"
#include <stddef.h>

void flags_marcar(uint32_t *atributos, uint32_t mascara){
    if(atributos == NULL) return;

    *atributos |= mascara;
}

void flags_desmarcar(uint32_t *atributos, uint32_t mascara){
    if (atributos == NULL) return;

    *atributos &= ~mascara;
}

void flags_alternar(uint32_t *atributos, uint32_t mascara){
    if (atributos == NULL) return;

    *atributos ^= mascara;
}

int flags_tem_todas(uint32_t atributos, uint32_t mascara) {
    return (atributos & mascara) == mascara;
}

int flags_tem_alguma(uint32_t atributos, uint32_t mascara) {
    return (atributos & mascara) != 0u;
}