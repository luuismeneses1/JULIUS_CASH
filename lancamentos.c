#include "lancamentos.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "auxiliares.h"
#include "conta.h"
#include "partidas.h"
#include "atributos.h"

static void lancamentos_imprimir_atributos(uint32_t atributos)
{
    int algum = 0;
    printf("Atributos: ");

    if (atributos & ATRIBUTO_CONCILIADO) {
        printf("%sConciliado", algum ? ", " : "");
        algum = 1;
    }
    if (atributos & ATRIBUTO_ESTORNADO) {
        printf("%sEstornado", algum ? ", " : "");
        algum = 1;
    }
    if (atributos & ATRIBUTO_AGENDADO) {
        printf("%sAgendado", algum ? ", " : "");
        algum = 1;
    }
    if (atributos & ATRIBUTO_IMPORTADO) {
        printf("%sImportado", algum ? ", " : "");
        algum = 1;
    }
    if (atributos & ATRIBUTO_REVISAO) {
        printf("%sRevisao", algum ? ", " : "");
        algum = 1;
    }

    if (!algum) {
        printf("Nenhum");
    }
    printf("\n");
}

static Lancamento *lancamentos_proximo_valido(Lancamento *atual, Lancamento *sentinela,
                                  uint32_t obrigatorias, uint32_t proibidas)
{
    Lancamento *c = atual->prox;
    while (c != sentinela) {
        if (lancamentos_atende_filtro(c->atributos, obrigatorias, proibidas)) {
            return c;
        }
        c = c->prox;
    }
    return NULL;
}

static Lancamento *lancamentos_anterior_valido(Lancamento *atual, Lancamento *sentinela,
                                   uint32_t obrigatorias, uint32_t proibidas)
{
    Lancamento *c = atual->ant;
    while (c != sentinela) {
        if (lancamentos_atende_filtro(c->atributos, obrigatorias, proibidas)) {
            return c;
        }
        c = c->ant;
    }
    return NULL;
}

int lancamento_aplicar_saldos(Conta_geral *conta_geral,
                              const Lancamento *lancamento, int reverter)
{
    for (int i = 0; i < lancamento->quantidade_partidas; i++) {
        char tipo_temp[8];
        int eh_debito = (strcmp(lancamento->partidas[i].tipo, "Debito") == 0);
        int origem = reverter ? !eh_debito : eh_debito;

        if (!conta_atualizar_saldo(
                conta_geral, lancamento->partidas[i].codigo_conta,
                lancamento->partidas[i].valor_centavos, origem, tipo_temp)) {
            return 0;
        }
    }
    return 1;
}

Lancamento *lancamentos_criar_sentinela(void)
{
    Lancamento *sentinela = calloc(1, sizeof(Lancamento));
    if (sentinela == NULL)
        return NULL;
    sentinela->prox = sentinela;
    sentinela->ant = sentinela;
    return sentinela;
}

void lancamento_inserir_ordenado(Lancamento *sentinela, Lancamento *novo)
{
    Lancamento *p = sentinela->prox;
    while (p != sentinela && p->data_total <= novo->data_total) {
        p = p->prox;
    }

    novo->prox = p;
    novo->ant = p->ant;
    p->ant->prox = novo;
    p->ant = novo;
}

void lancamentos_desligar(Lancamento *lancamento)
{
    lancamento->ant->prox = lancamento->prox;
    lancamento->prox->ant = lancamento->ant;
    lancamento->ant = NULL;
    lancamento->prox = NULL;
}

Lancamento *lancamentos_criar(Conta_geral *conta_mae, Lancamento *sentinela)
{
    char conta_origem[20];
    char conta_destino[20];
    int pos_origem;
    int pos_destino;
    long long valor_centavos;
    long long total_debito = 0;
    long long total_credito = 0;
    int continuar = 1;
    int data_valida = 0;

    printf("----------- Novo Lancamento -----------\n");

    Lancamento *lancamento = calloc(1, sizeof(Lancamento));
    if (lancamento == NULL) {
        printf("Erro de memoria");
        return NULL;
    }
    while (!data_valida) {
        printf("Digite a Data (DD/MM/AAAA): ");
        int lidos = scanf("%d/%d/%d", &lancamento->data_dia,
                            &lancamento->data_mes, &lancamento->data_ano);

        if (lidos != 3) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {
                ;
            }
            printf("Formato invalido! Use DD/MM/AAAA.\n");
            continue;
        }
        
        int c; // Limpa qualquer lixo digitado apos o ano (ex: 10/10/2026abc),  o abc seria o lixo galera que fica no buffer 
        while ((c = getchar()) != '\n' && c != EOF) {
            ;
        }
        if (!auxiliares_verificar_data(lancamento->data_dia, lancamento->data_mes, lancamento->data_ano)) {
            printf("Data inexistente (%02d/%02d/%04d). Tente novamente.\n", 
                lancamento->data_dia, 
                lancamento->data_mes, 
                lancamento->data_ano);
            } else {
                data_valida = 1;
            }
        }
    lancamento->data_total =
        (lancamento->data_dia) + (lancamento->data_mes * 100) +
        (lancamento->data_ano *
         10000); /*trasformando as datas em uma so pra usar pra ordenar*/
    lancamento->prox = NULL;
    printf("Digite a Descricao: "); // Pegando a Descrição
    scanf(" %99[^\n]", lancamento->descricao);

    while (continuar) {

        printf("\n----------- NOVA PARTIDA -----------\n");

        printf("Digite o codigo da conta de origem ou 0 para cancelar:");
        scanf("%19s", conta_origem);
        if (strcmp(conta_origem, "0") == 0) {
            goto cancelar;
        }

        pos_origem = conta_encontrar(conta_origem, conta_mae);

        while (pos_origem == -1 || conta_tem_filhos(conta_origem, conta_mae)) {

            if (pos_origem == -1) {
                printf("Conta de origem inexistente.\n");
            } else {
                printf("A conta de origem possui contas filhas.\n");
            }

            printf("Digite outro codigo de origem ou 0 para cancelar: ");
            scanf("%19s", conta_origem);

            if (strcmp(conta_origem, "0") == 0) {
                goto cancelar;
            }

            pos_origem = conta_encontrar(conta_origem, conta_mae);
        }
        printf("Digite o codigo da conta de destino: ");
        scanf("%19s", conta_destino);

        pos_destino = conta_encontrar(conta_destino, conta_mae);

        while (pos_destino == -1 ||
               conta_tem_filhos(conta_destino, conta_mae) ||
               pos_destino == pos_origem) {

            if (pos_destino == -1) {
                printf("Conta de destino inexistente.\n");
            } else if (pos_destino == pos_origem) {
                printf("Origem e destino devem ser contas diferentes.\n");
            } else {
                printf("A conta de destino possui contas filhas.\n");
            }

            printf("Digite outro codigo de destino ou 0 para cancelar: ");
            scanf("%19s", conta_destino);

            if (strcmp(conta_destino, "0") == 0) {
                goto cancelar;
            }

            pos_destino = conta_encontrar(conta_destino, conta_mae);
        }

        printf("\n");
        valor_centavos = conta_ler_valor_centavos();

        while (valor_centavos <= 0) { /*Verifica o Valor */
            printf("Valor invalido, o valor deve ser maior que zero\n");
            printf("Digite Novamente:");
            valor_centavos = conta_ler_valor_centavos();
        }
        int indice = lancamento->quantidade_partidas;
        Partida *novo =
            realloc(lancamento->partidas, (indice + 2) * sizeof(Partida));

        if (novo == NULL) {
            printf("Erro ao reservar memoria para as partidas.\n");
            goto cancelar;
        }

        lancamento->partidas = novo;

        /* Partida da origem: DEBITO = perde (de onde o valor sai) */
        strcpy(lancamento->partidas[indice].codigo_conta, conta_origem);
        lancamento->partidas[indice].valor_centavos = valor_centavos;
        strcpy(lancamento->partidas[indice].tipo, "Debito");

        /* Partida do destino: CREDITO = ganha (para onde o valor vai) */
        strcpy(lancamento->partidas[indice + 1].codigo_conta, conta_destino);
        lancamento->partidas[indice + 1].valor_centavos = valor_centavos;
        strcpy(lancamento->partidas[indice + 1].tipo, "Credito");

        lancamento->quantidade_partidas += 2;

        printf("\nDeseja adicionar outra partida?\n"); // Pergunta se quer outro
                                                       // lançamento(Precisa de
                                                       // 2 no minimo)
        printf("1 - Sim\n");
        printf("0 - Nao\n");
        scanf("%d", &continuar);
    }
    for (int i = 0; i < lancamento->quantidade_partidas; i++) {
        if (strcmp(lancamento->partidas[i].tipo, "Debito") == 0)
            total_debito += lancamento->partidas[i].valor_centavos;
        else if (strcmp(lancamento->partidas[i].tipo, "Credito") == 0)
            total_credito += lancamento->partidas[i].valor_centavos;
    }
    if (total_debito != total_credito) {
        printf("\nTotal de debitos (R$");
        printf("%lld,%02lld", total_debito / 100, total_debito % 100);
        printf(") diferente do total de creditos (R$");
        printf("%lld,%02lld", total_credito / 100, total_credito % 100);
        printf(").\n");
        goto cancelar;
    }

    if (!lancamento_aplicar_saldos(conta_mae, lancamento, 0)) {
        printf("Erro ao atualizar os saldos das contas.\n");
        goto cancelar;
    }

    printf("\n========== RESUMO DO LANCAMENTO ==========\n");

    printf("Data: %d/%d/%d\n", lancamento->data_dia, lancamento->data_mes,
           lancamento->data_ano);
    printf("Descricao: %s\n", lancamento->descricao);

    for (int i = 0; i < lancamento->quantidade_partidas; i++) {
        printf(
            "\nConta: %s - %s\n", lancamento->partidas[i].codigo_conta,
            conta_obter_nome(conta_mae, lancamento->partidas[i].codigo_conta));

        int recebendo = (strcmp(lancamento->partidas[i].tipo, "Credito") == 0);

        printf("Tipo: %s (%s)\n", lancamento->partidas[i].tipo,
               recebendo ? "RECEBENDO - saldo aumenta"
                         : "SAINDO - saldo diminui");

        printf("Valor: ");
        conta_imprimir_dinheiro(lancamento->partidas[i].valor_centavos);
        printf("\n");
    }

    printf("\n");
    printf("\nLancamento realizado com sucesso!\n");

    lancamento_inserir_ordenado(sentinela, lancamento);

    return lancamento;

cancelar:
    printf("\nLancamento cancelado.\n");

    free(lancamento->partidas);
    lancamento->partidas = NULL;
    lancamento->quantidade_partidas = 0;
    free(lancamento);
    return NULL;
}

// void lancamentos_criar_agendado(Conta_geral *conta_mae, Lancamento
// *sentinela){

// }

void lancamentos_listar(Lancamento *sentinela,
                        uint32_t obrigatorias,
                        uint32_t proibidas)
{
    if (sentinela == NULL || sentinela->prox == sentinela) {
        printf("Nenhum lancamento registrado.\n");
        return;
    }

    Lancamento *p = sentinela->prox;
    while (p != sentinela &&
           !lancamentos_atende_filtro(p->atributos, obrigatorias, proibidas)) {
        p = p->prox;
    }

    if (p == sentinela) {
        printf("Nenhum lancamento corresponde ao filtro selecionado.\n");
        auxiliares_delay(1000);
        return;
    }

    printf("-------------- LISTANDO LANCAMENTOS -----------\n");
    int num_lanc = 1;
    int escolha = 0;

    while (escolha != 3) {
        printf("------ Lancamento %d ------\n", num_lanc);
        printf("Data: %02d/%02d/%04d\n", p->data_dia, p->data_mes, p->data_ano);
        printf("Descricao: %s\n", p->descricao);
        lancamentos_imprimir_atributos(p->atributos);

        for (int j = 0; j < p->quantidade_partidas; j++) {
            printf("  %s | %s | Valor: R$", p->partidas[j].codigo_conta,
                   p->partidas[j].tipo);
            conta_imprimir_dinheiro(p->partidas[j].valor_centavos);
            printf("\n");
        }

        printf("\n1 - Proxima pagina\n");
        printf("2 - Pagina anterior\n");
        printf("3 - Voltar ao menu\n");
        printf("Escolha: ");

        int r = scanf("%d", &escolha);
        auxiliares_verificar_letra(&escolha, r);

        switch (escolha) {
        case 1: {
            Lancamento *prox = lancamentos_proximo_valido(p, sentinela, obrigatorias, proibidas);
            if (prox != NULL) {
                p = prox;
                num_lanc++;
                printf("passando...\n");
                auxiliares_delay(1000);
            } else {
                printf("Voce ja esta na ultima pagina.\n");
                auxiliares_delay(1000);
            }
            break;
        }
        case 2: {
            Lancamento *ant = lancamentos_anterior_valido(p, sentinela, obrigatorias, proibidas);
            if (ant != NULL) {
                p = ant;
                num_lanc--;
                printf("voltando...\n");
                auxiliares_delay(1000);
            } else {
                printf("Voce ja esta na primeira pagina.\n");
                auxiliares_delay(1000);
            }
            break;
        }
        case 3:
            printf("Voltando ao menu...\n");
            auxiliares_delay(1000);
            break;
        default:
            printf("Opcao invalida.\n");
        }
    }
}

void lancamentos_liberar(Lancamento *sentinela)
{
    if (sentinela == NULL)
        return;
    Lancamento *p = sentinela->prox;
    while (p != sentinela) {
        Lancamento *temp = p->prox;
        free(p->partidas);
        free(p);
        p = temp;
    }
    free(sentinela);
}

int lancamento_salvar(Lancamento *sentinela,FILE *arq){
    int qnt_lanc = 0;
    Lancamento *p = sentinela->prox;
    while(p != sentinela)
    {
        qnt_lanc++;
        p = p->prox;
    }
    if (fwrite(&qnt_lanc,sizeof(int),1,arq) != 1){
        return 0;
    }
    p = sentinela->prox;

    while(p != sentinela){

        if (fwrite(&p->quantidade_partidas,sizeof(int),1,arq) != (size_t)1){
        return 0;
        }
        if(fwrite(&p->data_dia,sizeof(int),1,arq) != (size_t)1){
        return 0;
        }
        if(fwrite(&p->data_mes,sizeof(int),1,arq) != (size_t)1){
        return 0;
        }
        if(fwrite(&p->data_ano,sizeof(int),1,arq) != (size_t)1){
        return 0;
        }
        if(fwrite(p->partidas,sizeof(Partida),p->quantidade_partidas,arq) != (size_t)p->quantidade_partidas){
        return 0;
        }
        if(fwrite(p->descricao,sizeof(char)*100,1,arq) != (size_t)1){
        return 0;
        }
        if(fwrite(&p->atributos,sizeof(uint32_t), 1, arq) != (size_t)1){
        return 0;
        }
        p = p->prox;
    }

    return 1;
}

static int lancamento_buffer_tem_zero(const char *buf, size_t tam)
{
    for (size_t i = 0; i < tam; i++) {
        if (buf[i] == '\0') {
            return 1;
        }
    }
    return 0;
}

int lancamento_carregar(Lancamento *sentinela, FILE *arq)
{
    int qnt_lanc = 0;

    if (sentinela == NULL || arq == NULL) {
        return 0;
    }

    if (fread(&qnt_lanc, sizeof(int), 1, arq) != 1) {
        printf("Erro: arquivo truncado ao ler quantidade de lancamentos.\n");
        return 0;
    }

    if (qnt_lanc < 0 || qnt_lanc > 100000) {
        printf("Erro: arquivo corrompido (quantidade de lancamentos invalida: %d).\n",
               qnt_lanc);
        return 0;
    }

    Lancamento *temp_sentinela = lancamentos_criar_sentinela();
    if (temp_sentinela == NULL) {
        printf("Erro de memoria ao carregar lancamentos.\n");
        return 0;
    }

    for (int i = 0; i < qnt_lanc; i++) {
        Lancamento *no = calloc(1, sizeof(Lancamento));
        if (no == NULL) {
            printf("Erro de memoria no lancamento %d.\n", i + 1);
            lancamentos_liberar(temp_sentinela);
            return 0;
        }

        if (fread(&no->quantidade_partidas, sizeof(int), 1, arq) != 1 ||
            fread(&no->data_dia, sizeof(int), 1, arq) != 1 ||
            fread(&no->data_mes, sizeof(int), 1, arq) != 1 ||
            fread(&no->data_ano, sizeof(int), 1, arq) != 1) {
            printf("Erro: arquivo truncado nos dados iniciais do lancamento %d.\n", i + 1);
            free(no);
            lancamentos_liberar(temp_sentinela);
            return 0;
        }

        if (no->quantidade_partidas < 0 || no->quantidade_partidas > 10000) {
            printf("Erro: lancamento %d corrompido (quantidade de partidas invalida: %d).\n",
                   i + 1, no->quantidade_partidas);
            free(no);
            lancamentos_liberar(temp_sentinela);
            return 0;
        }

        if (!auxiliares_verificar_data(no->data_dia, no->data_mes, no->data_ano)) {
            printf("Erro: lancamento %d corrompido (data invalida %02d/%02d/%04d).\n",
                   i + 1, no->data_dia, no->data_mes, no->data_ano);
            free(no);
            lancamentos_liberar(temp_sentinela);
            return 0;
        }

        if (no->quantidade_partidas > 0) {
            no->partidas = calloc((size_t)no->quantidade_partidas, sizeof(Partida));
            if (no->partidas == NULL) {
                printf("Erro de memoria nas partidas do lancamento %d.\n", i + 1);
                free(no);
                lancamentos_liberar(temp_sentinela);
                return 0;
            }

            size_t lidas = fread(no->partidas, sizeof(Partida),
                                 (size_t)no->quantidade_partidas, arq);
            if (lidas != (size_t)no->quantidade_partidas) {
                printf("Erro: arquivo truncado nas partidas do lancamento %d.\n", i + 1);
                free(no->partidas);
                free(no);
                lancamentos_liberar(temp_sentinela);
                return 0;
            }
        }

        if (fread(no->descricao, sizeof(char), 100, arq) != 100) {
            printf("Erro: arquivo truncado na descricao do lancamento %d.\n", i + 1);
            free(no->partidas);
            free(no);
            lancamentos_liberar(temp_sentinela);
            return 0;
        }

        if (!lancamento_buffer_tem_zero(no->descricao, sizeof(no->descricao))) {
            printf("Erro: lancamento %d corrompido (descricao sem '\\0').\n", i + 1);
            free(no->partidas);
            free(no);
            lancamentos_liberar(temp_sentinela);
            return 0;
        }

        if (fread(&no->atributos, sizeof(uint32_t), 1, arq) != 1) {
            printf("Erro: arquivo truncado nos atributos do lancamento %d.\n", i + 1);
            free(no->partidas);
            free(no);
            lancamentos_liberar(temp_sentinela);
            return 0;
        }

        uint32_t mascara_validas = ATRIBUTO_CONCILIADO | ATRIBUTO_ESTORNADO |
                                  ATRIBUTO_AGENDADO   | ATRIBUTO_IMPORTADO | ATRIBUTO_REVISAO;
        if ((no->atributos & ~mascara_validas) != 0u) {
            printf("Erro: lancamento %d corrompido (atributos invalidos: %u).\n",
                   i + 1, no->atributos);
            free(no->partidas);
            free(no);
            lancamentos_liberar(temp_sentinela);
            return 0;
        }

        no->data_total = no->data_dia + (no->data_mes * 100) + (no->data_ano * 10000);
        lancamento_inserir_ordenado(temp_sentinela, no);
    }

  
    Lancamento *atual = sentinela->prox;
    while (atual != sentinela) {
        Lancamento *prox = atual->prox;
        free(atual->partidas);
        free(atual);
        atual = prox;
    }
    sentinela->prox = sentinela;
    sentinela->ant = sentinela;


    Lancamento *p = temp_sentinela->prox;
    while (p != temp_sentinela) {
        Lancamento *prox = p->prox;
        lancamentos_desligar(p);
        lancamento_inserir_ordenado(sentinela, p);
        p = prox;
    }

    free(temp_sentinela);
    return 1;
}

int lancamentos_atende_filtro(uint32_t atributos, uint32_t obrigatorias, uint32_t proibidas)
{
    int tem_obrigatorias = atributos_tem_todas(atributos, obrigatorias);
    int tem_proibida    = atributos_tem_alguma(atributos, proibidas);
    return tem_obrigatorias && !tem_proibida;
}

