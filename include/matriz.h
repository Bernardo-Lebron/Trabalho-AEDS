#ifndef MATRIZ_H
#define MATRIZ_H

#define LINHAS 40
#define COLUNAS 90
#define X_MIN -22
#define X_MAX 22
#define Y_MIN -15
#define Y_MAX 15

void desenhar_matriz(char matriz[LINHAS][COLUNAS]);
void plotar_funcao(char matriz[LINHAS][COLUNAS], float valor_a, float valor_b);
void plotar_pontos(char matriz[LINHAS][COLUNAS], float *px, float *py, int n);
void imprimir_matriz(char matriz[LINHAS][COLUNAS]);

#endif // MATRIZ_H