#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// separa a palavra do sinonimo e armazena nas variaveis correpondentes
void divide_palavra(char linha[], char palavra[], char sinonimo[])
{
    char *aux;
    aux = strtok(linha, " \n\t");
    if(aux != NULL)
    {
        strcpy(palavra, aux);
        aux = strtok(NULL, " \n\t");
        strcpy(sinonimo, aux);
    }
}

// aplica todos separadores no texto e armazena no vetor
void aplica_separadores(char texto[][20], char linha[], int *numero_palavras)
{
    char separador[]= {" _,.&*%\?!;/'@\"$#=><()][}{:\n\t"};
    char *palavra;

    // aplica os separadores na linha
    palavra = strtok(strlwr(linha), separador);
    while(palavra != NULL)
    {
        // armazena no vetor de texto
        strcpy(texto[*numero_palavras], palavra);
        palavra = strtok(NULL, separador);
        // incrementa o contador
        (*numero_palavras)++;
    }
}

// remove a quebra de linha e armazena no vetor de linhas
 void remove_quebra_linha(char linhas[][40], char linha[], int *numero_linhas)
 {
    // armaze a linha do arquivo no vetor de linhas
    strcpy(linhas[*numero_linhas], strtok(strlwr(linha), "\n"));
    // incrementa o contador
    (*numero_linhas)++;
 }
