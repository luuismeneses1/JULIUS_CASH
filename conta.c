#include "conta.h"
#include "auxiliares.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

int conta_igual(char codigo[],const Conta v[],int n){
    for(int i = 0;i<n ; i++){
    if(strcmp(codigo,v[i].codigo) == 0 )
        return 1 ;
    } 
    return 0 ;
}

void conta_atualizar_saldo(Conta *conta, double valor){   
    /* a função separa o valor recebido em parte real e parte centavos e atualizada sua respectiva parte e so precisa juntar na hora de printar*/
    long long reais = (long long)valor;
    long long centavos = (long long)((valor - reais) * 100 + 0.5);

        conta->saldo_inteiro += reais;
        conta->saldo_centavos += centavos;

    conta->saldo_inteiro += conta->saldo_centavos / 100;
    conta->saldo_centavos %= 100;
}

int conta_encontrar(char codigo[], const Conta v_contas[], int qnt_contas){
    for (int i = 0; i < qnt_contas; i++){
        if(strcmp(codigo, v_contas[i].codigo) == 0){
            return i;
        }
    }
    return -1;
}

static int conta_pai(char codigo[],const Conta v_conta[],int n){
    // vai ler quantos caracteres tem
    int Tam_cod = strlen(codigo);

    char copia_cod[20];
    // se o tamanho for menor que 3 nao tem ja que precisa ser 1.1
    if(Tam_cod< 3){
        return 0;
    }

    strcpy(copia_cod,codigo);
        int ultimo_ponto = Tam_cod - 2;
        copia_cod[ultimo_ponto] = '\0';
        if(conta_igual(copia_cod,v_conta,n) == 1 ){
            return 0;
        }
    return 1;
}

static int conta_verificar_tipo(char* tipo){
    char* v[5] = {"Ativo","Passivo","Receita","Despesa","Patrimonio liquido"};
    for(int i = 0; i < 5 ; i++){
    if(strcmp(tipo,v[i])== 0){
        return 0;
    }}
    return 1;
}

static int conta_verificar_codigo(char* codigo){
    for(int i = 0;codigo[i]!= '\0';i++){
        if(codigo[i]>64){
            return 1;
        }
    }
        return 0;
}

static int conta_ordenar(const void *a, const void *b) {
    const Conta *contaA = a;
    const Conta *contaB = b;

    return strcmp(contaA->codigo, contaB->codigo);
}

static void conta_corrigir_saldo (Conta *v_contas,int num_contas,int posicao,char *cod_conta,long long *saldo_real,long long *saldo_centavos){
    /*Função que vai corrigir o saldo das contas pais e caso seja uma conta filho nao faz nada*/

    int tamanho_pai = strlen(cod_conta);
    /*variaveis "locais" vão ser iguais ao saldo da conta para eu alterar apenas essas variaveis e não o saldo original*/
    *saldo_real = v_contas[posicao].saldo_inteiro;
    *saldo_centavos = v_contas[posicao].saldo_centavos;
    for(int i = 0;i < num_contas;i++){
        if(i == posicao){
            continue;
        }
    char conta_dependete = v_contas[i].codigo[tamanho_pai];
    if (strncmp(cod_conta, v_contas[i].codigo, tamanho_pai) == 0 &&  conta_dependete =='.'){
            *saldo_real += v_contas[i].saldo_inteiro;
            *saldo_centavos += v_contas[i].saldo_centavos;
        }
    }
    *saldo_real += *saldo_centavos / 100;
    *saldo_centavos = *saldo_centavos % 100;
    /*caso tenha estouro d centavos*/
}

void conta_cadastrar(Conta **v_contas,int *num_de_contas,int *capacidade){
    char codigo[20];
    char nome[50];
    char tipo[20];
    int n = *num_de_contas;
    double saldo = 0.0;

         // verificacao de memoria  

    *v_contas = auxiliares_realocar_memoria(capacidade,num_de_contas,*v_contas,sizeof(Conta));
    

    printf("----------- Cadastrando nova conta -----------\n");
    printf("Digite o codigo da conta\n");
    printf("Ex: '1.1.1'\n");
    scanf("%19s", codigo);
    int erro_igual = conta_igual(codigo,*v_contas,n );
    int erro_pai = conta_pai(codigo,*v_contas,n);
    int erro_letra = conta_verificar_codigo(codigo);
    while (erro_igual != 0 || erro_pai != 0 || erro_letra != 0)
    {   
        if(erro_letra == 1){
            printf("Esse codigo e invalido siga o exemplo acima\n");
    }
        else if(erro_igual == 1){
            printf("Esse codigo ja foi cadastrado,tente outro:\n");
    }   else if(erro_pai == 1){
            printf("O codigo pai nao existe tente outro codigo: \n");
    } 
        scanf("%19s",codigo);
        erro_igual = conta_igual(codigo,*v_contas,n );
        erro_pai = conta_pai(codigo,*v_contas,n);
        erro_letra = conta_verificar_codigo(codigo);
    }
    printf("Digite o nome da conta\n");
    printf("Ex: 'Nubank'\n");
    scanf(" %49[^\n]", nome);
    printf("Digite o tipo da conta\n");
    printf("Opcoes disponiveis: Ativo | Passivo | Receita | Despesa | Patrimonio liquido \n");
    int c;
    while ((c = getchar()) != '\n' && c != EOF); /*Limpa buffer porque o fgets tava dando invalido logo de primeira*/
    fgets(tipo,20,stdin);
    tipo[strcspn(tipo,"\n")] = '\0';
    int erro_tipo = conta_verificar_tipo(tipo); 
    while(erro_tipo != 0){
        printf("Tipo Invalido tente novamente com uma das opcoes acima:\n");
        fgets(tipo,20,stdin);
        tipo[strcspn(tipo,"\n")] = '\0';
        erro_tipo = conta_verificar_tipo(tipo);
    }
    printf("Informe o saldo inicial da conta:\n");
    scanf("%lf",&saldo);
    printf("------------- Conta Cadastrada com sucesso ---------\n");
    printf(" \n");
    printf(" \n");
    printf(" \n");
    printf(" \n");

    strcpy((*v_contas)[n].codigo,codigo);
    strcpy((*v_contas)[n].nome,nome);
    strcpy((*v_contas)[n].tipo,tipo);
    (*v_contas)[n].saldo_inteiro = (long long)saldo;
    (*v_contas)[n].saldo_centavos =  (long long)((saldo - (*v_contas)[n].saldo_inteiro) * 100 + 0.5);
    (*num_de_contas)++;
}

void conta_listar(Conta v_contas[],int num){
    qsort(v_contas,num,sizeof(Conta),conta_ordenar);
    for(int i = 0;i<num;i++){
        printf("%s %s %s\n",v_contas[i].tipo,v_contas[i].codigo,v_contas[i].nome);
    }
}

void conta_saldo(Conta* v_contas,const int num_de_contas){

    char parar[2]="0";
    char cod_conta[20];
    const int nao_existe= -1 ;


    printf("Digite o numero da conta\n");
    scanf("%19s",cod_conta);

    // conta_encontrar ja é uma funcao auxiliar la encima, e retorna o indice
    int indcont = conta_encontrar(cod_conta,v_contas,num_de_contas);

    // enquanto a conta digitada nao existir
    while( indcont == nao_existe)
    {
        printf("Conta não existente\n");
        printf("Digite o número da conta ou digite 0 para voltar para o menu principal\n");
        scanf("%19s",cod_conta);

        // volta para o menu
        if(strcmp(cod_conta,parar) ==0){
            return;
        }
        // verficacao
        indcont = conta_encontrar(cod_conta,v_contas,num_de_contas);

    }
    /*variaveis locais que vão receber o valor da conta pra não precisar alterar o saldo original da conta*/
    long long total_inteiro = 0;
    long long total_centavos = 0;
    conta_corrigir_saldo(v_contas,num_de_contas,indcont,cod_conta,&total_inteiro,&total_centavos);
    printf("------------------------------------------------------------------");
    printf("Saldo Total : %lld,%02lld\n",total_inteiro,total_centavos);

}