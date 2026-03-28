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

    float pontos_x[n], pontos_y[n];

    for (int i = 0; i < n; i++) {
        fscanf(f, "%f %f", &pontos_x[i], &pontos_y[i]);
    }

    fclose(f);

    char matriz[LINHAS][COLUNAS];

    desenhar_matriz(matriz);
    plotar_funcao(matriz, valor_a, valor_b);
    plotar_pontos(matriz, pontos_x, pontos_y, n);
    imprimir_matriz(matriz);

    Individuo populacao[m];
    
    srand(time(NULL));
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
        fprintf(out, "| Geracao %d:  Fitness=%.4f   |   Erro=%.4f   |   a=%.4f   |   b=%.4f   |\n", i, populacao[melhores[0]].fitness, erro_melhor, populacao[melhores[0]].a, populacao[melhores[0]].b);
    }
    fclose(out);
    
    return 0;
}