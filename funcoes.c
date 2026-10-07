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
    long long valor_centavos; 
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
int Conta_tem_filhos(char codigo[], const Conta v_contas[], int qnt_contas){
    int tamanho = strlen(codigo);
    for (int i = 0; i < qnt_contas; i++){
        if (strlen(v_contas[i].codigo) > (size_t)tamanho && 
        strncmp(codigo, v_contas[i].codigo, tamanho) == 0 && 
        v_contas[i].codigo[tamanho] == '.'){
            return 1;
        }
    }
    return 0;
}

int converter_valor_centavos(const char *texto, long long *resultado)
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

    if (texto[i] == '.' || texto[i] == ','  ) {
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
long long ler_valor_centavos(void)
{
    char texto[100];
    long long centavos;

    while (1){
        printf("Digite o valor (use ponto nos centavos): ");
        
        if (scanf("%99s", texto) != 1)
            return 0;

        if (converter_valor_centavos(texto, &centavos) && centavos > 0){
            return centavos;
        }

        printf("Valor invalido. Digite um valor positivo.\n");
    }
}
int atualizar_saldo(Conta *conta, long long valor_centavos, int origem, char tipo_lancamento[8])
{
    int aumentar;

    if (conta == NULL || tipo_lancamento == NULL ||
        valor_centavos <= 0)
    {
        return 0;
    }

   if (origem == 1){
        aumentar = 0;  
    }
    else{
        aumentar = 1;  
    }

    if (strcmp(conta->tipo, "Ativo") == 0 ||
        strcmp(conta->tipo, "Despesa") == 0)
    {
        strcpy(tipo_lancamento, aumentar ? "Debito" : "Credito");
    }
    else if (strcmp(conta->tipo, "Passivo") == 0 ||
             strcmp(conta->tipo, "Receita") == 0 ||
             strcmp(conta->tipo, "Patrimonio liquido") == 0)
    {
        strcpy(tipo_lancamento, aumentar ? "Credito" : "Debito");
    }
    else
    {
        return 0;
    }

    long long total = (long long)conta->saldo_inteiro * 100
                      + conta->saldo_centavos;

    if (aumentar)
    {
        total += valor_centavos;
    }
    else
    {
        total -= valor_centavos;
    }

    conta->saldo_inteiro = (int)(total / 100);
    conta->saldo_centavos = total % 100;

    return 1;
}
void imprimir_dinheiro(long long valor_centavos)
{
    if (valor_centavos < 0) {
        printf("-");
        valor_centavos = -valor_centavos;
    }
    printf("%lld,%02lld\n",
           valor_centavos / 100,
           valor_centavos % 100);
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
    char conta_origem[20];
    char conta_destino[20];
    int pos_origem;
    int pos_destino;
    long long valor_centavos;
    long long total_debito = 0;
    long long total_credito = 0;
    int continuar = 1;

    *cofre_lancamentos=gerencia_memoria(lanc_capacidade,qnt_lancamentos,*cofre_lancamentos,sizeof(*lancamento));
    
    printf("----------- Novo Lancamento -----------\n");
    printf("Digite a Data (DD/MM/AAAA):\n");  //Pegando A Data 
    scanf("%10s", lancamento->data);

    printf("Digite a Descricao: "); //Pegando a Descrição
    scanf(" %99[^\n]", lancamento->descricao);    

    while(continuar){
        Partida nova_partida;
        
        printf("\n----------- NOVA PARTIDA -----------\n");
        
        printf("Digite o codigo da conta de origem ou 0 para cancelar:");
        scanf("%19s", conta_origem);
        if (strcmp(conta_origem, "0") == 0) {
                    printf("Lancamento cancelado.\n");
                    return;
        }

        pos_origem = Encontrar_Conta(conta_origem, v_contas, qnt_contas);

        while (pos_origem == -1 ||
                Conta_tem_filhos(conta_origem, v_contas, qnt_contas)) {

                if (pos_origem == -1) {
                    printf("Conta de origem inexistente.\n");
                } else {
                    printf("A conta de origem possui contas filhas.\n");
                }

                printf("Digite outro codigo de origem ou 0 para cancelar: ");
                scanf("%19s", conta_origem);

                if (strcmp(conta_origem, "0") == 0) {
                    printf("Lancamento cancelado.\n");
                    return;
                }

                pos_origem = Encontrar_Conta(conta_origem,v_contas,qnt_contas);
            }
        printf("Digite o codigo da conta de destino: ");
        scanf("%19s", conta_destino);

        pos_destino = Encontrar_Conta(
            conta_destino,
            v_contas,
            qnt_contas
        );

        while (pos_destino == -1 ||
            Conta_tem_filhos(conta_destino, v_contas, qnt_contas) ||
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
                printf("Lancamento cancelado.\n");
                return;
            }

            pos_destino = Encontrar_Conta(
                conta_destino,
                v_contas,
                qnt_contas
            );
        }

        printf("\nDigite o valor: ");
        valor_centavos = ler_valor_centavos();
        
        while(valor_centavos <= 0){   /*Verifica o Valor */
            printf("Valor invalido, o valor deve ser maior que zero\n");
            printf("Digite Novamente:");
            valor_centavos = ler_valor_centavos();
        }
        int indice = lancamento->quantidade_partidas;
        Partida *novo = realloc( lancamento->partidas, (indice + 2) * sizeof(Partida) );
        
        if (novo == NULL)
        {
            printf("Erro ao reservar memoria para as partidas.\n");
            goto cancelar;
        }

        lancamento->partidas = novo;

        /* Preparar a partida da origem */
        strcpy(lancamento->partidas[indice].codigo_conta, conta_origem);
        lancamento->partidas[indice].valor_centavos = valor_centavos;

        /* Preparar a partida do destino */
        strcpy(lancamento->partidas[indice + 1].codigo_conta, conta_destino);
        lancamento->partidas[indice + 1].valor_centavos = valor_centavos;

        lancamento->quantidade_partidas += 2;

    Conta origem_antiga = v_contas[pos_origem];
    Conta destino_antiga = v_contas[pos_destino];

    if (!atualizar_saldo(
            &v_contas[pos_origem],
            valor_centavos,
            1,
            lancamento->partidas[0].tipo))
    {
        printf("Erro ao atualizar a conta de origem.\n");
        goto cancelar;
    }

    if (!atualizar_saldo(
            &v_contas[pos_destino],
            valor_centavos,
            0,
            lancamento->partidas[1].tipo))
    {
        v_contas[pos_origem] = origem_antiga;
        v_contas[pos_destino] = destino_antiga;

        printf("Erro ao atualizar a conta de destino.\n");
        goto cancelar;
    }

    printf("\nDeseja adicionar outra partida?\n");  //Pergunta se quer outro lançamento(Precisa de 2 no minimo)
    printf("1 - Sim\n");
    printf("0 - Nao\n");
    scanf("%d", &continuar);
    }   
   
    printf("\n========== RESUMO DO LANCAMENTO ==========\n");

    printf("Data: %s\n", lancamento->data);
    printf("Descricao: %s\n", lancamento->descricao);

    for (int i = 0; i < lancamento->quantidade_partidas; i++)
    {
        int posicao = Encontrar_Conta(
            lancamento->partidas[i].codigo_conta,
            v_contas,
            qnt_contas
        );

        printf("\nConta: %s - %s\n",
               lancamento->partidas[i].codigo_conta,
               v_contas[posicao].nome);

        printf("Tipo: %s\n",
               lancamento->partidas[i].tipo);
        if (strcmp(lancamento->partidas[i].tipo, "Debito") == 0)
        {
            total_debito += lancamento->partidas[i].valor_centavos;
        }
        else if (strcmp(lancamento->partidas[i].tipo, "Credito") == 0)
        {
            total_credito += lancamento->partidas[i].valor_centavos;
        }   
        printf("Valor: ");
        imprimir_dinheiro(lancamento->partidas[i].valor_centavos);
        printf("\n");
    }

    printf("\n");
    printf("\nLancamento realizado com sucesso!\n");

    // Guardar o lancamento 
    (*cofre_lancamentos)[*qnt_lancamentos] = *lancamento;
    (*qnt_lancamentos)++;

    return;

    cancelar:
        printf("\nLancamento cancelado.\n");

        free(lancamento->partidas);
        lancamento->partidas = NULL;
        lancamento->quantidade_partidas = 0;    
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
            printf("  %s | %s | Valor: R$", l->partidas[j].codigo_conta, l->partidas[j].tipo);  
            imprimir_dinheiro(l->partidas[j].valor_centavos);      
        }  
    }
}