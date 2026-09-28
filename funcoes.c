#include <stdio.h>
#include <string.h>
#include <stdlib.h>


/*Structs para criar contas*/

typedef struct {
    char codigo[20];
    char nome[50];
    char tipo[20];
    int saldo;
} Conta;

/*Funções auxiliares*/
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
int verificar_tipo(char* tipo){
    char* v[5] = {"Ativo","Passivo","Receita","Despesa","Patrimonio liquido"};
    for(int i = 0; i < 5 ; i++){
    if(strcmp(tipo,v[i])== 0){
        return 0;
    }}
    return 1;
}
int verificar(char* codigo){
    for(int i = 0;codigo[i]!= '\0';i++){
        if(codigo[i]>64){
            return 1;
        }
    }
        return 0;
}
int ordenar(const void *a, const void *b) {
    const Conta *contaA = a;
    const Conta *contaB = b;

    return strcmp(contaA->codigo, contaB->codigo);
}


/*Funções Principais*/

void Cadastrar_conta(Conta **v_contas,int *num_de_contas,int *capacidade){
    char codigo[20];
    char nome[50];
    char tipo[20];
    int n = *num_de_contas;
    
    if(*num_de_contas == *capacidade){
        *capacidade *= 2;
        Conta *Novo_vcontas = (Conta*) realloc(v_contas,(*capacidade) * sizeof(Conta));
        if(Novo_vcontas == NULL){
            printf("erro de memoria");
            return;
        }
        *v_contas = Novo_vcontas;
    }
    printf("----------- Cadastrando nova conta -----------\n");
    printf("Digite o codigo da conta\n");
    printf("Ex: '1.1.1'\n");
    scanf("%19s", codigo);
    int erro_igual = Conta_igual(codigo,*v_contas,n );
    int erro_pai = Conta_pai(codigo,*v_contas,n);
    int erro_letra = verificar(codigo);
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
        erro_igual = Conta_igual(codigo,*v_contas,n );
        erro_pai = Conta_pai(codigo,*v_contas,n);
        erro_letra = verificar(codigo);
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
    int erro_tipo = verificar_tipo(tipo);
    while(erro_tipo != 0){
        printf("Tipo Invalido tente novamente com uma das opcoes acima:\n");
        fgets(tipo,20,stdin);
        tipo[strcspn(tipo,"\n")] = '\0';
        erro_tipo = verificar_tipo(tipo);
    }
    printf("------------- Conta Cadastrada com sucesso ---------\n");
    printf(" \n");
    printf(" \n");
    printf(" \n");
    printf(" \n");

    strcpy((*v_contas)[n].codigo,codigo);
    strcpy((*v_contas)[n].nome,nome);
    strcpy((*v_contas)[n].tipo,tipo);
    (*v_contas)[n].saldo = 0;
    (*num_de_contas)++;
}

void Listar_contas(Conta v_contas[],int num){
    qsort(v_contas,num,sizeof(Conta),ordenar);
    for(int i = 0;i<num;i++){
        printf("%s %s %s\n",v_contas[i].tipo,v_contas[i].codigo,v_contas[i].nome);
    }
}