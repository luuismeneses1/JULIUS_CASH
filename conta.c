#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "conta.h"
#include "auxiliares.h"

typedef struct {
    long long saldo_inteiro;
    long long saldo_centavos;
    char nome[50];
    char codigo[20];
    char tipo[20];
} Conta;

typedef struct Conta_geral {
    Conta *v_contas;
    int num_de_contas;
    int capacidade;
} Conta_geral;

Conta_geral *contas_criar(void)
{
    Conta_geral *conta_origem = malloc(sizeof(Conta_geral));
    if (conta_origem == NULL)
        return NULL;

    conta_origem->capacidade = 20;
    conta_origem->num_de_contas = 0;
    conta_origem->v_contas = malloc(conta_origem->capacidade * sizeof(Conta));
    if (conta_origem->v_contas == NULL) {
        free(conta_origem);
        printf("\nErro de memoria\n");
        return NULL;
    }
    return conta_origem;
}

int Conta_quantidade(Conta_geral *conta_origem)
{
    return conta_origem->num_de_contas;
}


static int conta_igual(char codigo[], const Conta v[], int n)
{
    for (int i = 0; i < n; i++) {
        if (strcmp(codigo, v[i].codigo) == 0)
            return 1;
    }
    return 0;
}

int conta_tem_filhos(char codigo[], const Conta_geral *conta_origem)
{
    int tamanho = strlen(codigo);
    for (int i = 0; i < conta_origem->num_de_contas; i++) {
        if (strlen(conta_origem->v_contas[i].codigo) > (size_t)tamanho &&
            strncmp(codigo, conta_origem->v_contas[i].codigo, tamanho) == 0 &&
            conta_origem->v_contas[i].codigo[tamanho] == '.') {
            return 1;
        }
    }
    return 0;
}

const char *conta_obter_nome(const Conta_geral *conta_origem, char codigo[])
{
    int pos = conta_encontrar(codigo, conta_origem);
    if (pos == -1)
        return NULL;
    return conta_origem->v_contas[pos].nome;
}

static int conta_converter_valor_centavos(const char *texto,
                                          long long *resultado)
{
    long long reais = 0;
    int centavos = 0;
    int casas = 0;
    int arredondar = 0;
    int digitos = 0;
    int i = 0;

    if (texto == NULL || resultado == NULL) {
        return 0;
    }

    while (texto[i] == ' ') {
        i++;
    }

    while (texto[i] >= '0' && texto[i] <= '9') {
        reais = reais * 10 + (texto[i] - '0');
        digitos++;
        i++;
    }

    if (texto[i] == '.' || texto[i] == ',') {
        i++;

        while (texto[i] >= '0' && texto[i] <= '9') {
            if (casas == 0) {
                centavos = (texto[i] - '0') * 10;
            } else if (casas == 1) {
                centavos += texto[i] - '0';
            } else if (casas == 2) {
                arredondar = texto[i] - '0';
            }

            casas++;
            digitos++;
            i++;
        }
    }

    if (digitos == 0 || texto[i] != '\0') {
        return 0;
    }

    *resultado = reais * 100 + centavos;

    if (arredondar >= 5) {
        (*resultado)++;
    }

    return 1;
}

long long conta_ler_valor_centavos(void)
{
    char texto[100];
    long long centavos;

    while (1) {
        printf("Digite o valor (use ponto nos centavos): ");

        if (scanf("%99s", texto) != 1)
            return 0;

        if (conta_converter_valor_centavos(texto, &centavos) && centavos > 0) {
            return centavos;
        }

        printf("Valor invalido. Digite um valor positivo.\n");
    }
}

int conta_atualizar_saldo(Conta_geral *conta_origem, char codigo[],
                          long long valor_centavos, int origem,
                          char tipo_lancamento[8])
{
    int pos = conta_encontrar(codigo, conta_origem);
    if (pos == -1 || tipo_lancamento == NULL || valor_centavos <= 0) {
        return 0;
    }
    Conta *conta = &conta_origem->v_contas[pos];

    if (conta == NULL || tipo_lancamento == NULL || valor_centavos <= 0) {
        return 0;
    }

    long long total =
        (long long)conta->saldo_inteiro * 100 + conta->saldo_centavos;

    if (origem == 1) {
        total -= valor_centavos;
        strcpy(tipo_lancamento, "Debito");
    } else {
        total += valor_centavos;
        strcpy(tipo_lancamento, "Credito");
    }

    conta->saldo_inteiro = (total / 100);
    conta->saldo_centavos = total % 100;

    return 1;
}


void conta_imprimir_dinheiro_em(FILE *saida,long long valor_centavos)
{
    int csv=(saida!=stdout);

    if(csv){
         if (valor_centavos < 0) {
        fprintf(saida,"-");
        valor_centavos = -valor_centavos;
    }
    // lembrar que eeu tirei o n/
    fprintf(saida,"%lld,%02lld", valor_centavos / 100, valor_centavos % 100);}

   else{ 
    if (valor_centavos < 0) {
        printf("-");
        valor_centavos = -valor_centavos;
    }
    printf("%lld,%02lld\n", valor_centavos / 100, valor_centavos % 100);}
}

void conta_imprimir_dinheiro(long long valor_centavos)
{
    conta_imprimir_dinheiro_em(stdout, valor_centavos);
}



int conta_encontrar(char codigo[], const Conta_geral *conta_origem)
{
    for (int i = 0; i < conta_origem->num_de_contas; i++) {
        if (strcmp(codigo, conta_origem->v_contas[i].codigo) == 0) {
            return i;
        }
    }
    return -1;
}

static int conta_pai(char codigo[], const Conta v_conta[], int n)
{
    char copia_cod[20];
    strcpy(copia_cod, codigo);

    char *ultimo_ponto = strrchr(copia_cod, '.');
    if (ultimo_ponto == NULL) {
        return 0;
    }

    *ultimo_ponto = '\0';
    if (conta_igual(copia_cod, v_conta, n) == 1) {
        return 0;
    }
    return 1;
}

static int conta_verificar_tipo(char *tipo)
{
    char *v[5] = {"Ativo", "Passivo", "Receita", "Despesa",
                  "Patrimonio liquido"};
    for (int i = 0; i < 5; i++) {
        if (strcmp(tipo, v[i]) == 0) {
            return 0;
        }
    }
    return 1;
}


static int conta_verificar_codigo(const char *codigo){
    if (codigo == NULL || codigo[0] == '\0') {
        return 1;
    }

    if (codigo[0] == '.' || codigo[strlen(codigo) - 1] == '.') {
        return 1;
    }

    for (int i = 0; codigo[i] != '\0'; i++) {
        char c = codigo[i];
        int eh_digito = (c >= '0' && c <= '9');
        int eh_ponto = (c == '.');

        if (!eh_digito && !eh_ponto) {
            return 1;
        }

        if (eh_ponto && codigo[i + 1] == '.') {
            return 1;
        }
    }

    return 0;
}

const char *conta_codigo_indice(Conta_geral *conta_geral, int indice){
    if(indice < 0 || indice >= Conta_quantidade(conta_geral)){
        return NULL;
    }
    return conta_geral->v_contas[indice].codigo;
}

const char *conta_nome_indice(Conta_geral *conta_geral, int indice){
    if(indice < 0 || indice >= Conta_quantidade(conta_geral)){
        return NULL;
    }
    return conta_geral->v_contas[indice].nome;
}

static int conta_ordenar(const void *a, const void *b)
{
    const Conta *contaA = a;
    const Conta *contaB = b;

    return strcmp(contaA->codigo, contaB->codigo);
}


void conta_geral_liberar(Conta_geral *conta_origem)
{
    if (conta_origem == NULL)
        return;
    free(conta_origem->v_contas);
    free(conta_origem);
}

void conta_cadastrar(Conta_geral *conta_origem)
{
    char codigo[20];
    char nome[50];
    char tipo[20];
    char texto_saldo[100];
    long long saldo_total = 0LL;
    conta_origem->v_contas = auxiliares_realocar_memoria(
        &conta_origem->capacidade, &conta_origem->num_de_contas,
        conta_origem->v_contas, sizeof(Conta));
    int n = conta_origem->num_de_contas;
    Conta *v_contas = conta_origem->v_contas;

    printf("----------- Cadastrando nova conta -----------\n");
    printf("Digite o codigo da conta\n");
    printf("Ex: '1.1.1'\n");
    scanf("%19s", codigo);
    int erro_igual = conta_igual(codigo, v_contas, n);
    int erro_pai = conta_pai(codigo, v_contas, n);
    int erro_letra = conta_verificar_codigo(codigo);
    while (erro_igual != 0 || erro_pai != 0 || erro_letra != 0) {
        if (erro_letra == 1) {
            printf("Esse codigo e invalido siga o exemplo acima\n");
        } else if (erro_igual == 1) {
            printf("Esse codigo ja foi cadastrado,tente outro:\n");
        } else if (erro_pai == 1) {
            printf("O codigo pai nao existe tente outro codigo: \n");
        }
        scanf("%19s", codigo);
        erro_igual = conta_igual(codigo, v_contas, n);
        erro_pai = conta_pai(codigo, v_contas, n);
        erro_letra = conta_verificar_codigo(codigo);
    }
    printf("Digite o nome da conta\n");
    printf("Ex: 'Nubank'\n");
    scanf(" %49[^\n]", nome);
    printf("Digite o tipo da conta\n");
    printf("Opcoes disponiveis: Ativo | Passivo | Receita | Despesa | "
           "Patrimonio liquido \n");
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ; /*Limpa buffer porque o fgets tava dando invalido logo de primeira*/
    fgets(tipo, 20, stdin);
    tipo[strcspn(tipo, "\n")] = '\0';
    int erro_tipo = conta_verificar_tipo(tipo);
    while (erro_tipo != 0) {
        printf("Tipo Invalido tente novamente com uma das opcoes acima:\n");
        fgets(tipo, 20, stdin);
        tipo[strcspn(tipo, "\n")] = '\0';
        erro_tipo = conta_verificar_tipo(tipo);
    }

    printf("Informe o saldo inicial da conta (use ponto nos centavos, ex: "
           "100.50):");
    while (1) {
        int negativo = 0;
        const char *p;

        if (scanf("%99s", texto_saldo) != 1) { /* fim da entrada */
            return;
        }
        p = texto_saldo;
        if (p[0] == '-') {
            negativo = 1;
            p++;
        }
        if (conta_converter_valor_centavos(p, &saldo_total)) {
            if (negativo) {
                saldo_total = -saldo_total;
            }
            break;
        }
        printf("Valor invalido. Digite o saldo novamente:\n");
    }

    printf("------------- Conta Cadastrada com sucesso ---------\n");

    strcpy((conta_origem->v_contas)[n].codigo, codigo);
    strcpy((conta_origem->v_contas)[n].nome, nome);
    strcpy((conta_origem->v_contas)[n].tipo, tipo);
    (conta_origem->v_contas)[n].saldo_inteiro = (saldo_total / 100);
    (conta_origem->v_contas)[n].saldo_centavos = saldo_total % 100;
    (conta_origem->num_de_contas)++;
}

void conta_listar(Conta_geral *conta_origem)
{
    qsort(conta_origem->v_contas, conta_origem->num_de_contas, sizeof(Conta),
          conta_ordenar);
    for (int i = 0; i < conta_origem->num_de_contas; i++) {
        printf("%s %s %s\n", conta_origem->v_contas[i].tipo,
               conta_origem->v_contas[i].codigo,
               conta_origem->v_contas[i].nome);
    }
}
static int conta_eh_filha(char *mae, Conta filha)
{
    // se o começo for igual a da mae e filha
    char quebra = '.';
    int tamanho = strlen(mae);
    char *resto_filha;

    // se o começo da filha é igual a da mae
    if (strncmp(mae, filha.codigo, tamanho) == 0) {
        resto_filha = filha.codigo + tamanho + 1;
        // se o codigo tem um ponto depois da mae e se nao tem outro ponto
        // depois do degrau do filho
        if (filha.codigo[tamanho] == quebra &&
            strchr(resto_filha, quebra) == NULL) {
            return 1;
        }
    }
    return 0;
}

/// /
///
static long conta_saldo_hierarquico(const Conta_geral *conta_origem,
                                    char *codigo_fornecido)
{
    // o indice da mae

    int ind_mae = conta_encontrar(codigo_fornecido, conta_origem);
    if (ind_mae == -1){
     return 0;}
    Conta *cofre_contas = conta_origem->v_contas;
    Conta mae = cofre_contas[ind_mae];
    long long saldo_filha;
    long long saldo_total = mae.saldo_inteiro * 100LL + mae.saldo_centavos;

    // controlar o for
    int qnt_contas = conta_origem->num_de_contas;
    // se a conta  tiver filhos
    if (conta_tem_filhos(codigo_fornecido, conta_origem)) {
        // ele responsavel por verificar cada conta

        for (int i = 0; i < qnt_contas; i++) {
            // tem filha , a primeira conta do vetor é filha, se sim
            if (conta_eh_filha(codigo_fornecido, cofre_contas[i])) {
                // guardando o da filha
                saldo_filha = conta_saldo_hierarquico(conta_origem,
                                                      cofre_contas[i].codigo);
                // saldo da mae + fiha
                saldo_total += saldo_filha;
                // se ela no for minha filha, pula pro proximo
            }
        }
    }
    return saldo_total;
}
// o codigo que e vou passar e o nivel, sempre vai começar do nivel zero nivel
// filha vai ser nivel 1 e a neta 2
static void conta_imprimir_arvore(const Conta_geral *conta_origem, char *codigo, int nivel)
{
    // onde a conta ta no vetor
    int ind = conta_encontrar(codigo, conta_origem);
    // se nao achou, nao imprime nada
    if (ind == -1){
     return;}

    Conta *v = conta_origem->v_contas;

    // 2 espacos por nivel + o codigo da conta
    char linha[64];
    snprintf(linha, sizeof(linha), "%*s%s", nivel * 2, "", codigo);

    // imprime a conta, so o saldo dela
    printf("%-24s %-20s R$ ", linha, v[ind].nome);
    // indi da conta encontrada
    conta_imprimir_dinheiro(v[ind].saldo_inteiro * 100LL + v[ind].saldo_centavos);

    // procura as filhas
    for (int i = 0; i < conta_origem->num_de_contas; i++) {
        // se for filha direta, chama de novo com um nivel a mais
        if (conta_eh_filha(codigo, v[i]))
            conta_imprimir_arvore(conta_origem, v[i].codigo, nivel + 1);
    }
}

static void conta_imprimir_saldo_hierarquico(Conta_geral *conta_origem,char *codigo_fornecido)
{
    // pra ordenar o vetor pra imprimir na ordem
    qsort(conta_origem->v_contas, conta_origem->num_de_contas, sizeof(Conta),conta_ordenar);

    // se a conta nao existe
    if (conta_encontrar(codigo_fornecido, conta_origem) == -1) {
        printf("Conta nao encontrada\n");
        return;
    }

    printf("\n%-24s %-20s %s\n", "Codigo", "Conta", "Saldo");
    printf("----------------------------------------\n");

    // imprime a conta e as descendentes, comecando no nivel 0
    conta_imprimir_arvore(conta_origem, codigo_fornecido, 0);

    // o total da mae somado com as descendentes
    printf("----------------------------------------\n");
    printf("%-24s %-20s R$ ", "Total", "");
    conta_imprimir_dinheiro(conta_saldo_hierarquico(conta_origem, codigo_fornecido));
}


void conta_saldo(Conta_geral *conta_origem)
{

    char parar[2] = "0";
    char cod_conta[20];
    const int nao_existe = -1;

    printf("Digite o numero da conta: ");
    scanf("%19s", cod_conta);

    // conta_encontrar ja é uma funcao auxiliar la encima, e retorna o indice
    int indcont = conta_encontrar(cod_conta, conta_origem);

    // enquanto a conta digitada nao existir
    while (indcont == nao_existe) {
        printf("Conta não existente\n");
        printf("Digite o número da conta ou digite 0 para voltar para ao menu "
               "principal\n");
        scanf("%19s", cod_conta);

        // volta para o menu
        if (strcmp(cod_conta, parar) == 0) {
            return;
        }
        // verficacao
        indcont = conta_encontrar(cod_conta, conta_origem);
    }
    // agora ele que é responsavel por printar
    conta_imprimir_saldo_hierarquico(conta_origem, cod_conta);
    printf(
        "\n------------------------------------------------------------------");
}

int conta_salvar_contas(const Conta_geral *conta_origem,FILE *arq){
   int num_contas_verf = fwrite(&conta_origem->num_de_contas,sizeof(int),1,arq);
   if (num_contas_verf != 1){
    return 0;
   } 
   int contas_verf = fwrite(conta_origem->v_contas,sizeof(Conta),conta_origem->num_de_contas,arq);
   if(contas_verf != conta_origem->num_de_contas){
    return 0;
   }
   return 1;
}

static int conta_tem_terminador_nulo(const char *str, size_t tam)
{
    for (size_t i = 0; i < tam; i++) {
        if (str[i] == '\0') {
            return 1;
        }
    }
    return 0;
}

int conta_carregar_contas(Conta_geral *conta_origem, FILE *arq)
{
    int qtd = 0;

    if (conta_origem == NULL || arq == NULL) {
        return 0;
    }

    if (fread(&qtd, sizeof(int), 1 , arq) != 1){
        printf("Erro: arquivo truncado ao ler quantidade de contas.\n");
        return 0;
    }

    if (qtd < 0 || qtd > 100000) {
        printf("Erro: arquivo corrompido (quantidade de contas invalida: %d).\n", qtd);
        return 0;
    }

    int nova_cap = conta_origem->capacidade;
    if (qtd > nova_cap) {
        nova_cap = qtd;
    }

    Conta *novo_vetor = NULL;
    if (qtd > 0) {
        novo_vetor = malloc((size_t)nova_cap * sizeof(Conta));
        if (novo_vetor == NULL) {
            printf("Erro de memoria ao carregar contas.\n");
            return 0;
        }

        size_t lidos = fread(novo_vetor, sizeof(Conta), (size_t)qtd, arq);
        if (lidos != (size_t)qtd) {
            printf("Erro: arquivo truncado ao ler contas (%zu de %d).\n", lidos, qtd);
            free(novo_vetor);
            return 0;
        }

        for (int i = 0; i < qtd; i++) {
            if (!conta_tem_terminador_nulo(novo_vetor[i].nome, sizeof(novo_vetor[i].nome)) ||
                !conta_tem_terminador_nulo(novo_vetor[i].codigo, sizeof(novo_vetor[i].codigo)) ||
                !conta_tem_terminador_nulo(novo_vetor[i].tipo, sizeof(novo_vetor[i].tipo))) {
                printf("Erro: conta %d corrompida (texto sem '\\0').\n", i);
                free(novo_vetor);
                return 0;
            }
        }
    }

    free(conta_origem->v_contas);
    conta_origem->v_contas = novo_vetor;
    conta_origem->num_de_contas = qtd;
    conta_origem->capacidade = nova_cap;
    return 1;
}

