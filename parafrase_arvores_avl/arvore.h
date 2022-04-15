#include <stdio.h>
#include <stdlib.h>

// variavel global
int comp;
int rotacao;

struct TNodoA
{
    char info[20];
    char sinonimo[20];
    int FB;
    struct TNodoA *esq;
    struct TNodoA *dir;
};
typedef struct TNodoA pNodoA;

int contaNodos(pNodoA *a);
int alturaArvore(pNodoA *a);
void preFixadoEsq2(pNodoA *a, int nivel);

pNodoA* criaArvore(void);
pNodoA* consulta(pNodoA *a, char ch[]);
pNodoA* rotacao_direita(pNodoA *a);
pNodoA* rotacao_esquerda(pNodoA *a);
pNodoA* rotacao_dupla_direita (pNodoA* a);
pNodoA* rotacao_dupla_esquerda (pNodoA *a);
pNodoA* insereAVL (pNodoA *a, char ch[], char sinonimo[], int *ok);
pNodoA* caso1(pNodoA *a, int *ok);
pNodoA* caso2(pNodoA *a, int *ok);
