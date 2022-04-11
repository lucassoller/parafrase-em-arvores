#include <stdio.h>
#include <stdlib.h>
#define TAM 20

pNodoA* criaArvore(void);
pNodoA* insereABP(pNodoA *a, char ch);
pNodoA* removeABP(pNodoA* a, char ch);
pNodoA* consulta(pNodoA *a, char ch);

void preFixadoEsq(pNodoA *a);
void centralEsq(pNodoA *a);
void posFixadoEsq(pNodoA *a);
void preFixadoDir(pNodoA *a);
void centralDir(pNodoA *a);
void posFixadoDir(pNodoA *a);

int contaNodos(pNodoA *a);
int alturaArvore(pNodo *a);
int ehAVLBalanceada(pNodoA *a);
