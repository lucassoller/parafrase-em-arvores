#include <stdio.h>
#include <stdlib.h>

// variavel global
int comp;

struct TNodoA
{
    char info[20];
    char sinonimo[20];
    int FB;
    struct TNodoA *esq;
    struct TNodoA *dir;
};
typedef struct TNodoA pNodoA;

pNodoA* criaArvore(void);
pNodoA* insereABP(pNodoA *a, char ch[], char sinonimo[]);
pNodoA* removeABP(pNodoA* a, char ch[]);
pNodoA* consulta(pNodoA *a, char ch[]);

void preFixadoEsq(pNodoA *a);
void preFixadoEsq2(pNodoA *a, int nivel);
void centralEsq(pNodoA *a);
void posFixadoEsq(pNodoA *a);
void preFixadoDir(pNodoA *a);
void centralDir(pNodoA *a);
void posFixadoDir(pNodoA *a);

int contaNodos(pNodoA *a);
int alturaArvore(pNodoA *a);
int ehAVLBalanceada(pNodoA *a);
