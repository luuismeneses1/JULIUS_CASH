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


**Lista duplamente encadeada no lugar do vetor.** Antes os lançamentos ficavam num vetor, mas pra ordenar por data isso não compensa: pra encaixar um lançamento antigo, eu teria que empurrar todos os que vêm depois uma posição pra frente (com 10 lançamentos, mexer nos 10). Na lista duplamente encadeada eu só encaixo a célula nova e ajusto os ponteiros de ligação (o anterior e o próximo de cada vizinho). Por exemplo, pra entrar um lançamento entre o 2 e o 3: o novo passa a apontar pro 3 como próximo e pro 2 como anterior, o 2 passa a apontar pro novo como próximo, e o 3 passa a apontar pro novo como anterior. Ninguém é copiado nem muda de lugar, e a lista continua ordenada por data. (Pra achar a posição a função ainda percorre a lista, o ganho é não ter que deslocar nada.)

**Data em três inteiros + data_total.** Antes a data era texto (char), agora são três inteiros (dia, mês e ano) e um *data_total* = ano × 10000 + mês × 100 + dia (15/12/2026 vira 20261215). Assim, comparar datas vira comparar dois números, que achei bem mais simples do que fazer uma função de ordenação.

**Listar lançamentos.** Mudou pouco: como não é mais vetor, ele anda pela lista de célula em célula até chegar no NULL.

**Delay no menu.** Coloquei uma função de delay no fim de cada volta do menu, pra dar tempo de ler o resultado antes do menu voltar.

**Módulo de saída.** Criei o `saida.h` e o `saida.c`, com uma função só (`saida_liberacao`), chamada ao sair do programa. Ela libera o vetor de contas e, pra cada lançamento, as partidas e a célula. Deixei num módulo separado porque achei que fica mais organizado.

**TAD opaco.** Organizei o projeto no formato de TAD opaco: as *structs* foram para dentro dos arquivos *.c*, e no *.h* ficam apenas as declarações. Quem usa o módulo por fora acessa tudo só por funções, sem enxergar os campos. Uma das principais alterações foi criar uma struct de conta geral, que reúne a struct de contas, a quantidade de contas e o vetor de contas. Tudo isso fica definido dentro do *.c*, e o *.h* só expõe o tipo de forma opaca, para uso externo através das funções.

## Modularização
 
Desde a Fase 1 o projeto passou de 6 para 10 módulos, cada um com uma responsabilidade:
 
1. auxiliares: realocação de memória, pausa (*delay*), ano bissexto e validação de data. Continua sem depender de nenhuma struct do projeto.
2. menu: impressão do menu principal e leitura da opção escolhida.
3. partidas: apenas um `.h`, com a struct `Partida` (não há funções só dela).
4. conta: o TAD opaco `Conta_geral`, com as contas, os saldos, o cadastro, a listagem e a consulta de saldo.
5. lancamentos: a struct `Lancamento`, a lista dupla circular com sentinela, a criação, a listagem e a aplicação e a reversão dos saldos.
6. historico: o TAD opaco `Historico`, com as pilhas de desfazer e refazer.
7. extrato: o menu e a consulta do extrato.
8. menu_lancamentos: o submenu de lançamento (fazer, desfazer, refazer e voltar).
9. saida: a liberação de toda a memória ao sair do programa.
10. main: controla o laço do programa e chama os demais módulos.
As dependências foram levantadas pelos `#include` de cada `.c` (com `gcc -MM`):
 
- auxiliares, menu e partidas não dependem de nenhum módulo.
- conta depende de auxiliares.
- lancamentos depende de auxiliares, conta e partidas.
- historico depende de conta, lancamentos e partidas.
- extrato depende de auxiliares, conta, lancamentos e partidas.
- menu_lancamentos depende de conta, lancamentos, historico e partidas.
- saida depende de conta, lancamentos, historico e partidas.
- main depende dos demais módulos de interface e de dados.
Nenhum módulo de dados depende de um módulo de interface, e o grafo continua sem ciclos: o `historico` chama funções de `lancamentos` e de `conta`, mas `lancamentos` não conhece o `historico`.
 
**`lancamentos_criar` devolve o lançamento criado.** A função devolve o ponteiro do lançamento que ficou na lista, ou `NULL` se o usuário cancelou ou se faltou memória, e quem a chama registra o lançamento no histórico. A alternativa seria passar o histórico como parâmetro e registrar dentro da própria função. Testamos essa opção e ela compila, mas faz `lancamentos` e `historico` dependerem um do outro. Também obrigaria todo chamador a fornecer um histórico, e os lançamentos agendados (Fase 2) e a importação de CSV (Fase 3) também criam lançamentos, nem sempre com a intenção de poder desfazê-los.
 
**Submenu de lançamento em módulo próprio.** O submenu precisa conhecer o histórico para oferecer desfazer e refazer, e as regras de lançamento não devem depender dele. Por isso ele ficou no `menu_lancamentos`, seguindo a mesma ideia do menu principal e do extrato: a interface fica separada das regras de negócio.
 
**Saldos reaproveitados em vez de duplicados.** A atualização dos saldos saiu de dentro de `lancamentos_criar` e virou `lancamento_aplicar_saldos`, que aplica ou reverte os saldos de um lançamento. Ela é usada na criação, no desfazer e no refazer, então a regra de como o saldo muda existe em um só lugar. Também criamos `lancamentos_desligar`, que tira um lançamento da lista sem liberar a memória dele.
 
**TAD opaco.** `Conta_geral` e `Historico` são TADs opacos: a struct fica definida no `.c` e o `.h` só declara o tipo e as funções, então quem usa o módulo só enxerga o que as funções oferecem.
 
Funções usadas só dentro de um módulo continuam `static`, todos os `.h` têm guardas de inclusão, e o Makefile lista as dependências de cada `.o`. O projeto compila com `-Wall -Wextra -std=c11` sem avisos. A modularização não altera o custo de execução das operações; o ganho está na compilação, porque editar um `.c` recompila só os módulos que dependem dele.
 
## Desfazer e refazer
 
**Duas pilhas em lista encadeada.** O histórico é um TAD opaco com duas pilhas: a de desfazer e a de refazer. Cada pilha é uma lista encadeada simples. Cada nó guarda o ponteiro do lançamento e o ponteiro do nó de baixo, e o `Historico` guarda só o topo de cada pilha. O histórico não copia o lançamento: ele guarda o endereço do que está na lista de lançamentos.
 
Como funciona:
 
1. Registrar uma inclusão: cria um nó, empilha na pilha de desfazer e esvazia a pilha de refazer. O refazer só é esvaziado depois de conseguir alocar o nó novo, para não perder o que dava para refazer se a alocação falhar.
2. Desfazer: reverte os saldos do lançamento do topo, desliga o lançamento da lista e move o nó para a pilha de refazer.
3. Refazer: reaplica os saldos, reinsere o lançamento na lista (na posição certa pela data) e move o nó de volta para a pilha de desfazer.
Quem libera a memória:
 
- Lançamentos que estão na lista, inclusive os que também estão na pilha de desfazer: `lancamentos_liberar`.
- Lançamentos que estão na pilha de refazer, que já saíram da lista: o histórico, junto com as partidas deles.
- Os nós das duas pilhas: o histórico.
Ao sair, o programa libera o histórico, a lista e as contas, e testamos a saída com o AddressSanitizer, sem vazamento nem liberação dupla.
 
**Por que pilha.** O enunciado pede que as operações sejam desfeitas em ordem inversa, ou seja, a última operação é a primeira a ser desfeita. É exatamente o comportamento de uma pilha. Duas pilhas resolvem também o refazer: o que sai de uma entra na outra.
 
**Lista encadeada no lugar de vetor que dobra.** Nos dois casos empilhar e desempilhar são rápidos, mas o vetor só é O(1) no custo amortizado, porque de vez em quando copia tudo ao dobrar a capacidade. A lista não precisa controlar capacidade nem usar *realloc*, e se a alocação de um nó falhar, o que já estava empilhado não é afetado. O vetor gastaria menos memória por elemento, mas o histórico é pequeno, e a simplicidade e a segurança pesaram mais.
 
**Copiar o estado inteiro a cada operação foi descartado.** Custaria O(n + m) de tempo e de memória por operação, com n contas e m lançamentos, o que é inviável com milhares de lançamentos.
 
**Guardar o ponteiro do lançamento.** Se o histórico guardasse o código ou a data, precisaria procurar o lançamento na lista. Com o ponteiro, o nó é encontrado em O(1). Como a lista é dupla e tem sentinela, desligar um nó são duas atribuições, sem nenhum `if`.
 
**Ordem dos passos.** No desfazer, os saldos são revertidos antes de desligar o lançamento: se a reversão falhar, a lista e o histórico continuam como estavam. No refazer, os saldos são reaplicados antes de reinserir, pelo mesmo motivo.
 
**Buffer temporário na reversão.** A função que atualiza o saldo reescreve o tipo (Débito ou Crédito) que recebe. Se recebesse o tipo da própria partida, desfazer trocaria Débito por Crédito dentro do lançamento, e um refazer aplicaria o sentido contrário. Por isso `lancamento_aplicar_saldos` passa um buffer temporário.
 
**Custo das operações.** Considerando n contas, p partidas no lançamento, m lançamentos na lista, k lançamentos na pilha de refazer e h nós no histórico:
 
- Registrar uma inclusão: O(1) amortizado. Criar e empilhar o nó é O(1). Esvaziar a pilha de refazer custa O(k), mas cada lançamento só é liberado uma vez.
- Desfazer: O(p · n). Reverter os saldos faz uma busca linear da conta, O(n), para cada uma das p partidas. Desligar da lista e mover o nó são O(1).
- Refazer: O(p · n + m). Os saldos custam O(p · n), e reinserir em ordem percorre a lista até a posição, O(m) no pior caso.
- Desfazer ou refazer com a pilha vazia: O(1), só confere se o topo é nulo.
- Liberar o histórico: O(h). Libera cada nó, e na pilha de refazer também o lançamento e as partidas.
**Limitações.**
 
- Se a reversão dos saldos falhar no meio, os saldos das partidas já revertidas não são restaurados. Hoje as contas existem sempre que um lançamento é criado, então isso não ocorre na prática.
- Desfazer e refazer devolvem `0` para duas causas (pilha vazia ou falha nos saldos), e o menu mostra a mesma mensagem nos dois casos.
- Lançamentos de mesma data voltam à posição original depois de desfazer e refazer, porque a pilha desfaz na ordem inversa. Isso foi testado.


## Consulta ao extrato por conta

A consulta ao extrato foi criada em um módulo separado (`extrato.c`), para deixar essa parte do programa organizada e independente das funções de criação e gerenciamento dos lançamentos.

**Consulta por conta.** A função `extrato_consultar_conta()` pede ao usuário o código da conta que deseja consultar e percorre a lista de lançamentos, procurando aqueles que possuem alguma partida relacionada à conta informada.

Quando encontra um lançamento, o programa mostra sua data, descrição e todas as partidas envolvidas. Mesmo que o lançamento tenha outras contas além da pesquisada, todas são exibidas, pois fazem parte da mesma operação contábil.

**Navegação entre lançamentos.** Cada lançamento encontrado é exibido individualmente, como uma página do extrato. Para isso, foram criadas funções que procuram o próximo e o anterior lançamento que contenham a conta pesquisada. Assim, o usuário consegue navegar pelo histórico sem passar por lançamentos que não tenham relação com a conta consultada.

**Funções auxiliares.** As funções `lancamento_tem_conta()`, `proximo_lancamento_conta()` e `anterior_lancamento_conta()` foram criadas para verificar se uma conta está presente no lançamento e facilitar a navegação pelo extrato. Elas foram declaradas como `static` porque são utilizadas somente dentro de `extrato.c`. Já a função `Extrato()` fica disponível para os outros módulos, permitindo que o menu principal acesse essa funcionalidade.

## Estrutura Lancamento em lancamentos.h

**Estrutura pública em vez de TAD opaco.** A estrutura `Lancamento` foi definida diretamente em `lancamentos.h`, deixando seus campos acessíveis aos outros módulos do projeto.

Fizemos essa escolha principalmente porque o módulo `extrato.c` precisa acessar informações dos lançamentos, como data, descrição e partidas. Se a estrutura ficasse escondida dentro de `lancamentos.c`, seria necessário criar funções para consultar cada uma dessas informações.

Embora essa abordagem não siga completamente a ideia de um TAD opaco, consideramos que, neste projeto, deixar a estrutura pública facilitaria o desenvolvimento e a comunicação entre os módulos, evitando a criação de várias funções auxiliares apenas para acessar seus campos.

## Saldos hierárquicos com recursividade

**Soma pelas filhas diretas.** O saldo de uma conta é o dela mais o de todas as subcontas, em qualquer profundidade. Para isso, `conta_saldo_hierarquico` chama a si mesma para cada filha direta e soma o que volta. Quando a conta não tem filhas, ela devolve só o próprio saldo, e esse é o caso-base. Não chamamos as netas porque o saldo da 1.1.1 já está dentro do da 1.1, e a conta 1 contaria o mesmo valor duas vezes. Se o código não existir, devolve 0.

**Como saber quem é filha.** Mantivemos as contas no vetor e descobrimos a relação pelo código. A conta 1.1 é filha da 1 porque o código da 1 é o começo do dela, vem um ponto logo depois e não tem outro ponto no resto. Por isso a 10 não conta como filha da 1, e a 1.1.1 não conta como filha direta da 1. Guardar ponteiros para as filhas em cada conta deixaria a busca mais rápida, mas mudaria a struct que os outros módulos usam.

**Centavos em `long long`.** O saldo é somado em centavos, num `long long`, e não em `float`, porque decimais em ponto flutuante acumulam erro de arredondamento. A conta usa `100LL` para a multiplicação já ser feita em `long long`.

**Campo `saldo_inteiro` em `long long`.** O campo `saldo_inteiro` da struct `Conta` guarda a parte em reais do saldo e passou de `int` para `long long`. Com `int`, um saldo acima de 2.147.483.647 reais seria cortado sem aviso na conversão feita ao cadastrar uma conta e ao atualizar o saldo em um lançamento. Tiramos os dois `(int)` que faziam esse corte. Só `conta.c` usa o campo, então nenhum outro módulo precisou mudar.

**Impressão com recuo.** `imprimir_saldo_hierarquico` ordena o vetor por código e chama `imprimir_arvore`, que também é recursiva: imprime a conta e repete o processo para cada filha direta. A função recebe um parâmetro `nivel`, que diz a profundidade da conta na impressão. A conta pedida pelo usuário é o nível 0, as filhas dela são o nível 1, as netas são o nível 2, e assim por diante. A cada chamada recursiva o nível aumenta em um, e o recuo é de dois espaços por nível, então a 1 sai sem recuo, a 1.1 com 2 espaços e a 1.1.1 com 4. Cada linha mostra o saldo próprio da conta, e o *Total* no final vem de `conta_saldo_hierarquico`.

**Limites.** O `qsort` muda a ordem do vetor para o programa todo, como a listagem de contas já fazia. E `saldo_inteiro` continua `int`: só a soma e o retorno usam `long long`.

# Fase 3

## Persistência

Criamos um novo módulo, **`persistencia.c`** e **`persistencia.h`**, que salva e abre os arquivos do sistema. A gravação é feita com **`fwrite`** em um **arquivo binário**, que começa com o **número mágico** `Cash`, do nome do nosso projeto (Julius Cash), seguido da **versão**, que é a junção das nossas datas de aniversário.

Nas **contas**, salvamos primeiro a **quantidade de contas** e depois as **contas** em si, e só então a **capacidade**, que ao abrir passa a ser a nova quantidade de contas.

Nos **lançamentos**, salvamos um por um, campo a campo, percorrendo toda a lista. Cada lançamento segue esta ordem: **quantidade de partidas**, **dia**, **mês** e **ano** da data, depois as **partidas** e, por último, os **atributos**.

### Abertura e Carregamento (`persistencia_carregar_estado`, Contas e Lançamentos)

Na abertura do sistema (`persistencia_carregar_estado`, chamada na `main.c` e declarada em `persistencia.h`), abrimos o arquivo binário (`ARQ_FINAL`, `"julius_arq"`) em leitura e validamos com *fread* e *memcmp* o **número mágico** `"CASH"` e a **versão** `15061718` antes de ler os dados, verificando ao final com *fgetc* que não há bytes extras antes do `EOF`.

Nas *contas* (`conta_carregar_contas`, declarada em `conta.h` com `#include <stdio.h>` para manter o encapsulamento do TAD opaco `Conta_geral`), lemos a **quantidade de contas** e carregamos o vetor em uma estrutura temporária antes de atualizar a memória principal, ajustando a *capacidade* para comportar a nova quantidade de contas. Validamos contra truncamento, quantidades inválidas e ausência de terminador `'\0'` nos buffers de texto (`nome`, `codigo` e `tipo`).

Nos *lançamentos* (`lancamento_carregar`, declarada em `lancamentos.h`), lemos a **quantidade de lançamentos** e reconstruímos a lista em uma sentinela temporária na mesma ordem da gravação: **quantidade de partidas**, **dia**, **mês** e **ano** da data, depois as **partidas**, a **descrição** e, por último, os **atributos**. Validamos truncamento, quantidades, data via `auxiliares_verificar_data`, presença de `'\0'` dentro dos 100 bytes da descrição e bits inválidos nos atributos (`(no->atributos & ~mascara_validas) != 0u`), recalculamos `data_total` e reinserimos ordenadamente apenas após validar tudo; se houver qualquer falha ou corrupção, liberamos a memória temporária e abortamos o carregamento sem travar o programa.

## Importação de extrato CSV

A importação fica no módulo **`leitor.c`** e **`leitor.h`**. Ele lê um **arquivo CSV** no formato **`data;descricao;valor`** e transforma cada linha em um lançamento. A **opção 6** do menu chama a **`leitura`**, que é a única função pública. As outras são **`static`** porque só são usadas dentro do `leitor.c`.

### Como funciona

1. O usuário digita o **nome do arquivo** CSV.
2. O programa pergunta a **conta do banco** (uma vez só, porque vale para o extrato inteiro) e se a **contrapartida** será a mesma para todas as linhas ou escolhida linha a linha.
3. O arquivo é lido **uma linha por vez**. Linha correta vira lançamento. Linha com erro é avisada pelo **número** e pulada.
4. No final aparece um **resumo** com as linhas importadas, puladas e com erro.

O **sinal do valor** define o sentido: **positivo** é entrada no banco e **negativo** é saída. Cada linha gera um lançamento com **2 partidas** (Débito e Crédito), e só **contas sem filhas** podem ser usadas, como no lançamento manual.

### Reaproveitamento do lançamento manual

A **`leitor_criar_lancamento`** segue a mesma lógica de partidas do **`lancamentos_criar`** e reaproveita a **`lancamento_aplicar_saldos`** e a **`lancamento_inserir_ordenado`**.

### Funções

- **`leitura`**: função principal. Abre o arquivo, pede as contas, lê as linhas e mostra o resumo.
- **`abrir_arquivo`**: abre o arquivo para leitura e avisa se não conseguir.
- **`leitor_processar_linha`**: trata uma linha: separa os campos, valida, escolhe a contrapartida e cria o lançamento. Devolve à `leitura` o que aconteceu com ela.
- **`leitor_valida_data`**: separa dia, mês e ano e chama a **`auxiliares_verificar_data`** para conferir se a data existe no calendário.
- **`leitor_valida_valor`**: converte o valor para **centavos**, aceitando ponto ou vírgula e o sinal de menos.
- **`leitor_pedir_conta`**: pede o código de uma conta até ser válido (usa a **`conta_encontrar`** e a **`conta_tem_filhos`**) ou até o usuário digitar `0`.
- **`leitor_criar_lancamento`**: monta o lançamento com as 2 partidas, atualiza os saldos e insere na lista ordenada pela data.

## Atributos (tags) com máscara de bits

Para marcar estados nos lançamentos sem criar vários campos booleanos separados, adicionamos o campo `uint32_t atributos` na struct `Lancamento` e criamos o módulo **`atributos.h`** e **`atributos.c`**.

### Representação em máscara de bits (`uint32_t`)

Cada atributo ocupa um bit distinto de um inteiro sem sinal de 32 bits (`uint32_t`), definido por deslocamento de bits (`1u << n`):

- `ATRIBUTO_CONCILIADO` (`1u << 0`)
- `ATRIBUTO_ESTORNADO` (`1u << 1`)
- `ATRIBUTO_AGENDADO` (`1u << 2`)
- `ATRIBUTO_IMPORTADO` (`1u << 3`)
- `ATRIBUTO_REVISAO` (`1u << 4`)

**Por que máscara de bits em vez de vários `int`.** Um lançamento pode acumular vários estados ao mesmo tempo (por exemplo, ser `Importado` e estar marcado para `Revisao`). Em vez de gastar cinco campos inteiros na struct e escrever várias condições separadas, todos os estados cabem em 4 bytes e podem ser combinados com `|` em uma única operação. Além disso, o tipo `uint32_t` deixa espaço para até 32 flags futuras sem precisar alterar o layout da struct nem o formato do arquivo binário.

### Operações bit a bit (`atributos.c`)

As operações de manipulação e consulta foram isoladas em funções próprias, recebendo ponteiro quando modificam os bits (`NULL`-safe):

- **`atributos_marcar` (`*atributos |= mascara`)**: liga um ou mais bits sem alterar os demais.
- **`atributos_desmarcar` (`*atributos &= ~mascara`)**: desliga apenas os bits da máscara usando negação bit a bit.
- **`atributos_alternar` (`*atributos ^= mascara`)**: inverte o estado dos bits selecionados via OU exclusivo (`XOR`).
- **`atributos_tem_todas` (`(atributos & mascara) == mascara`)**: verifica se todos os bits exigidos estão ativos.
- **`atributos_tem_alguma` (`(atributos & mascara) != 0u`)**: verifica se pelo menos um bit da máscara está ativo.

### Persistência e validação

Na gravação (`lancamento_salvar`), os 4 bytes de `atributos` são salvos ao final de cada lançamento. No carregamento (`lancamento_carregar`), além de validar truncamento na leitura do `uint32_t`, aplicamos uma máscara com todos os bits válidos (`mascara_validas`) e testamos `(no->atributos & ~mascara_validas) != 0u`. Se algum bit reservado/inválido vier ligado por corrupção de arquivo, o carregamento é abortado com segurança e a memória temporária é liberada.

### Filtro na listagem e integração com a interface

Para consultar lançamentos por estado, criamos `lancamento_atende_filtro(atributos, obrigatorias, proibidas)`, que exige `atributos_tem_todas(atributos, obrigatorias)` e `!atributos_tem_alguma(atributos, proibidas)`.

- **Paginação filtrada (`lancamentos_listar`)**: a função passou a receber `obrigatorias` e `proibidas`. Ao passar `0u` nas duas máscaras, todos os lançamentos são exibidos; ao passar máscaras específicas (como `ATRIBUTO_IMPORTADO`), as funções auxiliares `lancamentos_proximo_valido` e `lancamentos_anterior_valido` saltam diretamente entre os nós da lista circular que atendem ao filtro, sem exibir páginas vazias.
- **Submenus**: o submenu de lançamentos (`menu_lancamentos.c`) ganhou a opção para marcar, desmarcar ou alternar atributos de um lançamento existente, e o submenu de extrato (`extrato.c`) passou a oferecer listagem geral, listagem de lançamentos importados e filtro personalizado por atributo obrigatório e proibido.


# Fase 4

## Relatório: Balancete de verificação

O balancete mostra, para cada conta, quanto foi lançado como débito e quanto como crédito dentro de um período escolhido pelo usuário. No final ele soma tudo, e os totais de débito e de crédito precisam ser iguais.

# Como foi feito

Cada lançamento tem duas partidas, uma de débito e uma de crédito, e é nelas que está guardado o que o relatório precisa. Por isso não foi preciso criar nenhum campo novo nas contas.

O saldo guardado em cada conta não servia para o balancete, porque ele mistura débitos e créditos e vale desde o começo, não só para o período pedido. Então o relatório cria dois vetores, um de débitos e um de créditos, com o mesmo tamanho do vetor de contas. A posição de cada vetor corresponde à conta que está na mesma posição no vetor de contas. Por exemplo, um débito na conta de posição 20 é somado na posição 20 do vetor de débitos. Os valores ficam em centavos, para evitar erros de arredondamento.

# Passo a passo

1. O usuário informa a data inicial e a final. As duas são validadas, e a final não pode vir antes da inicial.
2. O programa percorre a lista de lançamentos uma vez só, considerando apenas os que estão dentro do período.
3. Para cada partida, ele descobre a conta pelo código e soma o valor no vetor de débitos ou no de créditos, de acordo com o tipo.
4. No final, imprime uma linha para cada conta, com o código, o nome e os totais de débito e crédito. Todas as contas aparecem, mesmo as sem movimento.
5. Por último, soma as duas colunas e confere se os totais fecham. Se não fecharem, mostra a diferença.

# Por que os totais devem fechar

Todo lançamento tem um débito e um crédito do mesmo valor. Então, somando tudo, o total de débitos é sempre igual ao de créditos. Se não for, existe algum erro nos lançamentos, e é isso que o balancete serve para mostrar.

## Extrato de conta por período com saldo acumulado

A lógica de consulta por intervalo de datas e cálculo do saldo acumulado foi implementada no módulo **`extrato.c`** e declarada em **`extrato.h`** por meio da função **`extrato_consultar_periodo()`**, mantendo a separação entre o núcleo de cálculo contábil e a leitura de entrada no menu.

### Como funciona

1. **Normalização do intervalo de datas.** As datas de início e fim são comparadas usando o mesmo inteiro `data_total` (`dia + mes * 100 + ano * 10000`) adotado na ordenação dos lançamentos. Caso a data inicial seja maior que a final, a função emite um aviso e inverte os limites automaticamente antes de iniciar a busca.
2. **Cálculo do saldo anterior ao período.** A função percorre a lista circular de lançamentos a partir de `sentinela->prox` com uma variável acumuladora local (`long long saldo_acumulado = 0`). Todos os lançamentos anteriores a `data_inicio` que possuam partidas na conta consultada atualizam esse saldo sem serem exibidos, garantindo que a primeira linha impressa no intervalo já reflita o saldo histórico acumulado até aquela data.
3. **Atualização e exibição linha a linha.** Para cada lançamento dentro de `[data_inicio, data_fim]` (verificado pela função auxiliar `static lancamento_no_periodo`), cada partida pertencente à conta soma (`Credito`) ou subtrai (`Debito`) seu valor em centavos no `saldo_acumulado` e exibe a data, a descrição, o tipo, o valor da operação e o saldo acumulado naquele ponto.
4. **Encerramento antecipado (`break`).** Como a lista de lançamentos já é mantida ordenada cronologicamente por `data_total`, o laço encerra imediatamente com `break` assim que encontra um lançamento com `data_total > data_fim`, evitando percorrer registros posteriores ao período consultado.

### Decisões técnicas

- **Cálculo em memória sem alterar saldos reais.** Todo o acumulado é calculado em uma variável local em centavos (`long long`) e impresso com `conta_imprimir_dinheiro()`, preservando intactos os saldos armazenados nas contas e evitando erros de arredondamento de ponto flutuante.
- **Processamento em passada única.** Em vez de alocar um vetor temporário com `realloc` apenas para armazenar as linhas filtradas antes de imprimir, o cálculo do saldo anterior e a exibição das linhas do intervalo ocorrem em uma única travessia da lista encadeada, reduzindo o uso de memória e simplificando a integração com o menu de extrato.
- **Limitações.** A consulta considera apenas partidas cujo código seja exatamente igual ao código informado (não soma subcontas filhas automaticamente), e o sentido do saldo acumulado segue a convenção direta de entrada (`Credito` positivo) e saída (`Debito` negativo).

## Menu de relatórios (`menu_relatorio`)

Criei o módulo **`menu_relatorio.h`** e **`menu_relatorio.c`** para separar a parte de interação com o usuário da lógica dos relatórios em si, seguindo a mesma ideia que já usamos no `menu.c`, no `menu_lancamentos.c` e no `extrato.c`.

### Como organizei os arquivos

- **`menu_relatorio.h`:** deixei só o protótipo da `relatorios_menu(Conta_geral *conta_geral, Lancamento *sentinela)` com *include guard*, para o menu principal conseguir chamar sem precisar conhecer o que tem dentro do `.c`.
- **`menu_relatorio.c`:** coloquei o laço principal do submenu e deixei as funções de apoio (`limpar_buffer`, `ler_data_inteira` e `menu_extrato_por_periodo`) como `static`, porque só fazem sentido ali dentro.

### Laço do menu e validação das entradas

- **Saída do menu (`while (opcao != 0)`):** mantive o padrão dos outros menus do projeto. O `while` só para quando o usuário escolhe `0`, e uso `auxiliares_verificar_letra(&opcao, resultado)` para não quebrar ou entrar em loop se alguém digitar uma letra sem querer.
- **Filtro do extrato por período (`menu_extrato_por_periodo`):**
  1. Peço o código da conta (se digitar `0`, cancela e volta na hora) e confiro com `conta_encontrar` se ela existe mesmo antes de seguir.
  2. Leio a data de início e a data de fim no formato `dd/mm/aaaa`, limpo qualquer lixo que tenha sobrado no buffer do teclado (`stdin`) e valido o calendário e ano bissexto reaproveitando a `auxiliares_verificar_data`.
  3. Transformo cada data em um número inteiro no formato `AAAAMMDD` (`dia + mes * 100 + ano * 10000`), que já bate direto com o `data_total` dos lançamentos, e passo tudo pronto para a `extrato_consultar_periodo`.

### Por que fiz a validação no menu

Deixar a leitura da conta e das datas no `menu_relatorio.c` evita que a função de extrato precise ficar pedindo dado no meio do cálculo. Ela já recebe tudo conferido e validado, o que deixa o código mais limpo e facilita na hora de ligar com a exportação em CSV depois.


## Exportação de relatórios CSV

Para exportar, aproveitamos as mesmas funções de relatório que já mostravam o balancete e o extrato na tela. A única coisa que muda é para onde o texto vai.

### Para onde o texto vai

Cada função de relatório recebe o parâmetro **`saida`**, do tipo `FILE *`. Quando o usuário só quer ver o relatório, o menu passa **`stdout`**, que é o terminal. Quando ele escolhe exportar, o menu abre um arquivo com *fopen* e passa o ponteiro que o *fopen* devolveu.

Dentro da função, criamos a variável **`csv`**, que vale `(saida != stdout)`. Se `csv` for 0, o relatório sai no formato do terminal, alinhado com espaços. Se for 1, sai no formato CSV.

Só o *fprintf* escreve no arquivo. O *printf* sempre escreve no terminal. Por isso, os títulos, os traços e o texto "Saldo acumulado" ficam dentro de `if(!csv)`, para não aparecerem na tela durante a exportação. A verificação "Os totais fecham" do balancete também aparece só no terminal, de propósito. Já os avisos, como a data inicial maior que a final e "Nenhum lançamento encontrado", aparecem nos dois casos.

### Formato do CSV

O separador é o **`;`**, sem espaços. Cada relatório começa com uma linha de cabeçalho: **`CODIGO;NOME;DEBITO;CREDITO`** no balancete e **`data;descricao;tipo;valor;saldo`** no extrato. Os valores usam vírgula nos centavos, igual ao terminal, e cada registro ocupa uma linha só.

A última linha é o total. Ela tem `;` suficientes para o valor ficar na coluna certa: **`TOTAL;;`** no balancete e **`Saldo total;;;;`** no extrato.

### Impressão do dinheiro

A **`conta_imprimir_dinheiro`** escrevia sempre no terminal, e por isso não servia para o arquivo. Criamos a **`conta_imprimir_dinheiro_em`**, que também recebe o destino. A função antiga continua existindo e só chama a nova passando **`stdout`**, então o resto do programa não precisou mudar.

### Pasta e nome do arquivo

A **`abrir_caminho`** descobre onde salvar. Ela lê a variável *HOME* com *getenv*, que traz a pasta do usuário no Linux e no Mac. Depois usa o comando `test -d`, executado com *system*, para ver se existe a pasta `Documentos`, que é o nome no Linux em português. Se não existir, usa `Documents`, que é o nome no MacBook, onde a pasta é em inglês. Em seguida, cria dentro dela a pasta **`JULIUSCASH_RELATORIOS`** com `mkdir -p`. Se *HOME* não existir, o código assume que é Windows e usa *USERPROFILE*.

A **`nome_arquivo`** escolhe o nome. Ela monta `pasta/tipo_N.csv`, começando com N igual a 1, e tenta abrir esse arquivo para leitura. Se ele abrir, é porque já existe, então soma 1 em N e tenta de novo. Quando não abre, o nome está livre, e ela abre o arquivo para escrita. Assim, uma exportação nova nunca apaga uma antiga.

### Menu de exportação

No menu, o usuário escolhe entre o balancete e o extrato por período. O menu chama a **`nome_arquivo`**. Se ela devolver `NULL`, mostra "NAO FOI POSSIVEL ABRIR O ARQUIVO" e não chama o relatório. Se der certo, passa o ponteiro como **`saida`** para a função do relatório. Quando ela termina, o menu chama *fclose*, que é o que realmente grava o conteúdo no arquivo, e mostra a pasta onde o relatório foi salvo.