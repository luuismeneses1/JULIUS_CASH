#include "historico.h"
#include <stdio.h>
#include <stdlib.h>
#include "lancamentos.h"

typedef struct no {
    Lancamento *lancamento;
    struct no *prox;
} No;

struct Historico {
    No *topo_desfazer;
    No *topo_refazer;
};

static void historico_limpar_refazer(Historico *historico)
{
    while (historico->topo_refazer != NULL) {
        No *prox_temp = historico->topo_refazer->prox;
        free(historico->topo_refazer->lancamento->partidas);
        free(historico->topo_refazer->lancamento);
        free(historico->topo_refazer);
        historico->topo_refazer = prox_temp;
    }
}

static void historico_limpar_desfazer(Historico *historico)
{
    while (historico->topo_desfazer != NULL) {
        No *prox_temp = historico->topo_desfazer->prox;
        free(historico->topo_desfazer);
        historico->topo_desfazer = prox_temp;
    }
}

Historico *historico_criar(void)
{
    Historico *historico = malloc(sizeof *historico);
    if (historico == NULL) {
        printf("\n Erro de memoria\n");
        return NULL;
    }
    historico->topo_desfazer = NULL;
    historico->topo_refazer = NULL;

    return historico;
}

int historico_registrar_inclusao(Historico *historico, Lancamento *lancamento)
{
    No *novo = malloc(sizeof *novo);
    if (novo == NULL) {
        printf("\n Erro de memoria\n");
        return 0;
    }

    historico_limpar_refazer(historico);

    novo->lancamento = lancamento;
    novo->prox = historico->topo_desfazer;
    historico->topo_desfazer = novo;

    return 1;
}

int historico_desfazer(Historico *historico, Conta_geral *conta_geral,
                       Lancamento *sentinela)
{
    (void)sentinela;

    if (historico->topo_desfazer == NULL) {
        return 0;
    }

    if (lancamento_aplicar_saldos(conta_geral,
                                  historico->topo_desfazer->lancamento, 1)) {
        lancamentos_desligar(historico->topo_desfazer->lancamento);
    } else
        return 0;

    No *no_temp = historico->topo_desfazer;
    historico->topo_desfazer = historico->topo_desfazer->prox;
    no_temp->prox = historico->topo_refazer;
    historico->topo_refazer = no_temp;

    return 1;
}

int historico_refazer(Historico *historico, Conta_geral *conta_geral,
                      Lancamento *sentinela)
{
    if (historico->topo_refazer == NULL) {
        return 0;
    }

    if (lancamento_aplicar_saldos(conta_geral,
                                  historico->topo_refazer->lancamento, 0)) {
        lancamento_inserir_ordenado(sentinela,
                                    historico->topo_refazer->lancamento);
    } else
        return 0;

    No *no_temp = historico->topo_refazer;
    historico->topo_refazer = historico->topo_refazer->prox;
    no_temp->prox = historico->topo_desfazer;
    historico->topo_desfazer = no_temp;

    return 1;
}

void historico_liberar(Historico *historico)
{
    if (historico == NULL)
        return;
    historico_limpar_refazer(historico);
    historico_limpar_desfazer(historico);
    free(historico);
}