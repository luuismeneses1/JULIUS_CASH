#include <stdio.h>
#include <string.h>
#include <stdlib.h>
int num_de_contas;
typedef enum {
    ATIVO = 1,
    PASSIVO,
    RECEITA,
    DESPESA,
    PATRIMONIO_LIQUIDO
} TipoConta;

typedef struct {
    char codigo[20];
    char nome[50];
    TipoConta tipo;
} Conta;

int Conta_igual(char codigo[],Conta v[],int n){
    for(int i = 0;i<n ; i++){
    if(strcmp(codigo,v[i].codigo) == 0 )
        return 1 ;
    } 
    return 0 ;
}
int Conta_pai(char codigo[],Conta v_conta[],int n){
    int Tam_cod = strlen(codigo);
    char copia_cod[20];
    if(Tam_cod< 3){
        return 0;
    }
    strcpy(copia_cod,codigo);
        int ultimo_ponto = Tam_cod - 2;
        copia_cod[ultimo_ponto] = '\0';
        if(Conta_igual(copia_cod,v_conta,n) == 1 ){
            return 0;
        }
    return 1;
}
int ordenar(const void *a, const void *b) {
    const Conta *contaA = a;
    const Conta *contaB = b;

    return strcmp(contaA->codigo, contaB->codigo);
}

void Cadastrar_conta(Conta v_contas[],int *num_de_contas){
    char codigo[20];
    char nome[50];
    int tipo;
    int n = *num_de_contas;
    
    printf("----------- Cadastrando nova conta -----------\n");
    printf("Digite o codigo da conta\n");
    printf("Ex: '1.1.1'\n");
    scanf("%19s", codigo);
    int erro_igual = Conta_igual(codigo,v_contas,n );
    int erro_pai = Conta_pai(codigo,v_contas,n);
    while (erro_igual != 0 || erro_pai != 0)
    {
        if(erro_igual == 1){
        printf("Esse codigo ja foi cadastrado,tente outro:\n");
        scanf("%19s", codigo);
        erro_igual = Conta_igual(codigo,v_contas,n );
    }   if(erro_pai == 1){
        printf("O codigo pai nao existe tente outro codigo: \n");
        scanf("%19s",codigo);
        erro_pai = Conta_pai(codigo,v_contas,n);
    }
    }
    printf("Digite o nome da conta\n");
    printf("Ex: 'Nubank'\n");
    scanf(" %49[^\n]",nome);
    printf("Digite o tipo da conta\n");
    printf("Informe o tipo (1-Ativo, 2-Passivo, 3-Receita, 4-Despesa, 5-Patrimonio Liquido): \n");
    scanf("%d",&tipo);
    while(tipo < 1 || tipo > 5){
        printf("Tipo Invalido tente novamente com uma das opcoes acima:\n");
        scanf("%d",&tipo);
    }
    printf("------------- Conta Cadastrada com sucesso ---------\n");
    printf(" \n");
    printf(" \n");
    printf(" \n");
    printf(" \n");

    strcpy(v_contas[n].codigo,codigo);
    strcpy(v_contas[n].nome,nome);
    v_contas[n].tipo = (TipoConta)tipo;
    (*num_de_contas)++;
}
void Listar_contas(Conta v_contas[],int num){
    qsort(v_contas,num,sizeof(Conta),ordenar);
    for(int i = 0;i<num;i++){
        printf("%d %s %s\n",v_contas[i].tipo,v_contas[i].codigo,v_contas[i].nome);
    }
}