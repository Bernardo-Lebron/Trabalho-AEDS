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

void selecao_melhores(Individuo *populacao, int m, int *melhores, int k) {
    
    int selecionados[m];
    for (int i = 0; i < m; i++) {
        selecionados[i] = 0;
    }

    for (int i = 0; i < k; i++) {
        int melhor_atual = -1;
        for (int j = 0; j < m; j++) {
            if (selecionados[j] == 0) {
                if (melhor_atual == -1 || populacao[j].fitness > populacao[melhor_atual].fitness) {
                    melhor_atual = j;
                }       
            }
        }   
        melhores[i] = melhor_atual;
        selecionados[melhor_atual] = 1;
    }   
}

void crossover(Individuo *populacao, int m, int *melhores, float *pontos_x, float *pontos_y, int n) {

    Individuo filho;
    int pai1, pai2;

    for (int i = 0; i < 6; i+=2) {
        pai1 = melhores[i];
        pai2 = melhores[i+1];
        filho.a = populacao[pai1].a;
        filho.b = populacao[pai2].b;
        filho.fitness = calcular_fitness(calcular_erro(pontos_x, pontos_y, n, filho.a, filho.b));

        int pior = 0;
        for (int j = 0; j < m; j++)
            if (populacao[j].fitness < populacao[pior].fitness)
                pior = j;

        if (filho.fitness > populacao[pior].fitness)
            substituir_pior(populacao, m, filho);
    }
}

void mutacao(Individuo *populacao, int m) {
    float chance = (float)rand() / RAND_MAX;

    if (chance < TAXA_MUTACAO) {
        int indice = rand() % m; 
        float delta = ((float)rand() / RAND_MAX) * 2.0f - 1.0f;
        int onde = rand() % 2;

        if (onde == 0) {
            populacao[indice].a += delta;
            if (populacao[indice].a > A_MAX) {
                populacao[indice].a = A_MAX;
            } else if (populacao[indice].a < A_MIN) {
                populacao[indice].a = A_MIN;
            }
        } else {
            populacao[indice].b += delta;
            if (populacao[indice].b > B_MAX) {
                populacao[indice].b = B_MAX;
            } else if (populacao[indice].b < B_MIN) {
                populacao[indice].b = B_MIN;
            }    
        }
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