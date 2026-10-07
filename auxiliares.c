#include "auxiliares.h"
#include <stdio.h>
#include <stdlib.h>

void *auxiliares_realocar_memoria(int *capacidade, int*qnt,void * endereco_antigo,size_t tipo) {
    void *enderecotemp;


    if(*capacidade == *qnt){
        //dobrar a capacidade
        *capacidade*=2;
        enderecotemp=realloc(endereco_antigo,*capacidade*tipo);

        if(enderecotemp==NULL){
        printf("Problemas no gerencimanento de memoria");
        return endereco_antigo;
        }
        return enderecotemp;

    }

    return endereco_antigo;
}