#ifndef AG_H
#define AG_H

#define A_MIN -5.0
#define A_MAX  5.0
#define B_MIN -10.0
#define B_MAX  10.0

typedef struct {
    float a;
    float b;
    float fitness;
} Individuo;

float calcular_erro(float *pontos_x, float *pontos_y, int n, float a, float b);
float calcular_fitness(float erro);
void inicializar_populacao(Individuo *populacao, int m);
void avaliar_populacao(Individuo *populacao, int m, float *pontos_x, float *pontos_y, int n);


#endif // AG_H