#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arquivos.h"
#include "palavra.h"

// salvo no arquivo todas as palavras do vetor de saida
void salva_texto(char nome_arquivo[], char saida[][20], int numero_palavras)
{
    FILE *arq = NULL;

    // testa se tem alguma palavra para ser salva
    if(numero_palavras > 0)
    {
        // abre/cria arquivo
        if((arq = fopen(nome_arquivo, "w")))
        {
            // percorre o vetor do texto
            for(int i = 0; i < numero_palavras; i++)
            {
                // salva a palavra no arquivo
                fprintf(arq, "%s ", saida[i]);
            }
            // fecha o arquivo
            fclose(arq);
            printf("Arquivo %s criado com sucesso! %d palavras foram inseridas\n", nome_arquivo, numero_palavras);
        }
        else printf("Não foi possível criar o arquivo %s\n", nome_arquivo);
    }
    else printf("Não há nenhuma palavra a ser salva no arquivo %s", nome_arquivo);
}


// carrega cada linha do arquivo em um vetor
void carrega_linhas(char nome_arquivo[], char linhas[][40], int *numero_linhas)
{
    FILE *arq = NULL;
    char linha[40];

    // abre o arquivo
    if((arq = fopen(nome_arquivo, "r")))
    {
        // enquanto nao chega no fim do arquivo
        while(fgets(linha, 40, arq))
        {
            // remove a quebra de linha e armazena no vetor de linhas
            remove_quebra_linha(linhas, linha, numero_linhas);
        }
        // fecha o arquivo
        fclose(arq);

        // testa se alguma palavra foi carregada
        if(*numero_linhas > 0)
            printf("Arquivo %s carregado com sucesso! %d linhas foram carregadas\n", nome_arquivo, *numero_linhas);
        else
            printf("Nenhuma palavra foi carregada do arquivo %s", nome_arquivo);
    }
    else printf("Não foi possível carregar o arquivo %s\n", nome_arquivo);
}

// carrega cada palavra do arquivo em um vetor de texto
void carrega_texto(char nome_arquivo[], char texto[][20], int *numero_palavras)
{
    FILE *arq = NULL;
    char linha[1000];

    // abre o arquivo
    if((arq = fopen(nome_arquivo, "r")))
    {
        // enquanto nao chega no fim do arquivo
        while(fgets(linha, 1000, arq))
        {
            //aplica os separadores de palavras e salva no vetor de texto
            aplica_separadores(texto, linha, numero_palavras);
        }
        // fecha o arquivo
        fclose(arq);

        // testa se alguma palavra foi carregada
        if(*numero_palavras > 0)
            printf("Arquivo %s carregado com sucesso! %d palavras foram carregadas\n", nome_arquivo, *numero_palavras);
        else
            printf("Nenhuma palavra foi carregada do arquivo %s", nome_arquivo);
    }
    else printf("Não foi possível carregar o arquivo %s\n", nome_arquivo);
}
