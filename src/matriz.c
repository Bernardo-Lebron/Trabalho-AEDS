#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "matriz.h"

void desenhar_matriz(char matriz[LINHAS][COLUNAS]) {
    
    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
            matriz[i][j] = ' ';
        }
    }

    for (int i = 0; i < COLUNAS; i++) {
        matriz[19][i] = '-';
    }

    for (int j = 0; j < LINHAS; j++) {
        matriz[j][44] = '|';
    }

    matriz[19][44] = '+';
}

void plotar_funcao(char matriz[LINHAS][COLUNAS], float a, float b) {

    for (float x = X_MIN; x <= X_MAX; x += 0.1f) {

        float y = a * x + b;

        // Converte coordenadas (x, y) para índices da matriz
        int col = (int)((x - X_MIN) * (COLUNAS - 1) / (X_MAX - X_MIN) + 0.5f); 
        int lin = (int)((Y_MAX - y) * (LINHAS - 1) / (Y_MAX - Y_MIN) + 0.5f); 

        if (lin >= 0 && lin < LINHAS && col >= 0 && col < COLUNAS) {
            matriz[lin][col] = '.';
        }
    }
}

void plotar_pontos(char matriz[LINHAS][COLUNAS], float *px, float *py, int n) {

    for (int i = 0; i < n; i++) {
        // Converte coordenadas (px[i], py[i]) para índices da matriz
        int col = (int)((px[i] - X_MIN) * ((COLUNAS - 1) / (float)(X_MAX - X_MIN))); 
        int lin = (int)((Y_MAX - py[i]) * ((LINHAS - 1) / (float)(Y_MAX - Y_MIN))); 

        if (lin >= 0 && lin < LINHAS && col >= 0 && col < COLUNAS) {
            matriz[lin][col] = 'o';
        }
    }
}

void plotar_funcao_char(char matriz[LINHAS][COLUNAS], float a, float b, char simbolo) {

    for (float x = X_MIN; x <= X_MAX; x += 0.1f) {
        float y = a * x + b; 
        int col = (int)((x - X_MIN) * (COLUNAS - 1) / (X_MAX - X_MIN) + 0.5f);
        int lin = (int)((Y_MAX - y) * (LINHAS - 1) / (Y_MAX - Y_MIN) + 0.5f);
        if (lin >= 0 && lin < LINHAS && col >= 0 && col < COLUNAS) {
            matriz[lin][col] = simbolo;
        }
    }
}

void imprimir_matriz(char matriz[LINHAS][COLUNAS]) {
    
    int lin_zero = 19;

    for (int i = 0; i < LINHAS; i++) {
        float y = Y_MAX - i * ((float)(Y_MAX - Y_MIN) / (LINHAS - 1));

        if ((i - lin_zero) % 2 == 0){
            printf("%4.0f ", y);
        } else {
            printf("     ");
        }
        
        // Imprime cada caractere da linha com a cor correspondente
        for (int j = 0; j < COLUNAS; j++) {
            char c = matriz[i][j];
            if (c == '.') {
                printf(COR_VERDE "%c" COR_RESET, c);
            } else if (c == '*') {
                printf(COR_VERMELHO "%c" COR_RESET, c);
            } else if (c == 'o') {
                printf(COR_AZUL "%c" COR_RESET, c);
            } else {
                printf("%c", c);
            }
        }
        printf("\n"); 
    }

    printf("     ");
    int ultima_col = 0;
    // Imprime os rótulos do eixo x a cada 5 unidades
    for (int x = X_MIN; x <= X_MAX; x++) {
        if (x % 5 == 0) {
            int col = (int)((x - X_MIN) * ((COLUNAS - 1) / (float)(X_MAX - X_MIN)));
            char buf[8]; 
            int len = snprintf(buf, sizeof(buf), "%d", x);
            int pos = col - len / 2;
            int espacos = pos - ultima_col;
            if (espacos > 0) {
                printf("%*s", espacos, "");
            }
            printf("%s", buf); 
            ultima_col = pos + len; 
        }
    }
    printf("\n");
}