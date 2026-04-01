#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "matriz.h"
#include "ag.h"

int main() {
    // y = ax + b
    float valor_a = 0.5;
    float valor_b = 2.3;

    printf("Funcao utilizada: f(x) = %.2fx + %.2f\n", valor_a, valor_b);

    FILE *f = fopen("input.dat", "r");

    if (f == NULL) {
        printf("Erro ao abrir input.dat\n");
        return 1;
    }

    int n, m, G;

    fscanf(f, "%d %d %d", &n, &m, &G);

    float *pontos_x = malloc(n * sizeof(float));
    float *pontos_y  = malloc(n * sizeof(float));
    if (pontos_x == NULL || pontos_y == NULL) {
        printf("Erro ao alocar memória para os pontos\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        fscanf(f, "%f %f", &pontos_x[i], &pontos_y[i]);
    }

    fclose(f);

    char matriz[LINHAS][COLUNAS];

    printf(COR_VERDE "\n. = reta original (%.2f x + %.2f)\n" COR_RESET, valor_a, valor_b);
    printf(COR_AZUL "o = pontos originais (dados de entrada)\n" COR_RESET);
    desenhar_matriz(matriz);
    plotar_funcao(matriz, valor_a, valor_b);
    plotar_pontos(matriz, pontos_x, pontos_y, n);
    imprimir_matriz(matriz);

    Individuo *populacao = malloc(m * sizeof(Individuo));
    if (populacao == NULL) {
        printf("Erro ao alocar memória para a população\n");
        free(pontos_x);
        free(pontos_y);
        return 1;
    }
    
    srand(44);
    inicializar_populacao(populacao, m);
    avaliar_populacao(populacao, m, pontos_x, pontos_y, n);

    FILE *out = fopen("output.dat", "w");
    if (out == NULL) {
        printf("Erro ao abrir output.dat\n");
        return 1;
    }

    int melhores[6];

    for (int i = 0; i < G; i++) {
        selecao_melhores(populacao, m, melhores, 6);
        crossover(populacao, m, melhores, pontos_x, pontos_y, n);
        mutacao(populacao, m);
        avaliar_populacao(populacao, m, pontos_x, pontos_y, n);
        selecao_melhores(populacao, m, melhores, 6);  
        float erro_melhor = calcular_erro(pontos_x, pontos_y, n, populacao[melhores[0]].a, populacao[melhores[0]].b);
        int largura_g = snprintf(NULL, 0, "%d", G - 1);
        int largura_f = snprintf(NULL, 0, "%.4f", /* max fitness */ 1.0f);
        int largura_e = snprintf(NULL, 0, "%.4f", /* max erro */ 999.9999f);
        int largura_a = snprintf(NULL, 0, "%.4f", /* max a */ (float)A_MAX);
        int largura_b = snprintf(NULL, 0, "%.4f", /* max b */ (float)B_MAX);
        fprintf(out, "| Geracao %*d:  Fitness = %*.4f   |   Erro = %*.4f   |   a = %*.4f   |   b = %*.4f   |\n", largura_g, i, largura_f, populacao[melhores[0]].fitness, largura_e, erro_melhor, largura_a, populacao[melhores[0]].a, largura_b, populacao[melhores[0]].b);
    }
    
    fclose(out);

    char matriz2[LINHAS][COLUNAS];
    desenhar_matriz(matriz2);
    plotar_funcao_char(matriz2, valor_a, valor_b, '.');          
    plotar_funcao_char(matriz2, populacao[melhores[0]].a, populacao[melhores[0]].b, '*');
    plotar_pontos(matriz2, pontos_x, pontos_y, n);
    printf(COR_VERDE "\n. = reta original (%.2f x + %.2f)\n" COR_RESET, valor_a, valor_b);
    printf(COR_VERMELHO "* = reta encontrada pelo AG (%.4f x + %.4f)\n" COR_RESET, populacao[melhores[0]].a, populacao[melhores[0]].b);
    printf(COR_AZUL "o = pontos originais (dados de entrada)\n" COR_RESET);
    imprimir_matriz(matriz2);
    
    free(pontos_x);
    free(pontos_y);
    free(populacao);

    return 0;
}