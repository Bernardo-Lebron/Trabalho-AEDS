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

void selecao_melhores(Individuo *populacao, int m, int *indice1, int *indice2) {

    *indice1 = 0;
    *indice2 = 1;

    for (int i = 0; i < m; i++) {
        if (populacao[i].fitness > populacao[*indice1].fitness) {
            *indice2 = *indice1;
            *indice1 = i;
        } else if (populacao[i].fitness > populacao[*indice2].fitness) {
            *indice2 = i;
        }
    }
}

Individuo crossover(Individuo *populacao, int indice1, int indice2) {

    Individuo filho;

    filho.a = populacao[indice1].a;
    filho.b = populacao[indice2].b;
    filho.fitness = 0;

    return filho;
}

void mutacao(Individuo *filho) {

    float delta = ((float)rand() / RAND_MAX) * 2.0 - 1.0;
    float chance = (float)rand() / RAND_MAX;

    if (chance < TAXA_MUTACAO) {
        filho->a = filho->a + delta;
        filho->b = filho->b + delta;
    }
}

void substituir_pior(Individuo *populacao, int m, Individuo filho) {

    int pior = 0;

    for (int i = 0; i < m; i++) {
        if (populacao[i].fitness < populacao[pior].fitness) {
            pior = i;
        }
    }
    populacao[pior] = filho;
}