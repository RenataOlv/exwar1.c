#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Definição da Struct Territorio
typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

// Protótipos das funções (Modularização)
void cadastrarTerritorios(Territorio* mapa, int quantidade);
void exibirMapa(Territorio* mapa, int quantidade);
void atacar(Territorio* atacante, Territorio* defensor);
void liberarMemoria(Territorio* mapa);

int main() {
    int numTerritorios;
    int idxAtacante, idxDefensor;

    // Inicializa a semente de números aleatórios
    srand(time(NULL));

    printf("--- BEM-VINDO AO WAR ESTRUTURADO (AVENTUREIRO) ---\n");
    printf("Quantos territorios deseja cadastrar? ");
    scanf("%d", &numTerritorios);

    // REQUISITO: Alocação dinâmica de memória usando malloc
    Territorio* mapa = (Territorio*) malloc(numTerritorios * sizeof(Territorio));

    if (mapa == NULL) {
        printf("Erro ao alocar memoria!\n");
        return 1;
    }

    cadastrarTerritorios(mapa, numTerritorios);

    int jogando = 1;
    while (jogando) {
        exibirMapa(mapa, numTerritorios);

        printf("\n--- FASE DE ATAQUE ---\n");
        printf("Escolha o indice do territorio ATACANTE (0 a %d) ou -1 para sair: ", numTerritorios - 1);
        scanf("%d", &idxAtacante);

        if (idxAtacante == -1) break;

        printf("Escolha o indice do territorio DEFENSOR (0 a %d): ", numTerritorios - 1);
        scanf("%d", &idxDefensor);

        // Validação: Não pode atacar a si mesmo ou a própria cor
        if (idxAtacante == idxDefensor || strcmp(mapa[idxAtacante].cor, mapa[idxDefensor].cor) == 0) {
            printf("\nAtaque invalido! Voce nao pode atacar seus proprios territorios.\n");
        } else {
            // REQUISITO: Uso de ponteiros para a função de ataque
            atacar(&mapa[idxAtacante], &mapa[idxDefensor]);
        }
    }

    liberarMemoria(mapa);
    printf("\nSistema encerrado. Memoria liberada.\n");
    return 0;
}

// Função para cadastrar os dados iniciais
void cadastrarTerritorios(Territorio* mapa, int quantidade) {
    for (int i = 0; i < quantidade; i++) {
        printf("\nCadastro do Territorio %d:\n", i);
        printf("Nome: ");
        scanf(" %[^\n]s", mapa[i].nome);
        printf("Cor do exercito: ");
        scanf("%s", mapa[i].cor);
        printf("Quantidade de tropas: ");
        scanf("%d", &mapa[i].tropas);
    }
}

// Função para exibir o status atual de todos os territórios
void exibirMapa(Territorio* mapa, int quantidade) {
    printf("\n%-4s | %-20s | %-10s | %-6s\n", "ID", "TERRITORIO", "COR", "TROPAS");
    printf("----------------------------------------------------------\n");
    for (int i = 0; i < quantidade; i++) {
        printf("%-4d | %-20s | %-10s | %-6d\n", i, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
}

// REQUISITO: Função de ataque utilizando ponteiros e números aleatórios
void atacar(Territorio* atacante, Territorio* defensor) {
    if (atacante->tropas < 2) {
        printf("\nO atacante precisa de pelo menos 2 tropas para iniciar um ataque!\n");
        return;
    }

    int dadoAtacante = (rand() % 6) + 1;
    int dadoDefensor = (rand() % 6) + 1;

    printf("\nBatalha: %s (%d) vs %s (%d)\n", atacante->nome, dadoAtacante, defensor->nome, dadoDefensor);

    if (dadoAtacante > dadoDefensor) {
        printf("VITORIA DO ATACANTE! %s conquistou %s!\n", atacante->nome, defensor->nome);
        
        // Atualização de dados: muda a cor e transfere metade das tropas
        strcpy(defensor->cor, atacante->cor);
        defensor->tropas = atacante->tropas / 2;
        atacante->tropas -= defensor->tropas;
    } else {
        printf("O DEFENSOR RESISTIU! %s perdeu 1 tropa.\n", atacante->nome);
        atacante->tropas--;
    }
}

// REQUISITO: Liberação de memória
void liberarMemoria(Territorio* mapa) {
    free(mapa);
}