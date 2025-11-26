 #include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// --- Estruturas ---

// Estrutura para representar um território
typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

// --- Protótipos das Funções ---

// Funções do jogo original
void cadastrarTerritorio(Territorio *t);
void exibirTerritorios(Territorio territorios[], int tamanho);
void atacar(Territorio* atacante, Territorio* defensor);

// Novas funções para o sistema de missões
void atribuirMissao(char** destino, const char* missoes[], int totalMissoes);
void exibirMissao(const char* corJogador, const char* missao);
int verificarMissao(const char* missao, const char* corJogador, Territorio* mapa, int numTerritorios);
void liberarMemoria(Territorio* mapa, char* missaoJogador1, char* missaoJogador2);

// --- Função Principal ---
int main() {
    // Vetor com as descrições das missões
    const char* missoes[] = {
        "Conquistar 3 territorios no total.",
        "Eliminar todas as tropas da cor Vermelha.",
        "Eliminar todas as tropas da cor Azul.",
        "Manter 10 tropas em um unico territorio.",
        "Conquistar todos os territorios do mapa."
    };
    int totalMissoes = sizeof(missoes) / sizeof(missoes[0]);

    int numTerritorios = 0;
    Territorio *baseDados = NULL;

    // Ponteiros para as missões dos jogadores (alocadas dinamicamente)
    char *missaoJogador1 = NULL;
    char *missaoJogador2 = NULL;
    char corJogador1[10];
    char corJogador2[10];

    // Inicializa o gerador de números aleatórios
    srand(time(NULL));

    // --- Setup Inicial do Jogo ---
    printf("--- CONFIGURACAO INICIAL DO WAR AVENTUREIRO ---\n");
    printf("Digite a cor do Jogador 1: ");
    scanf(" %9[^\n]", corJogador1);
    printf("Digite a cor do Jogador 2: ");
    scanf(" %9[^\n]", corJogador2);

    printf("\nDigite o numero total de territorios no mapa: ");
    scanf("%d", &numTerritorios);

    // Alocação de memória para os territórios
    baseDados = (Territorio *) malloc(numTerritorios * sizeof(Territorio));
    if (baseDados == NULL) {
        printf("Erro: Falha na alocacao de memoria para o mapa.\n");
        return 1;
    }

    // Cadastro dos territórios
    for (int i = 0; i < numTerritorios; i++) {
        printf("\nCadastro do Territorio %d de %d:\n", i + 1, numTerritorios);
        cadastrarTerritorio(&baseDados[i]);
    }
    
    // Atribuição e exibição das missões
    printf("\n--- SORTEIO DAS MISSOES ESTRATEGICAS ---\n");
    atribuirMissao(&missaoJogador1, missoes, totalMissoes);
    atribuirMissao(&missaoJogador2, missoes, totalMissoes);

    exibirMissao(corJogador1, missaoJogador1);
    exibirMissao(corJogador2, missaoJogador2);
    printf("--------------------------------------------\n");


    // --- Loop Principal de Batalha ---
    char continuarAtacando = 's';
    while (continuarAtacando == 's' || continuarAtacando == 'S') {
        exibirTerritorios(baseDados, numTerritorios);

        int indiceAtacante, indiceDefensor;
        printf("\nDigite o indice do territorio ATACANTE: ");
        scanf("%d", &indiceAtacante);
        printf("Digite o indice do territorio DEFENSOR: ");
        scanf("%d", &indiceDefensor);
        
        // Validações
        if (indiceAtacante < 0 || indiceAtacante >= numTerritorios ||
            indiceDefensor < 0 || indiceDefensor >= numTerritorios) {
            printf("\nErro: Indice invalido. Tente novamente.\n");
            continue;
        }
        if (strcmp(baseDados[indiceAtacante].cor, baseDados[indiceDefensor].cor) == 0) {
            printf("\nErro: Voce nao pode atacar um territorio da sua propria cor.\n");
            continue;
        }
        if (baseDados[indiceAtacante].tropas < 2) {
             printf("\nErro: Voce precisa de pelo menos 2 tropas para atacar.\n");
             continue;
        }

        // Ataque
        char corAtacante[10];
        strcpy(corAtacante, baseDados[indiceAtacante].cor); // Salva a cor antes do ataque
        atacar(&baseDados[indiceAtacante], &baseDados[indiceDefensor]);
        
        // Verificação da missão
        int vitoria = 0;
        if (strcmp(corAtacante, corJogador1) == 0) {
            if (verificarMissao(missaoJogador1, corJogador1, baseDados, numTerritorios)) {
                printf("\n*** PARABENS, JOGADOR %s! Voce cumpriu sua missao e venceu o jogo! ***\n", corJogador1);
                vitoria = 1;
            }
        } else if (strcmp(corAtacante, corJogador2) == 0) {
            if (verificarMissao(missaoJogador2, corJogador2, baseDados, numTerritorios)) {
                printf("\n*** PARABENS, JOGADOR %s! Voce cumpriu sua missao e venceu o jogo! ***\n", corJogador2);
                vitoria = 1;
            }
        }

        if(vitoria) {
            break; // Encerra o loop do jogo
        }

        printf("\nDeseja realizar outro ataque? (s/n): ");
        scanf(" %c", &continuarAtacando);
    }
    
    // Gerenciamento de Memória
    liberarMemoria(baseDados, missaoJogador1, missaoJogador2);

    printf("\nPrograma finalizado.\n");
    return 0;
}


// --- Funções de Missão ---

/**
 * @brief Sorteia uma missão de um vetor e a atribui a um jogador.
 * A memória para a missão do jogador é alocada dinamicamente.
 * @param destino Ponteiro para o ponteiro que armazenará a missão.
 * @param missoes Vetor de strings com todas as missões disponíveis.
 * @param totalMissoes Número total de missões no vetor.
 */
void atribuirMissao(char** destino, const char* missoes[], int totalMissoes) {
    int indiceSorteado = rand() % totalMissoes;
    
    // Aloca memória para a string da missão (+1 para o caractere nulo)
    *destino = (char*) malloc(strlen(missoes[indiceSorteado]) + 1);
    if (*destino == NULL) {
        printf("Erro critico: falha ao alocar memoria para a missao!\n");
        exit(1); // Encerra o programa em caso de falha grave
    }
    
    // Copia a missão sorteada para o destino
    strcpy(*destino, missoes[indiceSorteado]);
}

/**
 * @brief Exibe a missão atribuída a um jogador.
 * @param corJogador A cor que identifica o jogador.
 * @param missao A string da missão a ser exibida.
 */
void exibirMissao(const char* corJogador, const char* missao) {
    printf("Jogador %s, sua missao e: \"%s\"\n", corJogador, missao);
}

/**
 * @brief Verifica se a condição de vitória de uma missão foi atingida.
 * @param missao A string da missão do jogador.
 * @param corJogador A cor do jogador.
 * @param mapa Ponteiro para o vetor de territórios.
 * @param numTerritorios Número total de territórios.
 * @return 1 se a missão foi cumprida, 0 caso contrário.
 */
int verificarMissao(const char* missao, const char* corJogador, Territorio* mapa, int numTerritorios) {
    // Lógica para "Conquistar 3 territorios no total."
    if (strcmp(missao, "Conquistar 3 territorios no total.") == 0) {
        int contagem = 0;
        for (int i = 0; i < numTerritorios; i++) {
            if (strcmp(mapa[i].cor, corJogador) == 0) {
                contagem++;
            }
        }
        return contagem >= 3;
    }
    
    // Lógica para "Eliminar todas as tropas da cor Vermelha."
    if (strcmp(missao, "Eliminar todas as tropas da cor Vermelha.") == 0) {
        for (int i = 0; i < numTerritorios; i++) {
            if (strcmp(mapa[i].cor, "Vermelha") == 0) {
                return 0; // Ainda existe um território vermelho
            }
        }
        return 1; // Nenhum território vermelho encontrado
    }

    // Lógica para "Eliminar todas as tropas da cor Azul."
    if (strcmp(missao, "Eliminar todas as tropas da cor Azul.") == 0) {
        for (int i = 0; i < numTerritorios; i++) {
            if (strcmp(mapa[i].cor, "Azul") == 0) {
                return 0; // Ainda existe um território azul
            }
        }
        return 1; // Nenhum território azul encontrado
    }
    
    // Lógica para "Manter 10 tropas em um unico territorio."
    if (strcmp(missao, "Manter 10 tropas em um unico territorio.") == 0) {
        for (int i = 0; i < numTerritorios; i++) {
            if (strcmp(mapa[i].cor, corJogador) == 0 && mapa[i].tropas >= 10) {
                return 1; // Missão cumprida
            }
        }
        return 0;
    }
    
    // Lógica para "Conquistar todos os territorios do mapa."
    if (strcmp(missao, "Conquistar todos os territorios do mapa.") == 0) {
        for (int i = 0; i < numTerritorios; i++) {
            if (strcmp(mapa[i].cor, corJogador) != 0) {
                return 0; // Encontrou um território que não é do jogador
            }
        }
        return 1; // Todos os territórios pertencem ao jogador
    }

    return 0; // Nenhuma condição de missão foi atendida
}


// --- Funções Originais do Jogo (sem modificação) ---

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
    printf("\n--- STATUS ATUAL DO MAPA ---\n");
    for(int i = 0; i < tamanho; i++){
        printf("Territorio %d:\n", i);
        printf("  Nome: %s\n", territorios[i].nome);
        printf("  Cor: %s\n", territorios[i].cor);
        printf("  Tropas: %d\n", territorios[i].tropas);
        printf("--------------------------------------\n");
    }
}

void atacar(Territorio* atacante, Territorio* defensor) {
    printf("\n--- INICIO DA BATALHA ---\n");
    printf("%s (%s) ataca %s (%s)!\n", atacante->nome, atacante->cor, defensor->nome, defensor->cor);

    int dadoAtaque = (rand() % 6) + 1;
    int dadoDefesa = (rand() % 6) + 1;

    printf("Dado do Atacante: %d\n", dadoAtaque);
    printf("Dado do Defensor: %d\n", dadoDefesa);

    if (dadoAtaque > dadoDefesa) {
        printf("VITORIA DO ATACANTE! O territorio %s foi conquistado.\n", defensor->nome);
        strcpy(defensor->cor, atacante->cor);
        int tropasMovidas = atacante->tropas / 2;
        if(tropasMovidas < 1 && atacante->tropas > 1){
            tropasMovidas = 1;
        }
        defensor->tropas = tropasMovidas;
        atacante->tropas -= tropasMovidas;
        printf("%s agora pertence a cor %s com %d tropas.\n", defensor->nome, defensor->cor, defensor->tropas);
    } else {
        printf("VITORIA DO DEFENSOR! O ataque foi repelido.\n");
        if(atacante->tropas > 1){
           atacante->tropas--;
           printf("O atacante %s perdeu uma tropa e agora tem %d.\n", atacante->nome, atacante->tropas);
        } else {
           printf("O atacante %s nao tinha tropas suficientes para perder.\n", atacante->nome);
        }
    }
    printf("--- FIM DA BATALHA ---\n");
}

/**
 * @brief Libera toda a memória alocada dinamicamente (mapa e missões).
 * @param mapa Ponteiro para o vetor de territórios.
 * @param missaoJogador1 Ponteiro para a missão do jogador 1.
 * @param missaoJogador2 Ponteiro para a missão do jogador 2.
 */
void liberarMemoria(Territorio* mapa, char* missaoJogador1, char* missaoJogador2) {
    printf("\nLiberando memoria alocada...\n");
    free(mapa);
    free(missaoJogador1);
    free(missaoJogador2);
    printf("Memoria liberada com sucesso.\n");
}