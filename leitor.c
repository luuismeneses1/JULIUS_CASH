# include <stdio.h>
# include <string.h>
# include "lancamentos.h"
# include "conta.h"
#include "leitor.h"
#include <stdlib.h>
#include "auxiliares.h"
#include "atributos.h"


///                                                        VALIDAÇÕES

// separa dia/mes/ano da data no formato dd/mm/aaaa
static int leitor_valida_data(char *data, int *dia, int *mes, int *ano){
    int d, m, a;
    // o sscanf devolve quantos campos preencheu, tem que ser 3
    if(sscanf(data, "%d/%d/%d", &d, &m, &a) != 3){
        return 0;
    }
    // verifico se a data existe de verdade
    if(!auxiliares_verificar_data(d, m, a)){
        return 0;
    }
    *dia = d;
    *mes = m;
    *ano = a;
    return 1;
}

// o valor pode vir negativo  e com virgula ou ponto
// devolve o valor em centavos pra nao usar float
static int leitor_valida_valor(char *valor, long long *centavos){
    int negativo = 0;
    long long reais = 0, cents = 0;

    // guardo o sinal e pulo ele, senao o -0.50 perderia o sinal
    if(valor[0] == '-'){
        negativo = 1;
        valor++;
    }

    // vou ver se ta formato com virgula ou ponto
    char *virgula = strchr(valor, ',');
    if(virgula != NULL){
        // troco
        *virgula = '.';
    }

    char *ponto = strchr(valor, '.');
    if(ponto != NULL){
        //  se tiver  ponto preciso ler reais e centavos
        if(sscanf(valor, "%lld.%lld", &reais, &cents) != 2){
            return 0;
        }
        // conto quantos digitos tem depois do ponto
        int casas = strlen(ponto + 1);
        if(casas > 2){
            return 0; // mais de 2 casas nao e dinheiro por que 0.99
        }
        if(casas == 1){
            cents = cents * 10; // aqui pra tratar os caso de 10.5 porque tava dando erro tava dizendo que 10.5 era 10.05
        }
    } else {
        // sem ponto so os reais
        // verifico se so tem reias
        if(sscanf(valor, "%lld", &reais) != 1){
            return 0;
        }
    }

    long long total = reais * 100 + cents;

    // nao faz sentido fazer um lancamento de nada
    if(total == 0){
        return 0;
    }
    // se o dinheiro for negativo a gente vai conservar o sinal
    if(negativo){
        total = -total;
    }
    *centavos = total;
    return 1;
}


///                                                        PERGUNTAS PARA O USUARIO

// pede o codigo de uma conta e repete ate achar uma valida
// devolve o indice da conta ou -1 se o usuario digitou 0
// indice_proibido e pra contrapartida nao ser a mesma conta do banco (no banco passo -1)
static int leitor_pedir_conta(char *mensagem, Conta_geral *geral, int indice_proibido, char *codigo){
    while(1){
        printf("%s", mensagem);
        // %19s porque o codigo tem 20 posicoes e uma e do \0
        if(scanf("%19s", codigo) != 1){
            return -1;
        }
        // 0 se quiser cancelar
        if(strcmp(codigo, "0") == 0){
            return -1;
        }
        // procuro a conta
        int indice = conta_encontrar(codigo, geral);

        if(indice == -1){
            printf("Conta inexistente.\n");
            // verificar se a conta tem filhos por causa do padrao
        } else if(conta_tem_filhos(codigo, geral)){
            printf("Essa conta tem filhas, escolha uma conta sem filhas.\n");
            // se a conta de origem for igual a de destino
        } else if(indice == indice_proibido){
            printf("A contrapartida tem que ser diferente do banco.\n");
            // tudo certo
        } else {

            return indice;
        }
    }
}


///                                                        CRIAÇÃO DO LANÇAMENTO

// cria o lancamento com 2 partidas e coloca na lista
// valor positivo: o dinheiro ENTRA no banco (origem = contrapartida, destino = banco)
// valor negativo: o dinheiro SAI do banco (origem = banco, destino = contrapartida)
static int leitor_criar_lancamento(Conta_geral *geral, Lancamento *sentinela, int dia, int mes, int ano,char *descricao, long long centavos, char *banco, char *contra){

    // calloc deixa tudo zerado
    Lancamento *novo = calloc(1, sizeof(Lancamento));
    if(novo == NULL){
        return 0;
    }
    // sao sempre 2 partidas: uma debito e uma credito
    novo->partidas = calloc(2, sizeof(Partida));
    if(novo->partidas == NULL){
        free(novo);
        return 0;
    }

    // decido origem e destino pelo sinal do valor
    char *origem = banco;
    char *destino = contra;
    long long valor = -centavos; // se era negativo, aqui fica positivo
    if(centavos > 0){
        origem = contra;
        destino = banco;
        valor = centavos;
    }

    // partida da origem: Debito
    strcpy(novo->partidas[0].codigo_conta, origem);
    novo->partidas[0].valor_centavos = valor;
    strcpy(novo->partidas[0].tipo, "Debito");

    // partida do destino: Credito
    strcpy(novo->partidas[1].codigo_conta, destino);
    novo->partidas[1].valor_centavos = valor;
    strcpy(novo->partidas[1].tipo, "Credito");

    novo->quantidade_partidas = 2;
    novo->data_dia = dia;
    novo->data_mes = mes;
    novo->data_ano = ano;
    novo->data_total = dia + (mes * 100) + (ano * 10000); // mesma conta do lancamentos_criar
    strncpy(novo->descricao, descricao, sizeof(novo->descricao) - 1);

    atributos_marcar(&novo->atributos, ATRIBUTO_IMPORTADO);

    // atualiza o saldo das contas, se falhar libero tudo
    if(!lancamento_aplicar_saldos(geral, novo, 0)){
        free(novo->partidas);
        free(novo);
        return 0;
    }

    // so coloco na lista depois que o saldo deu certo
    lancamento_inserir_ordenado(sentinela, novo);
    return 1;
}
///                                                        PROCESSAMENTO DA LINHA

// trata uma linha do arquivo e devolve o que aconteceu
// 1 = virou lancamento, 2 = usuario pulou, 0 = erro, 3 = linha ignorada vazia ou cabecalho
static int leitor_processar_linha(char *linha, int nlinha, Conta_geral *conta_geral, Lancamento *sentinela,char *banco, int indice_banco, int usar_fixa, char *fixa){

    int dia, mes, ano;
    long long centavos = 0;
    char contra[20];

    // linha em branco ou cabecalho nao tem dado, so ignoro
    if(linha[0] == '\0'){
        return 3;
    }
    if(nlinha == 1 && strncmp(linha, "data;", 5) == 0){
        return 3;
    }

    ///                                                        EXTRAÇÃO DOS DADOS

    //       DATA

    char *quebra = strchr(linha, ';');
    if(quebra == NULL){
        printf("LINHA %d : ERRO DA DATA \n", nlinha);
        return 0;
    }
    *quebra = '\0';
    char *data = linha;

    //     DESCRIÇÃO

    char *resto = quebra + 1;
    char *quebra2 = strchr(resto, ';');
    if(quebra2 == NULL){
        printf("LINHA %d : ERRO NA DESCRIÇÃO\n", nlinha);
        return 0;
    }
    *quebra2 = '\0';
    char *descricao = resto;

    //      VALOR

    char *valor = quebra2 + 1;
    if(valor[0] == '\0'){
        printf("LINHA %d : ERRO NO VALOR\n", nlinha);
        return 0;
    }

    ///                                 TRATAMENTO DE DADOS

    if(!leitor_valida_data(data, &dia, &mes, &ano)){
        printf("LINHA %d : DATA INVALIDA (%s)\n", nlinha, data);
        return 0;
    }
    // o ; existe, mas a descricao pode estar vazia
    if(descricao[0] == '\0'){
        printf("LINHA %d : DESCRICAO VAZIA\n", nlinha);
        return 0;
    }
    if(!leitor_valida_valor(valor, &centavos)){
        printf("LINHA %d : VALOR INVALIDO (%s)\n", nlinha, valor);
        return 0;
    }

    ///                                 CONTRAPARTIDA

    if(usar_fixa){
        // o usuario escolheu  pra todas, uso sempre a mesma
        strcpy(contra, fixa);
    } else {
        // senao mostro a linha e pergunto a contrapartida
        printf("\nLinha %d: %02d/%02d/%04d | %s | R$ ", nlinha, dia, mes, ano, descricao);
        conta_imprimir_dinheiro(centavos);

        int indice = leitor_pedir_conta("Contrapartida (codigo ou 0 pra pular a linha): ",conta_geral, indice_banco, contra);
        if(indice == -1){
            printf("LINHA %d : PULADA PELO USUARIO\n", nlinha);
            return 2;
        }
    }

    //// PARTE DO LANÇAMENTO

    if(!leitor_criar_lancamento(conta_geral, sentinela, dia, mes, ano,descricao, centavos, banco, contra)){
        printf("LINHA %d : LANCAMENTO INVALIDO\n", nlinha);
        return 0;
    }
    return 1;
}


 static FILE * abrir_arquivo( const char *Nome){

    // Lembrar que o r é de read

    FILE *Arquivo= fopen(Nome,"r");
    // verificando se funcionou
    if (Arquivo== NULL){
        printf("Não foi possivel acessar o arquivo %s\n",Nome);
        return NULL;
    }
    return Arquivo;
}


int leitura(char *Nome,Conta_geral *conta_geral, Lancamento *sentinela){

    FILE *Arquivo= abrir_arquivo(Nome);
    if(Arquivo == NULL){
        return 0;
    }


    ///                                                        CONFIGURAÇÃO DA IMPORTAÇÃO

    char banco[20]; // codigo do banco
    char fixa[20]; // so vai ser usada se o usuario escolher a mesma conta para todos os lançamento
    char resposta[20];// se foi sim ou nao

    int usar_fixa = 0; // 1 = mesma contrapartida pra todas as linhas, 0 = pergunta a cada linha
    /// aqui é so pra ter um controle 
    int importadas = 0, puladas = 0, erros = 0;

    printf("\nContas disponiveis:\n");
    conta_listar(conta_geral);

    // a conta do banco e a mesma pro extrato inteiro, pergunto so uma vez
    int indice_banco = leitor_pedir_conta("\nCodigo da conta do banco (0 pra cancelar): ",conta_geral, -1, banco);
    // se o usuario digitou 0 a funcao devolve -1, entao cancelo a importacao
    if(indice_banco == -1){
        printf("Importacao cancelada.\n");
         // o arquivo ja foi aberto, entao preciso fechar antes de sair
        fclose(Arquivo);
        return 0;
    }

    printf("Usar a mesma contrapartida pra todas as linhas? (s/n): ");
     // o scanf devolve quantos itens leu, se nao foi 1 a entrada acabou ou deu erro
    if(scanf("%19s", resposta) != 1){
        fclose(Arquivo);
        return 0;
    }
    // resposta[0] e a primeira letra digitada
    if(resposta[0] == 's' || resposta[0] == 'S'){
        int indice_fixa = leitor_pedir_conta("Codigo da contrapartida (0 pra cancelar): ",conta_geral, indice_banco, fixa);
 // se o usuario digitou 0, cancelo a importacao
        if(indice_fixa == -1){
            printf("Importacao cancelada.\n");
            fclose(Arquivo);
            return 0;
        }
//   vao usar a mesma conta
        usar_fixa = 1;
    }


        ///                                                        LEITURA DAS LINHAS

    // linha: guarda o texto da linha lida 
    char linha[300];
    // nlinha: numero da linha atual, serve pras mensagens de erro dizerem qual linha falhou
    int nlinha = 0;

    // o fgets le uma linha do arquivo por vez e devolve NULL quando o arquivo acaba
    while(fgets(linha, sizeof(linha), Arquivo) != NULL){

        nlinha++;
        // o fgets deixa o Enter no final da linha, o strcspn acha a posicao dele 
        // e eu escrevo \0 ali pra cortar uo \r aparece em arquivos criados no Windows
        linha[strcspn(linha, "\r\n")] = '\0';

        // a leitor_processar_linha faz todo o trabalho da linha e devolve o que aconteceu
        int resultado = leitor_processar_linha(linha, nlinha, conta_geral, sentinela,banco, indice_banco, usar_fixa, fixa);

        // aqui eu so conto o resultado, nao preciso saber como a linha foi tratada
        if(resultado == 1){
            importadas++;   // virou lancamento
        } else if(resultado == 2){
            puladas++;      // o usuario escolheu pular
        } else if(resultado == 0){
            erros++;        // linha com problema
        }
        //linha vazia ou cabecalho nao conta em nada
    }

    // terminei de ler, entao fecho o arquivo
    fclose(Arquivo);

    ///                                                        RESUMO

    // mostra quantas linhas foram importadas, puladas pelo usuario e com erro
    printf("\nImportadas: %d | Puladas: %d | Com erro: %d\n", importadas, puladas, erros);
    // 1 = a importacao chegou ate o fim
    return 1;
}