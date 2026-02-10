#include <stdio.h>
#include <string.h>

/**
 * Requisito: Criação da Struct
 * A struct 'Territorio' agrupa dados de diferentes tipos em uma única unidade lógica.
 */
struct Territorio {
    char nome[30];
    char cor[10];
    int tropas;
};

int main() {
    // Requisito: Declaração de vetor de structs para 5 territórios
    struct Territorio territorios[5];
    int i;

    printf("--- CADASTRO DE TERRITORIOS ---\n");
    printf("Siga as instrucoes para registrar os 5 dominios.\n\n");

    /**
     * Requisito: Entrada dos dados
     * Utiliza-se um laço 'for' para percorrer o vetor e preencher cada struct.
     */
    for (i = 0; i < 5; i++) {
        printf("Digite os dados do %do territorio:\n", i + 1);

        printf("Nome do territorio: ");
        // Usamos scanf com %[^\n] para ler nomes com espaços (ex: Mato Grosso)
        scanf(" %[^\n]s", territorios[i].nome);

        printf("Cor do exercito: ");
        scanf("%s", territorios[i].cor);

        printf("Quantidade de tropas: ");
        scanf("%d", &territorios[i].tropas);

        printf("-------------------------------\n");
    }

    /**
     * Requisito: Exibicao dos dados
     * Percorre o vetor exibindo as informações formatadas conforme os requisitos de usabilidade.
     */
    printf("\n--- RELATORIO DE TERRITORIOS CADASTRADOS ---\n");
    printf("%-20s | %-10s | %-6s\n", "NOME", "COR", "TROPAS");
    printf("----------------------------------------------------\n");

    for (i = 0; i < 5; i++) {
        printf("%-20s | %-10s | %d\n", 
                territorios[i].nome, 
                territorios[i].cor, 
                territorios[i].tropas);
    }

    return 0;
}