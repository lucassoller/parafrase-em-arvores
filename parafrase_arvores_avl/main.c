#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include "arquivos.h"
#include "arvore.h"
#include "palavra.h"

int main(int argc, char *argv[])
{
    setlocale(LC_ALL, "");

    pNodoA *arvoreAVL, *aux;
    char saida[10000][20], texto[10000][20], linhas[10000][40];
    char palavra[20], sinonimo[20];
    int numero_palavras = 0, numero_linhas = 0;
    int i = 0, j = 0, ok;
    comp = 0;
    rotacao = 0;

    /*numero de parametros esperado:
        nome do programa (argv[0]),
        nome do arq dicionario(argv[1]),
        nome do arq de entrada(argv[2]),
        nome do arq de saida(argv[3])*/

    // testa se 4 parametros foram informados
    if (argc!=4)
    {
        printf ("Numero incorreto de parametros.\n Para chamar o programa digite: parafrase_arvores_avl <arq_dicionario> <arq_entrada> <arq_saida>\n");
        return 1;
    }else{

        // inicializa a arvore
        arvoreAVL = criaArvore();

        // carrega todas as linhas do dicionario no vetor
        carrega_linhas(argv[1], linhas, &numero_linhas);

        // percorre o vetor e insere cada linha do dicionario na abp
        while(i < numero_linhas && strlen(linhas[i]) != 0)
        {
            // separa a palavra do significado
            divide_palavra(linhas[i], palavra, sinonimo);
            // insere na abp
            arvoreAVL = insereAVL(arvoreAVL, palavra, sinonimo, &ok);
            // incrementa o vetor
            i++;
        }

        // carrega o texto a ser parafraseado no vetor
        carrega_texto(argv[2], texto, &numero_palavras);

        // percorre o vetor
        while(j < numero_palavras && strlen(texto[j]) != 0)
        {
            // busca o nodo na arvore avl que tenha a chave que corresponde a palavra
            aux = consulta(arvoreAVL, texto[j]);

            // testa se o nodo está vazio
            if(aux != NULL)
                // copia o sinonimo da palavra para o vetor de saida
                strcpy(saida[j], aux->sinonimo);
            else
                // se o nodo estiver vazio, copia a propria palavra buscada no vetor de saida
                strcpy(saida[j], texto[j]);
            // incrementa o vetor
            j++;
        }

        // salva o texto de saida no arquivo binario
        salva_texto(argv[3], saida, numero_palavras);

        // mostra as estatisticas da avl na tela
        printf("\n\n============ ESTATÍSTICAS AVL ============\n"
               "Número de Nodos: %d\n"
               "Altura: %d\n"
               "Rotações: %d\n"
               "Comparações: %d\n\n", contaNodos(arvoreAVL), alturaArvore(arvoreAVL), rotacao, comp);
    }

    return 0;
}
