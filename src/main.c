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

    float erro = calcular_erro(pontos_x, pontos_y, n, valor_a, valor_b);
    calcular_fitness(erro);

    Individuo populacao[m];
    
    srand(time(NULL));
    inicializar_populacao(populacao, m);
    avaliar_populacao(populacao, m, pontos_x, pontos_y, n);


    return 0;
}