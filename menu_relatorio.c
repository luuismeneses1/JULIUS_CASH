#include <stdio.h>
# include <stdlib.h>
#include "menu_relatorio.h"
#include "relatorio.h"
#include "auxiliares.h"
#include "extrato.h"
void relatorio_contas_balancete(FILE *saida ,Conta_geral *conta_geral, Lancamento *sentinela);
void relatorio_extrato_conta(Conta_geral *conta_geral, Lancamento *sentinela);


//                                                                               AUXILIARES DO MENU


//responsavel por salvar os relatorios na pasta  documentos/relatorios
static char * abrir_caminho(void){
    static char pasta_relatorio[500];
    char pasta_final[500];
    char local_pasta[300];
    // o nome do usuario vem junto 
    char *home=getenv("HOME");
    // se nao estamaos no linux ou no mac ele retorna um null

///               LINUX OU MAC

    // se estamos no mac ou linux
    if(home!=NULL){
    // vamos colocar a localizacao da pasta
  
        // pra montar o local
    char local_pasta_temp[300];

    snprintf(local_pasta_temp, sizeof(local_pasta_temp), "test -d \"%s/Documentos\"", home);
    // juntei tudo formatado como no comando agora  texto

    // esse comando faz procurar no computador o local da pasta
    if(system(local_pasta_temp)== 0){
    // temos o caminho
   
        // pra montar o local
    snprintf(local_pasta,sizeof(local_pasta),"%s/Documentos",home);
    snprintf(pasta_final, sizeof(pasta_final), "mkdir -p \"%s/JULIUSCASH_RELATORIOS\"", local_pasta);
    // crie a pasta final
    system(pasta_final);
    snprintf(pasta_relatorio,sizeof(pasta_relatorio),"%s/JULIUSCASH_RELATORIOS",local_pasta);

    return pasta_relatorio;
    }
    else{
    // coloquei isso porque no mac a pasta é ingles
    snprintf(local_pasta,sizeof(local_pasta),"%s/Documents",home);

    snprintf(pasta_final, sizeof(pasta_final), "mkdir -p \"%s/JULIUSCASH_RELATORIOS\"", local_pasta);
    // crie a pasta final
    system(pasta_final);
    snprintf(pasta_relatorio,sizeof(pasta_relatorio),"%s/JULIUSCASH_RELATORIOS",local_pasta);

    return pasta_relatorio;
    }}

    /// se devolveu o null significa que provavelmente estamos no Windows
    // porque no windows o dominio é outro
    char *usuario=getenv("USERPROFILE");
    // se der problema  ele salva na pasta do proprio projeto
    if(usuario== NULL){
        return NULL;
    }
// mesma coisa do de cima 

    snprintf(local_pasta,sizeof(local_pasta),"%s\\Documents",usuario);

        // se encontrou a pasta
        snprintf(pasta_final, sizeof(pasta_final), "mkdir \"%s\\JULIUSCASH_RELATORIOS\"", local_pasta);
        system(pasta_final);
            //se deu certo
       snprintf(pasta_relatorio, sizeof(pasta_relatorio), "%s\\JULIUSCASH_RELATORIOS", local_pasta);
        return pasta_relatorio;
        

}


// agora para gerenciar os nomes pq tava reescrevendo
static FILE *nome_arquivo(char * tipo){
    char *pasta=abrir_caminho();
    // isso daqui é pra guardar o caminho completo
    char caminho_arquivo[500];
    // pq vamos assumir que nao foi gerado  nenhum ainda
    int numero=1;

    while(1){
    if(pasta!= NULL){
        while (1) {
        if (pasta != NULL) {
            snprintf(caminho_arquivo, sizeof(caminho_arquivo), "%s/%s_%d.csv", pasta,tipo, numero);
        } else {
            // aqui vai salvar na pasta pura do nosso programa
            snprintf(caminho_arquivo, sizeof(caminho_arquivo), "%s_%d.csv", tipo, numero);
        }
        // se ele encontrou é porque existe e rodamos denovo o while ate dar null ou seja nao ter o arquivo
        FILE *teste = fopen(caminho_arquivo, "r");
        if (teste == NULL) {
            // achou entao temos o nosso nome
            break; 
        }
        // lembrar que é importante fechar
        fclose(teste);
        numero++;
    }
    // temos um nome unico
    return fopen(caminho_arquivo, "w");
    }

    }
    }






// restante da linha digitada não importa  
static void limpar_entrada(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}
// Retorna a data como AAAAMMDD com aquela continha ali embaixo 
static int ler_data(const char *mensagem)
{
    int dia, mes, ano;

    while (1) {
        printf("%s (dd/mm/aaaa): ", mensagem);
        int lidos = scanf("%d/%d/%d", &dia, &mes, &ano);

        if (lidos == EOF) {
            return 0;
        }

        limpar_entrada();

        if (lidos == 3 && auxiliares_verificar_data(dia, mes, ano)) {
            return ano * 10000 + mes * 100 + dia;
        }

        printf("Data invalida. Tente novamente.\n");
    }
}













//                                  PARTE DO MENU

// Pergunta a data verifica se existe  limpa a entrada e manda para a funcao de consulta o periodo 
static void menu_extrato_por_periodo(Lancamento *sentinela,FILE *saida)
{
    char codigo_conta[20];

    printf("\n================= EXTRATO POR PERIODO =================\n");
    printf("Digite o codigo da conta (ex: 1.1.2): ");
    if (scanf("%19s", codigo_conta) != 1) {
        return;
    }
    limpar_entrada();

    int data_inicio = ler_data("Data inicial");
    if (data_inicio == 0) {
        return;
    }

    int data_fim = ler_data("Data final");
    if (data_fim == 0) {
        return;
    }

    extrato_consultar_periodo(saida,sentinela, codigo_conta, data_inicio, data_fim);
}


static void exportar_extrato_menu(Conta_geral *conta_geral, Lancamento *sentinela){

  int opcao = -1;

    while(opcao != 0){
        printf("\n================= EXPORTACAO RELATORIO CSV =================\n");
        printf("1 - Balancete de verificacao\n");
        printf("2 - Extrato de conta por periodo\n");
        printf("0 - Voltar\n");
        printf("Escolha: ");

        int resultado = scanf("%d", &opcao);
        auxiliares_verificar_letra(&opcao, resultado);

        switch(opcao){
            case 1:{
            // a saida é na escrita
                FILE *arquivo=nome_arquivo("balancente");
                if(arquivo == NULL){
                    printf("\nNAO FOI POSSIVEL ABRIR O ARQUIVO\n");
                     break;
                }
                else{
                relatorio_contas_balancete(arquivo,conta_geral,sentinela);
                // precisa fechar o arquivo se nao nao salva 
                fclose(arquivo);

                // so pra ficar boninitinho
                char *pasta = abrir_caminho();
                    if (pasta != NULL) {
                        printf("\nExportacao feita com sucesso! Salvo em: %s\n", pasta);
                    } else {
                        printf("\nExportacao feita com sucesso na pasta do projeto!\n");
                    }
                break;}}
            case 2:{
                FILE * saida=nome_arquivo("Extrato_periodo");
                if(saida == NULL){
                    printf("\nNAO FOI POSSIVEL ABRIR O ARQUIVO\n");
                     break;
                }
               else{ menu_extrato_por_periodo(sentinela,saida);
                fclose(saida);
                char *pasta = abrir_caminho();
                    if (pasta != NULL) {
                        printf("\nExportacao feita com sucesso! Salvo em: %s\n", pasta);
                    } else {
                        printf("\nExportacao feita com sucesso na pasta do projeto!\n");
                    }
                break;}}
            case 0:
                break;
            default:
                printf("Opcao invalida.\n");
        }
    }
  

}


void relatorios_menu(Conta_geral *conta_geral, Lancamento *sentinela){
    int opcao = -1;

    while(opcao != 0){
        printf("\n===== RELATORIOS =====\n");
        printf("1 - Balancete de verificacao\n");
        printf("2 - Extrato de conta por periodo\n");
        printf("3 - Exportar extrato csv\n");
        printf("0 - Voltar\n");
        printf("Escolha: ");

        int resultado = scanf("%d", &opcao);
        auxiliares_verificar_letra(&opcao, resultado);

        switch(opcao){
            case 1:
            //  que é no terminal
                FILE *saida = stdout;
                relatorio_contas_balancete(saida,conta_geral, sentinela);
                break;
            case 2:
                FILE *teclado=stdout;
                menu_extrato_por_periodo(sentinela,teclado);
                break;
            case 3:
                exportar_extrato_menu(conta_geral, sentinela);
            case 0:
                break;
            default:
                printf("Opcao invalida.\n");
        }
    }
}