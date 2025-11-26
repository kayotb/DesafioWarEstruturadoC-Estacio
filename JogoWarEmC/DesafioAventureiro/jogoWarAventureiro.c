#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h> // Necessária para a função de ataque aleatório

// Estrutura para representar um território
typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

// Protótipos das funções
void cadastrarTerritorio(Territorio *t);
void exibirTerritorios(Territorio territorios[], int tamanho);
void atacar(Territorio* atacante, Territorio* defensor);
void liberarMemoria(Territorio* mapa);

// --- Função de Cadastro ---
// Recebe um ponteiro para um Territorio e preenche seus dados.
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

// --- Função de Exibição ---
// Exibe os dados de todos os territórios cadastrados.
void exibirTerritorios(Territorio territorios[], int tamanho){
    printf("\n--- STATUS ATUAL DO MAPA ---\n");
    for(int i = 0; i < tamanho; i++){
        printf("Territorio %d:\n", i); // Usando índice para facilitar seleção
        printf("  Nome: %s\n", territorios[i].nome);
        printf("  Cor: %s\n", territorios[i].cor);
        printf("  Tropas: %d\n", territorios[i].tropas);
        printf("--------------------------------------\n");
    }
}

// --- Função de Ataque ---
// Simula uma batalha entre um território atacante e um defensor.
void atacar(Territorio* atacante, Territorio* defensor) {
    printf("\n--- INICIO DA BATALHA ---\n");
    printf("%s (%s) ataca %s (%s)!\n", atacante->nome, atacante->cor, defensor->nome, defensor->cor);

    // Simula a rolagem de dados de 6 lados
    int dadoAtaque = (rand() % 6) + 1;
    int dadoDefesa = (rand() % 6) + 1;

    printf("Dado do Atacante: %d\n", dadoAtaque);
    printf("Dado do Defensor: %d\n", dadoDefesa);

    // Compara os resultados dos dados
    if (dadoAtaque > dadoDefesa) {
        printf("VITORIA DO ATACANTE! O territorio %s foi conquistado.\n", defensor->nome);
        
        // Transfere a cor do exército para o território conquistado
        strcpy(defensor->cor, atacante->cor);

        // Metade das tropas do atacante se movem para o novo território
        // A divisão inteira garante que as tropas sejam divididas
        int tropasMovidas = atacante->tropas / 2;
        
        if(tropasMovidas < 1 && atacante->tropas > 1){
            tropasMovidas = 1; // Garante que pelo menos 1 tropa se mova, se possível
        }

        defensor->tropas = tropasMovidas;
        atacante->tropas -= tropasMovidas;

        printf("%s agora pertence a cor %s com %d tropas.\n", defensor->nome, defensor->cor, defensor->tropas);

    } else {
        printf("VITORIA DO DEFENSOR! O ataque foi repelido.\n");
        // O atacante perde uma tropa pela derrota
        if(atacante->tropas > 1){
           atacante->tropas--;
           printf("O atacante %s perdeu uma tropa e agora tem %d.\n", atacante->nome, atacante->tropas);
        } else {
           printf("O atacante %s nao tinha tropas suficientes para perder.\n", atacante->nome);
        }
    }
    printf("--- FIM DA BATALHA ---\n");
}


// --- Função de Liberação de Memória ---
// Libera a memória alocada dinamicamente para o mapa.
void liberarMemoria(Territorio* mapa) {
    printf("\nLiberando memoria alocada...\n");
    free(mapa);
}


// --- Função Principal ---
int main(){
    int numTerritorios = 0;
    Territorio *baseDados = NULL; // Ponteiro para o vetor de territórios

    // Inicializa o gerador de números aleatórios
    srand(time(NULL));

    // 1. Alocação Dinâmica de Territórios
    printf("Digite o numero total de territorios no mapa: ");
    scanf("%d", &numTerritorios);

    // Aloca memória usando malloc e verifica se a alocação foi bem-sucedida
    baseDados = (Territorio *) malloc(numTerritorios * sizeof(Territorio));
    if (baseDados == NULL) {
        printf("Erro: Falha na alocacao de memoria.\n");
        return 1; // Encerra o programa com código de erro
    }

    // Cadastro dos territórios
    for (int i = 0; i < numTerritorios; i++){
        printf("\nCadastro do Territorio %d de %d:\n", i + 1, numTerritorios);
        cadastrarTerritorio(&baseDados[i]); // Passa o endereço do elemento i
    }

    // Loop de Batalha
    char continuarAtacando = 's';
    while (continuarAtacando == 's' || continuarAtacando == 'S') {
        exibirTerritorios(baseDados, numTerritorios);

        int indiceAtacante, indiceDefensor;

        // Seleção do atacante
        printf("\nDigite o indice do territorio ATACANTE: ");
        scanf("%d", &indiceAtacante);

        // Seleção do defensor
        printf("Digite o indice do territorio DEFENSOR: ");
        scanf("%d", &indiceDefensor);
        
        // Validações
        if (indiceAtacante < 0 || indiceAtacante >= numTerritorios ||
            indiceDefensor < 0 || indiceDefensor >= numTerritorios) {
            printf("\nErro: Indice invalido. Tente novamente.\n");
            continue; // Pula para a próxima iteração do loop
        }

        if (strcmp(baseDados[indiceAtacante].cor, baseDados[indiceDefensor].cor) == 0) {
            printf("\nErro: Voce nao pode atacar um territorio da sua propria cor.\n");
            continue;
        }
        
        if (baseDados[indiceAtacante].tropas < 2) {
             printf("\nErro: Voce precisa de pelo menos 2 tropas para atacar.\n");
             continue;
        }

        // 2. Simulação de Ataque (usando ponteiros)
        atacar(&baseDados[indiceAtacante], &baseDados[indiceDefensor]);
        
        // 3. Exibição Pós-Ataque
        exibirTerritorios(baseDados, numTerritorios);

        printf("\nDeseja realizar outro ataque? (s/n): ");
        scanf(" %c", &continuarAtacando);
    }
    
    // 4. Gerenciamento de Memória
    liberarMemoria(baseDados);

    printf("Programa finalizado.\n");
    return 0;
}