#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Estrutura para os territórios
typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

// --- PROTÓTIPOS DAS FUNÇÕES ---
void atribuirMissao(char* destino, char* missoes[], int totalMissoes);
int verificarMissao(char* missao, Territorio* mapa, int tamanho, char* corJogador);
void atacar(Territorio* atacante, Territorio* defensor);
void exibirMapa(Territorio* mapa, int tamanho);
void liberarMemoria(Territorio* mapa, char* missao);

int main() {
    srand(time(NULL));

    int numTerritorios, i;
    char corJogador[10];

    // Vetor de strings com as missões pré-definidas
    char* bancoDeMissoes[] = {
        "Conquistar 3 territorios",
        "Dominar um territorio com mais de 5 tropas",
        "Eliminar tropas inimigas em uma batalha",
        "Expandir seu imperio para 4 territorios",
        "Manter o controle de 2 territorios estrategicos"
    };

    printf("--- WAR ESTRUTURADO: DESAFIO FINAL ---\n");
    printf("Quantos territorios o mapa tera? ");
    scanf("%d", &numTerritorios);

    // Alocação dinâmica do mapa e da string de missão
    Territorio* mapa = (Territorio*) malloc(numTerritorios * sizeof(Territorio));
    char* missaoJogador = (char*) malloc(100 * sizeof(char));

    if (!mapa || !missaoJogador) {
        printf("Erro de memoria!\n");
        return 1;
    }

    // Cadastro inicial
    for (i = 0; i < numTerritorios; i++) {
        printf("\nTerritorio %d - Nome: ", i);
        scanf(" %[^\n]s", mapa[i].nome);
        printf("Cor ocupante: ");
        scanf("%s", mapa[i].cor);
        printf("Tropas iniciais: ");
        scanf("%d", &mapa[i].tropas);
    }

    printf("\nQual a SUA cor de exercito? ");
    scanf("%s", corJogador);

    // Sorteio da missão individual
    atribuirMissao(missaoJogador, bancoDeMissoes, 5);
    printf("\n========================================");
    printf("\nSUA MISSAO SECRETA: %s", missaoJogador);
    printf("\n========================================\n");

    int jogoAtivo = 1;
    while (jogoAtivo) {
        exibirMapa(mapa, numTerritorios);
        
        int at, def;
        printf("\n--- TURNO DE ATAQUE ---\n");
        printf("ID do Atacante (-1 para desistir): ");
        scanf("%d", &at);
        if (at == -1) break;

        printf("ID do Defensor: ");
        scanf("%d", &def);

        // Validação de regras de negócio
        if (at >= 0 && at < numTerritorios && def >= 0 && def < numTerritorios) {
            if (strcmp(mapa[at].cor, corJogador) != 0) {
                printf("Erro: Voce so pode atacar com a cor %s!\n", corJogador);
            } else if (strcmp(mapa[at].cor, mapa[def].cor) == 0) {
                printf("Erro: Nao pode atacar seu proprio territorio!\n");
            } else {
                atacar(&mapa[at], &mapa[def]);
            }
        }

        // Verificação silenciosa de vitória
        if (verificarMissao(missaoJogador, mapa, numTerritorios, corJogador)) {
            printf("\n!!! PARABENS !!!\nVoce cumpriu sua missao: %s\n", missaoJogador);
            exibirMapa(mapa, numTerritorios);
            jogoAtivo = 0;
        }
    }

    liberarMemoria(mapa, missaoJogador);
    return 0;
}

// Passagem por referência para destino (ponteiro) e banco de missões
void atribuirMissao(char* destino, char* missoes[], int totalMissoes) {
    int indice = rand() % totalMissoes;
    strcpy(destino, missoes[indice]);
}

// Lógica de verificação baseada na descrição da missão
int verificarMissao(char* missao, Territorio* mapa, int tamanho, char* corJogador) {
    int contagem = 0;
    for (int i = 0; i < tamanho; i++) {
        if (strcmp(mapa[i].cor, corJogador) == 0) {
            contagem++;
            // Lógica para missão de tropas
            if (strstr(missao, "mais de 5 tropas") && mapa[i].tropas > 5) return 1;
        }
    }
    // Lógica para missões de quantidade de territórios
    if (strstr(missao, "3 territorios") && contagem >= 3) return 1;
    if (strstr(missao, "4 territorios") && contagem >= 4) return 1;
    
    return 0;
}

void atacar(Territorio* atacante, Territorio* defensor) {
    if (atacante->tropas <= 1) {
        printf("Tropas insuficientes para atacar!\n");
        return;
    }
    int dadoAt = (rand() % 6) + 1;
    int dadoDef = (rand() % 6) + 1;
    
    printf("Dados -> Atacante: %d | Defensor: %d\n", dadoAt, dadoDef);
    
    if (dadoAt > dadoDef) {
        printf("Vitoria! %s conquistado!\n", defensor->nome);
        strcpy(defensor->cor, atacante->cor);
        defensor->tropas = atacante->tropas / 2;
        atacante->tropas -= defensor->tropas;
    } else {
        printf("Derrota! O atacante perdeu 1 tropa.\n");
        atacante->tropas--;
    }
}

void exibirMapa(Territorio* mapa, int tamanho) {
    printf("\nID | TERRITORIO           | COR        | TROPAS");
    printf("\n---|----------------------|------------|-------");
    for (int i = 0; i < tamanho; i++) {
        printf("\n%d  | %-20s | %-10s | %d", i, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
    printf("\n");
}

void liberarMemoria(Territorio* mapa, char* missao) {
    free(mapa);
    free(missao);
}