# include <stdio.h>
# include <string.h>
# include "lancamentos.h"
# include "conta.h"


FILE * abrir_arquivo( const char *Nome){

    // Lembrar que o r é de read

    FILE *Arquivo= fopen(Nome,'r');
    // verificando se funcionou
    if (Arquivo== NULL){
        printf("Não foi possivel acessar o arquivo %s\n",Nome);
        return NULL;
    }
    return Arquivo;
}


int leitura(const char *Nome,Conta_geral *conta_geral, Lancamento *sentinela){

    FILE *Arquivo= abrir_arquivo(Nome);
    if(Arquivo == NULL){
        printf("Não foi possivel acessar o Arquivo\n");
        return 0;
    }



    // leitura de linha
    char linha[100];
    // Pegando de cada linha
    while(fgets(linha,sizeof(linha),Arquivo)!=NULL){

        // retirar o enter da linha
        linha[strcspn(linha,"\r\n")]='\0';
        // tratei a linha
        // pra encontrar onde ta o primeiro ; ja que ele é que separa os dados
     
        
        ///                                                        TRATAMENTO DOS DADOS



        //      TRATAMENTO DA  DATA

         char * quebra=strchr(linha,';');

         if(quebra == NULL){
            printf("ERRO DA DATA\n");
            // ignora
            continue;
         }

        *quebra='\0';
        char *data=linha;

        //     TRATAMENTO DA DESCRIÇÃO

        char *resto=quebra+1;
        char *quebra2= strchr(resto,';');

        if(quebra2 == NULL){
            printf("ERRO NA DESCRIÇÃO\n");
            continue;
        }
        *quebra2='\0';
        char *descricao=resto;


        //     TRATAMENTO DO VALOR

        char *valor= quebra2+1;
        if (valor == '\0'){
            printf("ERRO NO VALOR\n");
            continue;
        }

        //// PARTE DO LANÇAMENTO

        Lancamento *novo=lancamentos_criar(conta_geral,sentinela);
        if (novo == NULL){
            printf(" LANCAMENTO INVALIDO");
            continue;
        }
        


    }


}
/// nao terminei
