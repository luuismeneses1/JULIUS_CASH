#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>



/*Structs para criar contas*/

//----------------------------------------------------------------------------
typedef struct {
    int saldo_inteiro;
    long long saldo_centavos;
    char nome[50];
    char codigo[20];
    char tipo[20];
} Conta;

// --------------------------------------------------------------------------
typedef struct{
    int valor; 
    char codigo_conta[20];
    char tipo[8];
}Partida;

// -----------------------------------------------------------------------------
typedef struct {
    int quantidade_partidas;
    Partida *partidas; 
    char descricao[100];
    char data[11];

} Lancamento;
// ------------------------------------------------------------------------------



/*Funções auxiliares*/


// gerencia a memoria

void *gerencia_memoria(int *capacidade, int*qnt,void * endereco_antigo,size_t tipo){
    
    void *enderecotemp;


    if(*capacidade == *qnt){
        //dobrar a capacidade
        *capacidade*=2;
        enderecotemp=realloc(endereco_antigo,*capacidade*tipo);

        if(enderecotemp==NULL){
        printf("Problemas no gerencimanento de memoria");
        return endereco_antigo;
        }
        return enderecotemp;

    }

    return endereco_antigo;

}

int Conta_igual(char codigo[],const Conta v[],int n){
    for(int i = 0;i<n ; i++){
    if(strcmp(codigo,v[i].codigo) == 0 )
        return 1 ;
    } 
    return 0 ;
}


int Conta_pai(char codigo[],const Conta v_conta[],int n){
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
        if(Conta_igual(copia_cod,v_conta,n) == 1 ){
            return 0;
        }
    return 1;
}

void atualizar_saldo(Conta *conta, double valor){   
    /* a função separa o valor recebido em parte real e parte centavos e atualizada sua respectiva parte e so precisa juntar na hora de printar*/
    long long reais = (long long)valor;
    long long centavos = (long long)((valor - reais) * 100 + 0.5);

        conta->saldo_inteiro += reais;
        conta->saldo_centavos += centavos;

    conta->saldo_inteiro += conta->saldo_centavos / 100;
    conta->saldo_centavos %= 100;
}

int Encontrar_Conta(char codigo[], Conta v_contas[], int qnt_contas){
    for (int i = 0; i < qnt_contas; i++){
        if(strcmp(codigo, v_contas[i].codigo) == 0){
            return i;
        }
    }
    return -1;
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

void corrigir_saldo (Conta *v_contas,int num_contas,int posicao,char *cod_conta,long long *saldo_real,long long *saldo_centavos){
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


/*Funções Principais*/


void Cadastrar_conta(Conta **v_contas,int *num_de_contas,int *capacidade){
    char codigo[20];
    char nome[50];
    char tipo[20];
    int n = *num_de_contas;
    double saldo = 0.0;

         // verificacao de memoria  

    *v_contas = gerencia_memoria(capacidade,num_de_contas,*v_contas,sizeof(Conta));
    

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




void Listar_contas(Conta v_contas[],int num){
    qsort(v_contas,num,sizeof(Conta),ordenar);
    for(int i = 0;i<num;i++){
        printf("%s %s %s\n",v_contas[i].tipo,v_contas[i].codigo,v_contas[i].nome);
    }
}


// adicionei novos paramentros pra sua funcao . ass; camilla, um pra controlar a quantidade de lancamentos e outro pra armazenar os lancamentos

void Fazer_lancamento(Conta v_contas[], int qnt_contas, Lancamento *lancamento,int *qnt_lancamentos,int *lanc_capacidade,Lancamento **cofre_lancamentos){
    int total_debito = 0;
    int total_credito = 0;
    int continuar = 1;

// verificacao de memoria para armazenar os lancamentos

    *cofre_lancamentos=gerencia_memoria(lanc_capacidade,qnt_lancamentos,*cofre_lancamentos,sizeof(*lancamento));


    printf("----------- Novo Lancamento -----------\n");
    printf("Digite a Data (DD/MM/AAAA):\n");  /*Pegando A Data*/
    scanf("%10s", lancamento->data);

    printf("Digite a Descricao: "); /*Pegando a Descrição*/
    scanf(" %99[^\n]", lancamento->descricao);

    lancamento->partidas = NULL;  /*Inicializa o Vetor Partidas zerado*/
    lancamento->quantidade_partidas = 0;

    while(continuar){
        Partida nova_partida;

        printf("\n----------- NOVA PARTIDA -----------\n");
        printf("Digite o codigo da conta:");
        scanf("%19s", nova_partida.codigo_conta);
        
        while (Conta_igual(nova_partida.codigo_conta, v_contas, qnt_contas) == 0){  /*Procura a Conta*/
           printf("Conta inexistente:");
           printf("Digite Novamente o Codigo da Conta ou 0 Para sair:");
           scanf("%19s", nova_partida.codigo_conta);
           if (strcmp(nova_partida.codigo_conta, "0") == 0){    /*Cancela o lançamento */
            printf("Lancamento cancelado.\n");
            return;
           }
        }
        printf("Digite o tipo (Credito/Debito):"); /*Pega o Tipo */
        scanf("%7s", nova_partida.tipo);
        
        while(strcmp(nova_partida.tipo, "Credito") != 0 && strcmp(nova_partida.tipo, "Debito") != 0){  /*Verifica o Tipo*/
            printf("Tipo invalido!\n");
            printf("Digite debito ou credito: ");
            scanf("%7s", nova_partida.tipo);
        }
        printf("Digite Valor: ");
        scanf("%d", &nova_partida.valor); /*Pega o Valor*/
        
        while(nova_partida.valor <= 0){   /*Verifica o Valor */
            printf("Valor invalido, o valor deve ser maior que zero\n");
            printf("Digite Novamente:");
            scanf("%d", &nova_partida.valor);
        }
        
        Partida *novo = realloc(lancamento->partidas,(lancamento->quantidade_partidas + 1) *sizeof(Partida));  /*Aumenta os Vetores de Partidas */
        
        if(novo == NULL){   /*Verifica */
            printf("Erro de memoria\n");
            free(lancamento->partidas);
            lancamento->partidas = NULL;
            return;
        }

        lancamento->partidas = novo;
        lancamento->partidas[lancamento->quantidade_partidas] = nova_partida;
        lancamento->quantidade_partidas++;

        if(strcmp(nova_partida.tipo, "Debito") == 0){  /*Atualiza os Totais  */
            total_debito += nova_partida.valor;
        }
        else
        {
            total_credito += nova_partida.valor;
        }
        printf("\nTotal de Debitos: %d\n", total_debito); 
        printf("Total de Credito: %d\n", total_credito);
        printf("\nDeseja adicionar outra partida?\n");  /*Pergunta se quer outro lançamento(Precisa de 2 no minimo)*/
        printf("1 - Sim\n");
        printf("0 - Nao\n");
        scanf("%d", &continuar);
    }
    
    if(lancamento->quantidade_partidas < 2)  /*Verifica se teve duas partidas Pelo menos*/
    {
        printf("\nUm lancamento precisa ter pelo menos duas partidas.\n");
        free(lancamento->partidas);
        lancamento->partidas = NULL;
        lancamento->quantidade_partidas = 0;

        return;
    }

    if (total_debito != total_credito)  /*Verifica Se não é igual */
    {
        printf("\n========================================\n");
        printf("LANCAMENTO INVALIDO!\n");
        printf("Debitos:  %d\n", total_debito);
        printf("Creditos: %d\n", total_credito);
        printf("Os valores precisam ser iguais.\n");
        printf("========================================\n");

        free(lancamento->partidas);
        lancamento->partidas = NULL;
        lancamento->quantidade_partidas = 0;

        return;
    }
    for (int i = 0; i < lancamento->quantidade_partidas; i++){  /*Atualiza o Saldo, como? Faz um for onde percorre todas as partidas do lançamento. */
        int posicao = Encontrar_Conta( lancamento->partidas[i].codigo_conta,  v_contas,  qnt_contas ); /*Encontra a conta e passa a posiçao, como? lancamento que aponta para lancamento, dentro dele partidas e dentro de partidas ele acha o codigo_conta.  */
        if (posicao != -1){ 
            atualizar_saldo( &v_contas[posicao], lancamento->partidas[i].valor);/*Aqui atualiza o saldo, dependendo do tipo da conta */

           /*/ printf("Conta: %s | Saldo: %lf\n", v_contas[posicao].nome, v_contas[posicao].saldo);Print temporario só para eu confirma,  fala tudo e como é dentro de um for fala tudo de cada conta */
        }
    }

    printf("\nLancamento realizado com sucesso!\n");
    // o local onde vou guardar as lancamentos, o indice e o lancamento
    // sempre lembrar de desempacotar
    (*cofre_lancamentos)[*qnt_lancamentos]=*lancamento;
    // O cofre agora e dono das partidas Zero o ponteiro daqui pro free do main
    lancamento->partidas = NULL;  
    // pra atualizar o contador da main
    (*qnt_lancamentos)++;

}



// contas,quantidade de contas,o numero da conta que a gente vai verificar
void Consultar_saldo(Conta* v_contas,const int num_de_contas){

    char parar[2]="0";
    char cod_conta[20];
    const int nao_existe= -1 ;


    printf("Digite o numero da conta\n");
    scanf("%19s",cod_conta);

    // Encontrar_Conta ja é uma funcao auxiliar la encima, e retorna o indice
    int indcont = Encontrar_Conta(cod_conta,v_contas,num_de_contas);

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
        indcont = Encontrar_Conta(cod_conta,v_contas,num_de_contas);

    }
    /*variaveis locais que vão receber o valor da conta pra não precisar alterar o saldo original da conta*/
    long long total_inteiro = 0;
    long long total_centavos = 0;
    corrigir_saldo(v_contas,num_de_contas,indcont,cod_conta,&total_inteiro,&total_centavos);
    printf("------------------------------------------------------------------");
    printf("Saldo Total : %lld,%02lld\n",total_inteiro,total_centavos);

}
// so falto fazer o for, depois eu faço pq to atrasada

void Listar_lancamentos(int *qnt_lancamentos, Lancamento **cofre_lancamentos){

    if(*qnt_lancamentos == 0){
        printf("Nenhum lancamento registrado.\n");
        return;
    }

    printf("-------------- LISTANDO LANCAMENTOS -----------\n");

    for(int i = 0; i < *qnt_lancamentos; i++){
        // é so um apelido pra eu nao reescreever a bomba de baixo
        Lancamento *l = &(*cofre_lancamentos)[i];

        printf("------ Lancamento %d ------\n", i + 1);

        printf("Data: %s\n", l->data);
        printf("Descricao: %s\n", l->descricao);

        // o for das partidas
        for(int j = 0; j < l->quantidade_partidas; j++){
            printf("  %s | %s | %d\n", l->partidas[j].codigo_conta, l->partidas[j].tipo, l->partidas[j].valor);
        }
    }
}