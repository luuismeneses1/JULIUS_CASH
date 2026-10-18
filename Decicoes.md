# Decisões de estrutura de dados

## Fase1

## Struct da conta e vetor dinâmico

Cada conta é uma *struct* com tudo o que a conta precisa guardar (código, nome, tipo e saldo). As contas ficam em um *vetor dinâmico de structs*, em que cada posição é uma conta.

O vetor começa com capacidade 20. Quando chega no limite, usamos *realloc* para aumentar a capacidade e continuar cadastrando.

## Cadastro de conta

Na hora de cadastrar, o programa segue esta ordem:

1. Verifica se o código já existe (`Conta_igual`).
2. Verifica se o código pai existe (`Conta_pai`). Por exemplo, a conta `1.2` só pode ser criada se a conta `1` já existir.
3. Pede e valida o tipo da conta (Ativo, Passivo, Receita, Despesa ou Patrimônio líquido).
4. Pede o saldo inicial e guarda tudo na struct.

## Listagem

A listagem percorre o vetor inteiro, conta por conta, e mostra o tipo, o código e o nome.

## Precisão do saldo

O saldo foi separado em dois campos: *saldo_inteiro* e *saldo_centavos*, ambos em *long long*. Só juntamos os dois na hora de imprimir.

Fizemos assim porque *double* não representa todos os valores decimais com exatidão (o problema vem da conversão para binário), o que gera pequenos erros nos centavos.

## Saldo das contas intermediárias

Para calcular o saldo de uma conta que tem filhas, a função *corrigir_saldo* faz o seguinte:

1. Cria variáveis temporárias que começam com o saldo da própria conta, para não alterar o saldo original.
2. Percorre o vetor inteiro procurando contas cujo código começa com o código da conta consultada.
3. Como não existem contas duplicadas, qualquer outra conta que comece com esse código é uma conta filha. Soma o saldo dela nas variáveis temporárias.
4. Ajusta os centavos que passarem de 100 para o campo de inteiros.

Se a conta não tiver filhas, o resultado é só o saldo dela mesma.

## Consulta de saldo

A função *conta_consultar_saldo()* é responsável por exibir o saldo total de uma conta, somando também o saldo de todas as suas subcontas.

1. Solicita o código da conta e verifica se ela existe com *conta_encontrar()*. Se não existir, avisa e pede outro código (ou 0 para voltar ao menu).
2. Começa o saldo com o valor da própria conta, usando variáveis locais, sem alterar o saldo armazenado.
3. Percorre todas as contas e soma o saldo das descendentes, em qualquer profundidade (ex.: 1.1 soma 1.1.1, 1.1.1.1, ...).
4. Considera uma conta descendente quando o código começa igual ao do pai (strncmp) e o caractere logo depois do código do pai é um ponto. Isso evita que 1.10 ou 10 sejam tratadas como filhas de 1.1 ou 1.
5. Reais e centavos são guardados separados, em inteiros, evitando erro de arredondamento. Ao final, os centavos acima de 99 são convertidos em reais (/ 100 e % 100).
6. Exibe o saldo total no formato reais,centavos (ex.: 140,00).

## Registro de lançamentos e partidas

A função *lancamentos_criar()* é responsável por registrar os lançamentos contábeis, armazenando a data, a descrição e as partidas correspondentes.

1. Solicita a data e a descrição do lançamento.
2. Pede os códigos das contas de origem e destino, verificando se existem e se não possuem contas filhas.
3. Solicita o valor e converte para centavos, evitando erros de precisão monetária.
4. Registra duas partidas por operação: Débito, para a conta de origem (saída), e Crédito, para a conta de destino (recebimento).
5. Permite adicionar novos pares de partidas ao mesmo lançamento, utilizando *realloc()* para aumentar o vetor dinamicamente.
6. Verifica se os totais de  débito e crédito são iguais.
7. Guarda o histórico de lançamentos.

Contas que possuem filhos, não podem realizar lançamentos.

## Listagem de lançamentos

A função *lancamentos_listar()* é responsável por exibir o histórico de lançamentos registrados, com suas partidas.

1. Se não há lançamentos, informa "Nenhum lancamento registrado." e encerra.
2. Percorre o cofre de lançamentos na ordem em que foram registrados.
3. Para cada lançamento, exibe o número, a data e a descrição.
4. Para cada partida do lançamento, exibe o código da conta, o tipo (Debito ou Credito) e o valor.
5. Apenas lê os dados; não altera lançamentos nem saldos.

## Modularização


O código foi dividido em módulos, cada um com uma responsabilidade:
1. auxiliares: função genérica de realocação de memória, sem depender de
  nenhuma struct do projeto.
2. menu: impressão do menu e leitura da opção escolhida.
3. conta: a struct Conta e as funções que a usam ou alteram (cadastro,
  listagem, saldo, leitura e impressão de valores monetários).
4. partidas: apenas um *.h* com a struct Partida (não há funções só dela).
5. lancamentos: a struct Lancamento e as funções que a usam ou alteram.
6. main: controla o laço do programa e chama os demais módulos.

Funções usadas só dentro de um módulo são static e não aparecem no .h.
Todos os .h usam include guards, e o Makefile lista as dependências de
cada .o, recompilando só o que mudou.


As dependências formam um grafo sem ciclos: auxiliares e partidas não
dependem de ninguém; conta depende de auxiliares; lancamentos depende de
conta, partidas e auxiliares; main depende de menu, conta e lancamentos.
A realocação ficou em um módulo próprio, porque, se ela morasse em
conta, o módulo de lançamentos ficaria dependente de conta também para
uma tarefa que nada tem a ver com contas. Esse critério (genérica e sem
tipos do projeto) evita dependência circular.
Comparada a manter o código em poucos arquivos, a divisão reduz o
acoplamento: cada arquivo tem um motivo para mudar, e as fases seguintes
podem alterar um módulo sem reescrever os outros. Separar o menu
permite trocar a interface sem tocar nas regras de negócio.

A modularização não altera o custo de execução das operações. O ganho
está na compilação: com as dependências do Makefile, editar um *.c*
recompila apenas os módulos afetados.

## Fase 2

## Lançamentos ordenados por data

**Lista encadeada no lugar do vetor.** Antes os lançamentos ficavam num vetor, mas pra ordenar por data isso não compensa: pra encaixar um lançamento antigo, eu teria que empurrar todos os que vêm depois uma posição pra frente (com 10 lançamentos, mexer nos 10). Na lista encadeada eu só encaixo a célula nova e troco **dois ponteiros**. Por exemplo, pra entrar um lançamento entre o 2 e o 3: o novo passa a apontar pro 3, e o 2 passa a apontar pro novo. Ninguém é copiado nem muda de lugar. (Pra achar a posição a função ainda percorre a lista, o ganho é não ter que deslocar nada.)

**Data em três inteiros + *data_total*.** Antes a data era texto (*char*), agora são três inteiros (dia, mês e ano) e um *data_total* = ano × 10000 + mês × 100 + dia (15/12/2026 vira 20261215). Assim, comparar datas vira comparar dois números, que achei bem mais simples do que fazer uma função de ordenação.

**Listar lançamentos.** Mudou pouco: como não é mais vetor, ele anda pela lista de célula em célula até chegar no *NULL*.

**Delay no menu.** Coloquei uma função de delay no fim de cada volta do menu, pra dar tempo de ler o resultado antes do menu voltar.

**Módulo de saída.** Criei o *saida.h* e o *saida.c*, com uma função só (*saida_liberacao*), chamada ao sair do programa. Ela libera o vetor de contas e, pra cada lançamento, as partidas e a célula. Deixei num módulo separado porque achei que fica mais organizado.