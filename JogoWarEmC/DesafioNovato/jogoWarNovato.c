#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_TERRITORIOS 5

typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

void cadastrarTerritorio(Territorio *t) {
    printf("--- Cadastro de novo territorio ---\n");
    printf("Digite o nome do territorio: ");
    scanf(" %29[^\n]", t->nome);

    printf("Digite a cor do exercito: ");
    scanf(" %9[^\n]", t->cor);

    printf("Digite a quantidade de tropas: ");
    scanf("%d", &t->tropas);
    printf("\n");
}


void exibirTerritorios(Territorio territorios[], int tamanho){

    printf("--- Dados dos Territorios Cadastrados ---\n");

    for(int i = 0; i < tamanho; i++){
        printf("Territorio %d:\n", i + 1);
        printf("  Nome: %s\n", territorios[i].nome);
        printf("  Cor: %s\n", territorios[i].cor);
        printf("  Tropas: %d\n", territorios[i].tropas);
        printf("--------------------------------------\n");
    }

}

int main(){

    Territorio baseDados[MAX_TERRITORIOS];

    for (int i = 0; i < MAX_TERRITORIOS; i++){
        printf("Cadastro do Territorio %d de %d:\n", i + 1, MAX_TERRITORIOS);
        cadastrarTerritorio(&baseDados[i]);
    }

    exibirTerritorios(baseDados, MAX_TERRITORIOS);

    return 0;
}

