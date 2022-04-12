#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include "arquivos.h"
#include "palavra.h"

// salvo no arquivo todas as palavras do vetor de saida
void salva_texto(char nome_arquivo[], char saida[][20], int numero_palavras)
{
    FILE *arq = NULL;

    // abre/cria arquivo
    if((arq = fopen(nome_arquivo, "wb")))
    {
        // percorre o vetor do texto
        for(int i = 0; i < numero_palavras; i++)
        {
            //formata_palavra(saida[i]);
            // salva a palavra no arquivo
            fprintf(arq, "%s ", saida[i]);
        }
        // fecha o arquivo
        fclose(arq);
        printf("Arquivo criado com sucesso! %d palavras foram inseridas\n", numero_palavras);
    }else{
        printf("Nao foi possivel criar o arquivo\n");
    }
}


// carrega cada linha do arquivo em um vetor
void carrega_linhas(char nome_arquivo[], char linhas[][40], int *numero_linhas)
{
    FILE *arq = NULL;
    char palavra[40];

    // abre o arquivo
    if((arq = fopen(nome_arquivo, "rb")))
    {
        // enquanto nao chega no fim do arquivo
        while(fgets(palavra, 40, arq))
        {
            // salva a linha do arquivo no vetor de linhas
            strcpy(linhas[*numero_linhas], strtok(strlwr(palavra), "\n\t"));
            // incrementa o contador
            (*numero_linhas)++;
        }
        // fecha o arquivo
        fclose(arq);
        printf("Arquivo carregado com sucesso! %d linhas foram carregadas\n", *numero_linhas);
    }else{
        printf("Nao foi possivel carregar o arquivo\n");
    }
}

// carrega cada palavra do arquivo em um vetor de texto
void carrega_texto(char nome_arquivo[], char texto[][20], int *numero_palavras)
{
    FILE *arq = NULL;
    char linhas[10000];

    // abre o arquivo
    if((arq = fopen(nome_arquivo, "rb")))
    {
        // enquanto nao chega no fim do arquivo
        while(fgets(linhas, 1000, arq))
        {
            //aplica os separadores de palavras e salva no vetor de texto
            aplica_separadores(texto, linhas, numero_palavras);
        }
        // fecha o arquivo
        fclose(arq);
        printf("Arquivo carregado com sucesso! %d palavras foram carregadas\n", *numero_palavras);
    }else{
        printf("Nao foi possivel carregar o arquivo\n");
    }
}
