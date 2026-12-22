<h1 align="center">
  💰 JULIUS_CASH
</h1>

<p align="center">
  <strong>Sistema de Contabilidade Pessoal por Partidas Dobradas em C (CLI)</strong><br>
  Precisão monetária em <code>long long</code> · Persistência binária atômica · Importação e exportação CSV · Desfazer/Refazer
</p>

<p align="center">
  <a href="#compilação-e-execução"><img src="https://img.shields.io/badge/C-C11-00599C?style=for-the-badge&logo=c&logoColor=white" alt="C11"></a>
  <a href="#compilação-e-execução"><img src="https://img.shields.io/badge/Build-Makefile-427819?style=for-the-badge&logo=gnu&logoColor=white" alt="Makefile"></a>
  <a href="#funcionalidades"><img src="https://img.shields.io/badge/Interface-CLI-222222?style=for-the-badge" alt="CLI"></a>
  <a href="#persistência-e-arquivos"><img src="https://img.shields.io/badge/Dados-Bin%C3%A1rio%20%2B%20CSV-0F766E?style=for-the-badge" alt="Binário + CSV"></a>
  <a href="#arquitetura-e-decisões"><img src="https://img.shields.io/badge/Arquitetura-Modular-6D28D9?style=for-the-badge" alt="Modular"></a>
</p>

<hr />

> [!NOTE]
> Projeto acadêmico de **Engenharia da Computação (UFS)** desenvolvido ao longo das Fases 1–4, com foco em exatidão contábil, TADs opacos, ausência de ciclos de dependência e gerenciamento seguro de memória.

## Sumário

- [Sobre o projeto](#sobre-o-projeto)
- [Funcionalidades](#funcionalidades)
- [Arquitetura e decisões](#arquitetura-e-decisões)
- [Estrutura do projeto](#estrutura-do-projeto)
- [Compilação e execução](#compilação-e-execução)
- [Persistência e arquivos](#persistência-e-arquivos)
- [Qualidade, memória e portabilidade](#qualidade-memória-e-portabilidade)
- [Autores](#autores)

---

## Sobre o projeto

O **JULIUS_CASH** é uma aplicação de linha de comando em C para controle financeiro e contabilidade pessoal baseada em **partidas dobradas**. Em vez de confiar em ponto flutuante (`float`/`double`) — sujeito a erros de arredondamento em centavos —, o projeto trabalha com inteiros de 64 bits (`long long`) e organiza seus módulos por domínio funcional.

---

## Funcionalidades

- **Plano de contas hierárquico (`contas/`)**: cadastro, validação de duplicidade e de conta pai, TAD opaco `Conta_geral` com vetor dinâmico (`realloc`) e cálculo recursivo de saldos hierárquicos (incluindo subcontas em qualquer profundidade, sem confundir `1` com `10` ou `1.1` com `1.10`).
- **Lançamentos por partidas dobradas (`lancamentos/`)**: lista duplamente encadeada circular com sentinela mantida ordenada por data (`AAAAMMDD`), validação de contas sem filhas e conferência de débito/crédito.
- **Atributos com máscara de bits (`lancamentos/atributos.*`)**: flags em `uint32_t` (`CONCILIADO`, `ESTORNADO`, `AGENDADO`, `IMPORTADO`, `REVISAO`) manipuladas via operações bit a bit e usadas em filtros de listagem/paginação.
- **Histórico desfazer/refazer (`lancamentos/historico.*`)**: TAD opaco com duas pilhas em lista encadeada para desfazer e refazer lançamentos em memória, revertendo/reaplicando saldos com segurança.
- **Extratos e balancete (`relatorios/`)**:
  - Consulta de extrato por conta com navegação entre lançamentos relacionados.
  - Extrato por período com cálculo de saldo anterior acumulado e encerramento antecipado (`break`) pela ordenação cronológica.
  - Balancete de verificação por período (débitos vs. créditos por conta e conferência de fechamento).
- **Importação e exportação CSV**:
  - Importação de extratos no formato `data;descricao;valor` (`arquivos/leitor.*`), com conversão para centavos, detecção de entrada/saída pelo sinal e resumo de linhas importadas/puladas/com erro.
  - Exportação de balancete e extrato por período em CSV (`;`), reaproveitando as mesmas funções de relatório via `FILE *saida` e evitando sobrescrita com numeração incremental (`tipo_N.csv`).
- **Persistência binária atômica (`arquivos/persistencia.*`)**: gravação e leitura em `julius_arq` (via `julius_arq.tmp`), com validação de número mágico (`CASH`), versão, limites de buffer e integridade de atributos.
- **Encerramento limpo (`utilitarios/saida.*`)**: liberação coordenada de históricos, listas, partidas e contas ao sair.

---

## Arquitetura e decisões

Os detalhes completos das Fases 1 a 4 estão documentados em [`Decisoes.md`](Decisoes.md). Destaques:

- **Grafo de dependências sem ciclos:** módulos de dados não dependem de interface; `historico` conhece `lancamentos` e `conta`, mas `lancamentos` não depende de `historico`.
- **Datas ordenáveis:** armazenadas em `dia`, `mes`, `ano` e `data_total = ano * 10000 + mes * 100 + dia`.
- **Reversão segura no desfazer/refazer:** saldos são revertidos/reaplicados antes de desligar/reinserir na lista, usando buffer temporário para não corromper o tipo das partidas.
- **TADs opacos:** `Conta_geral` e `Historico` escondem sua representação interna nos respectivos `.c`.

---

## Estrutura do projeto

```text
JULIUS_CASH/
├── Makefile
├── .gitignore
├── .clang-format
├── Decisoes.md
├── README.md
├── main.c
├── menu.c
├── menu.h
├── build/                          # objetos (.o) e dependências (.d) gerados pelo make
├── arquivos/
│   ├── leitor.c
│   ├── leitor.h
│   ├── persistencia.c
│   └── persistencia.h
├── contas/
│   ├── conta.c
│   └── conta.h
├── lancamentos/
│   ├── atributos.c
│   ├── atributos.h
│   ├── historico.c
│   ├── historico.h
│   ├── lancamentos.c
│   ├── lancamentos.h
│   ├── menu_lancamentos.c
│   ├── menu_lancamentos.h
│   └── partidas.h
├── relatorios/
│   ├── extrato.c
│   ├── extrato.h
│   ├── menu_relatorio.c
│   ├── menu_relatorio.h
│   ├── relatorio.c
│   └── relatorio.h
└── utilitarios/
    ├── auxiliares.c
    ├── auxiliares.h
    ├── saida.c
    └── saida.h
```

---

## Compilação e execução

### Pré-requisitos
- `gcc` (com suporte a `-std=c11`)
- `make`
- No Windows, recomenda-se **MSYS2**, **Git Bash** ou **WSL2** (devido a `mkdir -p` e `rm -rf` no `Makefile`).

### Compilar

```bash
make clean && make
```

### Executar (a partir da raiz do projeto)

```bash
# Linux / macOS / WSL / Git Bash
./JULIUS_CASH

# Windows (PowerShell)
.\JULIUS_CASH.exe
```

---

## Persistência e arquivos

- **Binário principal:** `julius_arq` (escrita temporária em `julius_arq.tmp`).
- **Importação CSV:** `extrato.csv` na raiz (ou caminho informado no menu).
- **Exportação de relatórios:** salva em `JULIUSCASH_RELATORIOS` dentro de `Documentos`/`Documents` (ou `USERPROFILE`/fallback conforme o ambiente), gerando `tipo_1.csv`, `tipo_2.csv`, etc.

---

## Qualidade, memória e portabilidade

- **Build incremental:** dependências automáticas (`.d`) em `build/` e padronização via `.clang-format`.
- **Sanitizers (Windows / Linux):**
  ```bash
  gcc -Wall -Wextra -g -std=c11 -fsanitize=address,undefined -fno-omit-frame-pointer \
    -Iarquivos -Icontas -Ilancamentos -Irelatorios -Iutilitarios \
    main.c menu.c arquivos/leitor.c arquivos/persistencia.c contas/conta.c \
    lancamentos/atributos.c lancamentos/historico.c lancamentos/lancamentos.c \
    lancamentos/menu_lancamentos.c relatorios/extrato.c relatorios/menu_relatorio.c \
    relatorios/relatorio.c utilitarios/auxiliares.c utilitarios/saida.c \
    -o JULIUS_CASH_asan
  ```
- **Valgrind (Linux / WSL2):**
  ```bash
  valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./JULIUS_CASH
  ```

---

## Autores

- **Camilla Souto da Costa**
- **Dayvid Antônio Soares Caldeira**
- **Luís Fernando Santos Meneses** 
- **Mikael Santos Pinheiro**