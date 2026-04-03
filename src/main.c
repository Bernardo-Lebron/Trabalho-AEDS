#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "matriz.h"
#include "ag.h"

int main() {
    // y = ax + b
    float valor_a = 0.5;
    float valor_b = 2.3;

    printf("\nFuncao utilizada: f(x) = %.2fx + %.2f\n", valor_a, valor_b);

    FILE *f = fopen("input.dat", "r");

    if (f == NULL) {
        printf("Erro ao abrir input.dat\n");
        return 1;
    }

    int n, m, G;

    fscanf(f, "%d %d %d", &n, &m, &G); // Leitura dos parâmetros do input.dat

    float *pontos_x = malloc(n * sizeof(float)); // Alocação dinâmica para os pontos x
    float *pontos_y  = malloc(n * sizeof(float)); // Alocação dinâmica para os pontos y

    if (pontos_x == NULL || pontos_y == NULL) {
        printf("Erro ao alocar memória para os pontos\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        fscanf(f, "%f %f", &pontos_x[i], &pontos_y[i]);
    }

    fclose(f);

    char matriz[LINHAS][COLUNAS];

    // Imprime a matriz com a função original e os pontos
    printf(COR_VERDE "\n. = reta original (%.2f x + %.2f)\n" COR_RESET, valor_a, valor_b);
    printf(COR_AZUL "o = pontos originais (dados de entrada)\n" COR_RESET);
    desenhar_matriz(matriz);
    plotar_funcao(matriz, valor_a, valor_b);
    plotar_pontos(matriz, pontos_x, pontos_y, n);
    imprimir_matriz(matriz);

    Individuo *populacao = malloc(m * sizeof(Individuo)); // Alocação dinâmica para a população

    if (populacao == NULL) {
        printf("Erro ao alocar memória para a população\n");
        free(pontos_x);
        free(pontos_y);
        return 1;
    }
    
    srand(44); // Semente fixa para resultados reproduzíveis

    inicializar_populacao(populacao, m);
    avaliar_populacao(populacao, m, pontos_x, pontos_y, n);

    FILE *out = fopen("output.dat", "w");
    if (out == NULL) {
        printf("Erro ao abrir output.dat\n");
        return 1;
    }

    int melhores[6]; 

    // Loop principal do AG
    for (int i = 0; i < G; i++) {
        selecao_melhores(populacao, m, melhores, 6);
        crossover(populacao, m, melhores, pontos_x, pontos_y, n);
        mutacao(populacao, m);
        avaliar_populacao(populacao, m, pontos_x, pontos_y, n);
        selecao_melhores(populacao, m, melhores, 6);  
        float erro_melhor = calcular_erro(pontos_x, pontos_y, n, populacao[melhores[0]].a, populacao[melhores[0]].b);
        fprintf(out, "| Geracao %3d | Fitness = %.4f | Erro = %.4f | a = %.4f | b = %.4f |\n", i, populacao[melhores[0]].fitness, erro_melhor, populacao[melhores[0]].a, populacao[melhores[0]].b);
    }
    
    fclose(out);

    char matriz2[LINHAS][COLUNAS];

    // Imprime a matriz com a função original, a função encontrada pelo AG e os pontos
    printf(COR_VERDE "\n. = reta original (%.2f x + %.2f)\n" COR_RESET, valor_a, valor_b);
    printf(COR_VERMELHO "* = reta encontrada pelo AG (%.4f x + %.4f)\n" COR_RESET, populacao[melhores[0]].a, populacao[melhores[0]].b);
    printf(COR_AZUL "o = pontos originais (dados de entrada)\n" COR_RESET);
    desenhar_matriz(matriz2);
    plotar_funcao_char(matriz2, valor_a, valor_b, '.');          
    plotar_funcao_char(matriz2, populacao[melhores[0]].a, populacao[melhores[0]].b, '*');
    plotar_pontos(matriz2, pontos_x, pontos_y, n);

    imprimir_matriz(matriz2);
    
    free(pontos_x);
    free(pontos_y);
    free(populacao);

    return 0;
}