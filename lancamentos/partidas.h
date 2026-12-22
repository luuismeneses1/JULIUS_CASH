#ifndef PARTIDAS_H
#define PARTIDAS_H

typedef struct {
    long long valor_centavos;
    char codigo_conta[20];
    char tipo[8];
} Partida;

#endif