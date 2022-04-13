#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "arvore.h"

// atribui NULL a arvore
pNodoA* criaArvore(void)
{
    return NULL;
}

// insere um nodo em uma abp
pNodoA* insereABP(pNodoA *a, char ch[], char sinonimo[])
{
    // se a subarvore está vazia, o nodo é raiz da subarvore
    if (a == NULL)
    {
        a = (pNodoA*) malloc(sizeof(pNodoA));
        strcpy(a->info, ch);
        strcpy(a->sinonimo, sinonimo);
        a->esq = NULL;
        a->dir = NULL;
    }
    // testa se o nodo a ser inserido é maior que o nodo testado
    else if (strcmp(ch, a->info) > 0)
        // insere o nodo na subarvore direita
        a->dir = insereABP(a->dir, ch, sinonimo);
    // testa se o nodo a ser inserido é menor que o nodo testado
    else if (strcmp(ch, a->info) < 0)
        // insere o nodo na subarvore esquerda
        a->esq = insereABP(a->esq, ch, sinonimo);
    return a;
}

// procura o nodo na arvore e o retorna
pNodoA* consulta(pNodoA *a, char ch[])
{
    // procura enquanto a arvore não é nula
    while (a != NULL)
    {
        comp++;
        // se a chave é igual a palavra do nodo, achou o nodo
        if (strcmp(ch, a->info) == 0)
        {
            comp++;
            // retorna o nodo
            return a;
        }
        else
        {
            comp++;
            // se a chave é menor que a palavra do nodo, procura na subarvore da esquerda
            if (strcmp(ch, a->info) < 0)
                a = a->esq;
            // se a chave é maior que a palavra do nodo, procura na subarvore da direita
            else
                a = a->dir;
        }
    }
    // não achou o nodo
    return NULL;
}

// remove o nodo da arvore e retorna a arvore
pNodoA* removeNodo(pNodoA* a, char ch[])
{
    pNodoA* nodoAux;

    if (a == NULL)
        return NULL;
    else if (strcmp(ch, a->info) < 0)
        a->esq = removeNodo(a->esq, ch);
    else if (strcmp(ch, a->info) > 0)
        a->dir = removeNodo(a->dir, ch);
    else // achou o nó a remover
    {
        // nó sem filhos
        if (a->esq == NULL && a->dir == NULL)
        {
            free(a);
            a = NULL;
        }
        // nó só tem filho à direita
        else if (a->esq == NULL)
        {
            nodoAux = a;
            a = a->dir;
            free(nodoAux);
        }
        // nó só tem filho à esquerda
        else if (a->dir == NULL)
        {
            nodoAux = a;
            a = a->esq;
            free(nodoAux);
        }
        // nó tem os dois filhos
        else
        {
            nodoAux = a->esq;
            // procura o maior nó na subarvore da esquerda
            while (nodoAux->dir != NULL)
            {
                nodoAux = nodoAux->dir;
            }
            strcpy(a->info, nodoAux->info); // troca as informações
            strcpy(nodoAux->info, ch);
            a->esq = removeNodo(a->esq, ch);
        }
    }

    // retorna a arvore
    return a;
}

void preFixadoEsq(pNodoA *a)
{
    if (a!= NULL)
    {
        printf("%s\n",a->info);
        preFixadoEsq(a->esq);
        preFixadoEsq(a->dir);
    }
}

void preFixadoEsq2(pNodoA *a, int nivel)
{
    if (a!= NULL)
    {
        for(int i = 0; i < nivel; i++)
        {
            printf("=");
        }
        printf("%s-%s\n",a->info, a->sinonimo);
        nivel++;
        preFixadoEsq2(a->esq, nivel);
        preFixadoEsq2(a->dir, nivel);
    }
}

void centralEsq(pNodoA *a)
{
    if (a!= NULL)
    {
        centralEsq(a->esq);
        printf("%s\n",a->info);
        centralEsq(a->dir);
    }
}

void posFixadoEsq(pNodoA *a)
{
    if (a!= NULL)
    {
        posFixadoEsq(a->esq);
        posFixadoEsq(a->dir);
        printf("%s\n",a->info);
    }
}

void preFixadoDir(pNodoA *a)
{
    if (a!= NULL)
    {
        printf("%s\n",a->info);
        preFixadoDir(a->dir);
        preFixadoDir(a->esq);
    }
}

void centralDir(pNodoA *a)
{
    if (a!= NULL)
    {
        centralDir(a->dir);
        printf("%s\n",a->info);
        centralDir(a->esq);
    }
}

void posFixadoDir(pNodoA *a)
{
    if (a!= NULL)
    {
        posFixadoDir(a->dir);
        posFixadoDir(a->esq);
        printf("%s\n",a->info);
    }
}

// conta os nodos da arvore
int contaNodos(pNodoA *a)
{
    if(a != NULL)
        // retorna a soma de 1 com a soma dos nodos da esquerda e com a soma dos nodos da direita
        return 1 + contaNodos(a->esq) + contaNodos(a->dir);
    return 0;
}

// retorna altura da arvore
int alturaArvore(pNodoA *a)
{
    int esq, dir;
    // se a arvore não estiver vazia
    if(a != NULL)
    {
        // altura da subarvore da esquerda somada de 1
        esq = 1 + alturaArvore(a->esq);
        // altura da subarvore da direita somada de 1
        dir = 1 + alturaArvore(a->dir);

        // se a altura da arvore esquerda é maior ou igual que a da direita, retorna a altura da esquerda
        if(esq >= dir)
        {
            return esq;
        }
        // se não, retorna a altura da arvore direita
        return dir;
    }
    // se estiver vazia, retorna 0
    return 0;
}

// testa se a avl é balanceada ou não
int ehAVLBalanceada(pNodoA *a)
{
    int alt_esq, alt_dir;
    if (a!=NULL)
    {
        alt_esq = alturaArvore(a->esq);
        alt_dir = alturaArvore(a->dir);
        return ((alt_esq - alt_dir <2) && (alt_dir - alt_esq <2) && (ehAVLBalanceada(a->esq)) && (ehAVLBalanceada(a->dir)));
    }
    else
        return 1;
}

pNodoA* rotacao_direita(pNodoA* a)
{
    pNodoA *u;
    rotacao++;

    u = a->esq;
    a->esq = u->dir;
    u->dir = a;
    a->FB = 0;
    a = u;
    return a;
}

pNodoA* rotacao_esquerda(pNodoA *a)
{
    pNodoA *z;
    rotacao++;

    z = a->dir;
    a->dir = z->esq;
    z->esq = a;
    a->FB = 0;
    a = z;
    return a;
}

pNodoA* rotacao_dupla_direita (pNodoA* a)
{
    pNodoA *u, *v;
    rotacao += 2;

    u = a->esq;
    v = u->dir;
    u->dir = v->esq;
    v->esq = u;
    a->esq = v->dir;
    v->dir = a;
    if (v->FB == 1) a->FB = -1;
    else a->FB = 0;
    if (v->FB == -1) u->FB = 1;
    else u->FB = 0;
    a = v;
    return a;
}

pNodoA* rotacao_dupla_esquerda (pNodoA *a)
{
    pNodoA *z, *y;
    rotacao += 2;

    z = a->dir;
    y = z->esq;
    z->esq = y->dir;
    y->dir = z;
    a->dir = y->esq;
    y->esq = a;
    if (y->FB == -1) a->FB = 1;
    else a->FB = 0;
    if (y->FB == 1) z->FB = -1;
    else z->FB = 0;
    a = y;
    return a;
}

pNodoA* insereAVL(pNodoA *a, char ch[], char sinonimo[], int *ok)
{
    /* Insere nodo em uma árvore AVL, onde A representa a raiz da árvore,
    ch, a chave a ser inserida e h a altura da árvore */
    if (a == NULL)
    {
        a = (pNodoA*) malloc(sizeof(pNodoA));
        strcpy(a->info, ch);
        strcpy(a->sinonimo, sinonimo);
        a->esq = NULL;
        a->dir = NULL;
        a->FB = 0;
        *ok = 1;
    }
    else if(strcmp(ch, a->info) < 0)
    {
        a->esq = insereAVL(a->esq, ch, sinonimo, ok);
        if (*ok)
        {
            switch (a->FB)
            {
            case -1:
                a->FB = 0;
                *ok = 0;
                break;
            case 0:
                a->FB = 1;
                break;
            case 1:
                a = caso1(a, ok);
                break;
            }
        }
    }
    else
    {
        a->dir = insereAVL(a->dir, ch, sinonimo, ok);
        if (*ok)
        {
            switch (a->FB)
            {
            case 1:
                a->FB = 0;
                *ok = 0;
                break;
            case 0:
                a->FB = -1;
                break;
            case -1:
                a = caso2(a, ok);
                break;
            }
        }
    }
    return a;
}

pNodoA* caso1(pNodoA *a, int *ok)
{
    pNodoA *z;
    z = a->esq;
    if (z->FB == 1)
        a = rotacao_direita(a);
    else
        a = rotacao_dupla_direita(a);
    a->FB = 0;
    *ok = 0;
    return a;
}

pNodoA* caso2(pNodoA *a, int *ok)
{
    pNodoA *z;
    z = a->dir;
    if (z->FB == -1)
        a = rotacao_esquerda(a);
    else
        a = rotacao_dupla_esquerda(a);
    a->FB = 0;
    *ok = 0;
    return a;
}
