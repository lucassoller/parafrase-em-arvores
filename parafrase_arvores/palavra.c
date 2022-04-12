#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// separa a palavra do sinonimo e armazena nas variaveis correpondentes
void divide_palavra(char linha[], char palavra[], char sinonimo[])
{
    char *aux;
    aux = strtok(linha, " ");
    if(aux != NULL)
    {
        strcpy(palavra, aux);
        aux = strtok(NULL, " ");
        strcpy(sinonimo, aux);
    }
}

// formata a palavra e armazena no vetor
void formata_palavra(char palavra[])
{
    char *aux;
    aux = strtok(palavra, " \n\t");
    strcpy(palavra, strcat(aux, " "));
}

// aplica todos separadores no texto e armazena no vetor
void aplica_separadores(char texto[][20], char linhas[], int *numero_palavras)
{
    char separador[]= {" ,.&*%\?!;/'@\"$#=><()][}{:\n\t"};
    char *palavra;

    palavra = strtok(strlwr(linhas), separador);
    while(palavra != NULL)
    {
        strcpy(texto[*numero_palavras], palavra);
        palavra = strtok(NULL, separador);
        (*numero_palavras)++;
    }
}
