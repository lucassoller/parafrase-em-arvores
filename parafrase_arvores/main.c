#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include "arquivos.h"
#include "arvore.h"
#include "palavra.h"

//int main(int argc, char *argv[])
int main()
{
    setlocale(LC_ALL, "");

    pNodoA *a, *b;
    char saida[10000][20];
    char texto[10000][20];
    char linhas[10000][40];
    char palavra[20];
    char sinonimo[20];
    int numero_palavras = 0;
    int numero_linhas = 0;
    int i = 0, j = 0;
    comp = 0;

    /*if (argc!=4)  //numero de parametros esperado: nome do programa (argv[0]), nome do arq de entrada(argv[1]), nome do arq de saida(argv[2])
    {
        printf ("Numero incorreto de parametros.\n Para chamar o programa digite: parafrase_arvores <arq_dicionario> <arq_entrada> <arq_saida>\n");
        return 1;
    }else{*/

        // inicializa a arvore
        a = criaArvore();

        // carrega todas as linhas do dicionario no vetor
        carrega_linhas("linhas.txt", linhas, &numero_linhas);
        //carrega_linhas(argv[1], linhas, &numero_linhas);

        // percorre o vetor e insere cada linha do dicionario na abp
        while(i < numero_linhas && strlen(linhas[i]) != 0)
        {
            printf("%s\n", linhas[i]);
            // separa a palavra do significado
            divide_palavra(linhas[i], palavra, sinonimo);
            // insere na abp
            a = insereABP(a, palavra, sinonimo);
            // incrementa o vetor
            i++;
        }

        // carrega o texto a ser parafraseado no vetor
        carrega_texto("entrada.txt", texto, &numero_palavras);
        //carrega_texto(argv[2], texto, &numero_palavras);

        // percorre o vetor
        while(j < numero_palavras && strlen(texto[j]) != 0)
        {
            // busca o nodo na arvore que tenha a chave que corresponde a palavra
            b = consulta(a, texto[j]);

            // testa se o nodo está vazio
            if(b != NULL)
            {
                // copia o sinonimo da palavra para o vetor de saida
                strcpy(saida[j], b->sinonimo);
            }else
            {
                // se o nodo estiver vazio, copia a propria palavra buscada no vetor de saida
                strcpy(saida[j], texto[j]);
            }
            // incrementa o vetor
            j++;
        }

        // salva o texto de saida no arquivo binario
        salva_texto("saida.txt", saida, numero_palavras);
        //salva_texto(argv[3], saida, numero_palavras);

        preFixadoEsq2(a, 1);

        // mostra as estatisticas da abp na tela
        printf("\n============ ESTATISTICAS ABP ============\n"
               "Numero de Nodos: %d\n"
               "Altura: %d\n"
               "Rotacoes: 0\n"
               "Comparacoes: %d", contaNodos(a), alturaArvore(a), comp);
    //}
    return 0;
}
