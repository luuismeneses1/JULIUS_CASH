#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "conta.h"
#include "lancamentos.h"
#include "partidas.h"
#include "auxiliares.h"



static int balancete_ler_data(const char *mensagem){
    int dia, mes, ano;
    while(1){
        printf("%s", mensagem);
        int lidos = scanf("%d/%d/%d", &dia, &mes, &ano);
        if(lidos == 3 && auxiliares_verificar_data(dia, mes, ano)){
            return dia + (mes * 100) + (ano * 10000);
        }
        printf("Data invalida, tente novamente.\n");
        // limpa o resto da linha digitada, senao o scanf trava no mesmo lixo
        int c;
        while((c = getchar()) != '\n' && c != EOF);
    }
}
void relatorio_contas_balancete(FILE *saida,Conta_geral *conta_geral,Lancamento *sentinela){
    // se pra exportar ou nao
    int csv=(saida!=stdout);
    // se for é pra imprimir
    int data_inicio_total, data_final_total;
    data_inicio_total = balancete_ler_data("De (dd/mm/aaaa): ");
    do{
        data_final_total = balancete_ler_data("Ate (dd/mm/aaaa): ");
        if(data_final_total < data_inicio_total){
            printf("A data final vem antes da inicial.\n");
        }
    } while(data_final_total < data_inicio_total);

    long long *credito = calloc(Conta_quantidade(conta_geral),sizeof(long long));
    if(credito == NULL){
        printf("Erro de memoria");
        return;
    }
    long long *debito = calloc(Conta_quantidade(conta_geral),sizeof(long long));
    if(debito == NULL){
        free(credito);
        printf("Erro de memoira");
        return;
    }
    Lancamento *p = sentinela->prox;
    while(p != sentinela){
        if(p->data_total > data_final_total){
            break;
        }
        if(p->data_total < data_inicio_total){
            p = p->prox;
            continue;
        }
        for(int i = 0;i < p->quantidade_partidas;i++){
            int indice_conta = conta_encontrar(p->partidas[i].codigo_conta,conta_geral);
            if(indice_conta == -1){
                continue;
            }
            if(strcmp(p->partidas[i].tipo,"Credito") != 0){
                credito[indice_conta] += p->partidas[i].valor_centavos;
            }
            else{
                debito[indice_conta] += p->partidas[i].valor_centavos;
            }
        }
        p = p->prox;
    }
        int quantidade = Conta_quantidade(conta_geral);
    long long total_debito = 0, total_credito = 0;
//  aqui que começa a escrita
    

    if(csv){
        fprintf(saida, "CODIGO;NOME;DEBITO;CREDITO\n");
    }
    else{
    fprintf(saida,"\n%-10s %-25s %15s %15s\n", "CODIGO", "NOME", "DEBITO", "CREDITO");
    printf("------------------------------------------------------------------\n");}

    for(int i = 0; i < quantidade; i++){
        const char *codigo = conta_codigo_indice(conta_geral, i);
        const char *nome = conta_nome_indice(conta_geral, i);

        if(csv){
            fprintf(saida, "%s;%s;%lld,%02lld;%lld,%02lld\n",
                    codigo, nome,
                    debito[i] / 100, debito[i] % 100,
                    credito[i] / 100, credito[i] % 100);
        }
        else
       { fprintf(saida,"%-10s %-25s %12lld,%02lld %12lld,%02lld\n",
               codigo, nome,
               debito[i] / 100, debito[i] % 100,
               credito[i] / 100, credito[i] % 100);
}
        total_debito += debito[i];
        total_credito += credito[i];
    }
    // se nao ia ficar aparecendo no terminal exportando
    if(!csv){
    printf("------------------------------------------------------------------\n");}

    if(csv){ fprintf(saida, "TOTAL;;%lld,%02lld;%lld,%02lld\n",
            total_debito / 100, total_debito % 100,
            total_credito / 100, total_credito % 100);
    }

    else
    {fprintf(saida,"%-36s %12lld,%02lld %12lld,%02lld\n", "TOTAL",
           total_debito / 100, total_debito % 100,
           total_credito / 100, total_credito % 100);

    if(total_debito == total_credito){
        printf("Os totais fecham.\n");
    } else {
        printf("ATENCAO: os totais NAO fecham (diferenca de %lld centavos).\n",
               total_debito - total_credito);}
    }

    free(debito);
    free(credito);
}
