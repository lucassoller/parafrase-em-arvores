#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <time.h>
#include "arquivos.h"
#include "arvore.h"
#include "palavra.h"

int main(int argc, char *argv[])
//int main()
{
    setlocale(LC_ALL, ""); // imprimir caracteres com acento
    clock_t start1, end1, start2, end2; // contar o tempo decorrido
    float tempo1, tempo2;
    pNodoA *arvoreABP, *arvoreAVL, *aux;
    char saida[10000][20], texto[10000][20], linhas[10000][40];
    char palavra[20], sinonimo[20];
    int numero_palavras = 0, numero_linhas = 0;
    int i = 0, j = 0, compABP = 0, compAVL = 0, ok;
    rotacao = 0;

    /*numero de parametros esperado:
        nome do programa (argv[0]),
        nome do arq dicionario(argv[1]),
        nome do arq de entrada(argv[2]),
        nome do arq de saida(argv[3])*/

    // testa se 4 parametros foram informados
    if (argc!=4)  //numero de parametros esperado: nome do programa (argv[0]), nome do arq de entrada(argv[1]), nome do arq de saida(argv[2])
    {
        printf ("Numero incorreto de parametros.\n Para chamar o programa digite: parafrase_arvores <arq_dicionario> <arq_entrada> <arq_saida>\n");
        return 1;
    }else{

        // carrega todas as linhas do dicionario no vetor
        //carrega_linhas("dict_10K.txt", linhas, &numero_linhas);
        carrega_linhas(argv[1], linhas, &numero_linhas);

        // marca o tempo de inicio da criação da avl
        start1 = clock();

         // inicializa a arvore
        arvoreABP = criaArvore();
        //arvoreAVL = criaArvore();

        // percorre o vetor e insere cada linha do dicionario na abp
        while(i < numero_linhas && strlen(linhas[i]) != 0)
        {
            //printf("%s\n", linhas[i]);
            // separa a palavra do significado
            divide_palavra(linhas[i], palavra, sinonimo);
            // insere na abp
            arvoreABP = insereABP(arvoreABP, palavra, sinonimo);
           // arvoreAVL = insereAVL(arvoreAVL, palavra, sinonimo, &ok);
            // incrementa o vetor
            i++;
        }

        // marca o tempo de fim da criação da avl
        end1 = clock();

        // carrega o texto a ser parafraseado no vetor
        //carrega_texto("Alienista_cap1.txt", texto, &numero_palavras);
        carrega_texto(argv[2], texto, &numero_palavras);

        comp = 0;

        // marca o tempo de inicio da busca na abp e substituição no texto
        start2 = clock();

        // percorre o vetor
        while(j < numero_palavras && strlen(texto[j]) != 0)
        {
            // busca o nodo na arvore abp que tenha a chave que corresponde a palavra
            //comp = 0;
            aux = consulta(arvoreABP, texto[j]);
            //compABP += comp;

            // busca o nodo na arvore avl que tenha a chave que corresponde a palavra
            //comp = 0;
            //aux = consulta(arvoreAVL, texto[j]);
            //compAVL += comp;

            // testa se o nodo está vazio
            if(aux != NULL)
            {
                // copia o sinonimo da palavra para o vetor de saida
                strcpy(saida[j], aux->sinonimo);
            }else
            {
                // se o nodo estiver vazio, copia a propria palavra buscada no vetor de saida
                strcpy(saida[j], texto[j]);
            }
            // incrementa o vetor
            j++;
        }
        // marca o tempo de fim da busca na avl e substituição no texto
        end2 = clock();

        // salva o texto de saida no arquivo binario
        //salva_texto("saida.txt", saida, numero_palavras);
        salva_texto(argv[3], saida, numero_palavras);

        // calcula os tempos decorridos
        tempo1 = (float)(end1 - start1) / CLOCKS_PER_SEC * 1000;
        tempo2 = (float)(end2 - start2) / CLOCKS_PER_SEC * 1000;

        // mostra as estatisticas da abp na tela
        printf("\n\n============ ESTATÍSTICAS ABP ============\n"
               "Número de Nodos: %d\n"
               "Altura: %d\n"
               "Rotações: 0\n"
               "Comparações: %d\n"
               "Tempo para criação da avl: %.3f s\n"
               "Tempo para busca das palavras do texto na avl: %.3f s\n\n", contaNodos(arvoreABP), alturaArvore(arvoreABP), comp, tempo1, tempo2);

        // mostra as estatisticas da avl na tela
       /* printf("\n============ ESTATÍSTICAS AVL ============\n"
               "Número de Nodos: %d\n"
               "Altura: %d\n"
               "Rotações: %d\n"
               "Comparações: %d\n\n", contaNodos(arvoreAVL), alturaArvore(arvoreAVL), rotacao, compAVL);*/
    }
    //preFixadoEsq2(arvoreABP, 1);
    //preFixadoEsq2(arvoreAVL, 1);

    return 0;
}
