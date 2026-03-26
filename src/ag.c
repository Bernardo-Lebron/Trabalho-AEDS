#include <stdlib.h>
#include <math.h>
#include "ag.h"

float calcular_erro(float *pontos_x, float *pontos_y, int n, float a, float b) {

    float soma = 0;

    for (int i = 0; i < n ; i++) {

        float previsto = a * pontos_x[i] + b;
        float diferenca = pontos_y[i] - previsto;

        soma = soma + fabs(diferenca);

    }
     
    return soma / n;
}

float calcular_fitness(float erro) {
    return 1.0 / (1.0 + erro);
}

void inicializar_populacao(Individuo *populacao, int m) {

    for (int i = 0; i < m; i++) {
        populacao[i].a = A_MIN + ((float)rand() / RAND_MAX) * (A_MAX - A_MIN);
        populacao[i].b = B_MIN + ((float)rand() / RAND_MAX) * (B_MAX - B_MIN);
        populacao[i].fitness = 0;
    }

}

void avaliar_populacao(Individuo *populacao, int m, float *pontos_x, float *pontos_y, int n) {

    for (int i = 0; i < m; i++) {
        float erro = calcular_erro(pontos_x, pontos_y, n, populacao[i].a, populacao[i].b);
        populacao[i].fitness = calcular_fitness(erro);
    }
    
}