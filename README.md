# Parafraseador de Textos com Árvores ABP e AVL

Sistema desenvolvido em linguagem **C** para reescrever (parafrasear) textos automaticamente a partir de um dicionário de sinônimos, comparando o desempenho entre uma **Árvore Binária de Pesquisa (ABP)** e uma **Árvore AVL** na contagem de operações e tempo de execução.

## Estrutura do Repositório

O repositório está dividido em duas pastas principais, cada uma contendo um projeto independente configurado para o **Code::Blocks** (`.cbp`):

* **`parafrase_arvores_abp/`**: Implementação utilizando Árvore Binária de Pesquisa tradicional (sem balanceamento).
* **`parafrase_arvores_avl/`**: Implementação utilizando Árvore AVL (com rotações para balanceamento automático).

### Arquivos Principais em Cada Projeto
* `main.c`: Fluxo principal, leitura dos parâmetros e medição de tempo/operações.
* `arvore.c` / `arvore.h`: Estrutura dos nós, inserção, busca e rotações (no projeto AVL).
* `arquivos.c` / `arquivos.h`: Manipulação de leitura do dicionário, texto de entrada e geração do arquivo de saída.
* `palavra.c` / `palavra.h`: Tratamento e normalização das palavras lidas.
* **Arquivos de teste incluídos:** `Alienista_cap1.txt`, `dict_10K.txt`, `dict_10K_sorted.txt`, `entrada.txt` e `saida.txt`.

## Como Executar

### Pelo Code::Blocks (Windows)
1. Acesse a pasta da estrutura desejada (`parafrase_arvores_abp` ou `parafrase_arvores_avl`).
2. Abra o arquivo de projeto correspondente (`parafrase_arvores_abp.cbp` ou `parafrase_arvores_avl.cbp`).
3. Compile e execute pressionando **F9** (ou utilize o executável pré-compilado na pasta `bin/Debug/`).

### Via Terminal (GCC)
Dentro da pasta do projeto escolhido (`abp` ou `avl`), compile todos os arquivos `.c` e execute:

```bash
gcc main.c arvore.c arquivos.c palavra.c -o parafrase
./parafrase dict_10K.txt Alienista_cap1.txt saida.txt
