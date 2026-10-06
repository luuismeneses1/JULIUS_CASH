# Decisões de estrutura de dados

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