# Algoritmo Genético para Ajuste de Função Linear

Implementação de um Algoritmo Genético simplificado para ajuste de parâmetros de uma função linear `y = ax + b` 
a um conjunto de pontos fornecidos como entrada. Trabalho de aquecimento da disciplina de Algoritmos e Estruturas de Dados I — CEFET-MG.

&nbsp;

## 📋 Sumário

- O que é um Algoritmo Genético?
- Estrutura do Projeto
- Objetivos
- Descrição do Problema
- Estrutura de Dados
- Etapas do Algoritmo
- Análise de Complexidade
- Formato de Entrada e Saída
- Compilação e Execução
- Experimentos e Resultados
- Discussão sobre o Comportamento 
- Limitações do Programa
- Considerações Finais

&nbsp;

## 🤔 O que é um Algoritmo Genético?

Algoritmos Genéticos (AG) pertencem à classe das meta-heurísticas de busca e otimização, inspirados nos princípios da seleção natural. A ideia central é manter uma população de soluções candidatas que evoluem ao longo de gerações, combinando as melhores soluções e introduzindo variações aleatórias para explorar o espaço de busca.

Cada solução candidata é chamada de indivíduo, e sua qualidade é medida por uma função de fitness — quanto maior o fitness, melhor a solução. A cada geração, os melhores indivíduos são selecionados para gerar novos indivíduos via crossover (combinação de parâmetros) e mutação (variação aleatória), substituindo os piores da população.

Neste trabalho, o foco não está na teoria evolutiva em si, mas na forma como os conceitos de vetores, ponteiros, structs e modularização em C são aplicados para implementar esse processo de forma eficiente.

&nbsp;

## 📂 Estrutura do Projeto

```
.
├── src/
│   ├── main.c       # Ponto de entrada, leitura de dados e ciclo evolutivo
│   ├── ag.c         # Implementação das funções do algoritmo genético
│   └── matriz.c     # Visualização gráfica no terminal
├── include/
│   ├── ag.h         # Declarações, structs e constantes do AG
│   └── matriz.h     # Declarações e constantes da visualização
├── input.dat        # Arquivo de entrada com os dados
├── output.dat       # Arquivo de saída gerado a cada execução
└── Makefile         # Script de compilação
```

&nbsp;

## 🎯 Objetivos

O objetivo deste projeto é aplicar um algoritmo genético para encontrar os coeficientes de uma reta que melhor se ajusta a um conjunto de pontos amostrais. Para isso, o algoritmo busca minimizar o erro entre os valores reais e os valores estimados pela função linear, utilizando processos evolutivos como seleção, cruzamento e mutação.

Além da análise do comportamento do algoritmo, o projeto também tem como objetivo aplicar e consolidar recursos da linguagem C, como **estruturas (`struct`)**, **ponteiros**, **alocação dinâmica de memória**, **funções modulares**, **vetores** e **manipulação de arquivos**, reforçando conceitos fundamentais de programação.

&nbsp;

## 🧩 Descrição do Problema

Dado um conjunto de pontos ``D = {(x1,y1), (x2,y2), ..., (xn,yn)}``,  o objetivo é encontrar os parâmetros ``a`` (coeficiente angular) e ``b`` (coeficiente linear) de uma reta da forma ``ŷ = ax + b`` que melhor se ajuste a esses pontos.

Cada indivíduo da população representa uma reta candidata, definida por um par **(a, b)**. A qualidade de cada solução é avaliada por meio do **Erro Absoluto Médio (MAE)**, calculado pela expressão:

```
MAE = (1/n) * Σ |yi - (a*xi + b)|
```

O MAE foi escolhido por fornecer uma medida clara e proporcional da diferença entre os valores reais e os valores estimados pela reta, permitindo avaliar com precisão a qualidade do ajuste.

O valor obtido pelo MAE é então utilizado no cálculo da função de fitness, responsável por determinar a aptidão de cada indivíduo na população:

```
fitness = 1.0 / (1.0 + MAE)
```

Dessa forma, quanto menor o valor do erro, maior será o fitness do indivíduo, aumentando suas chances de ser selecionado nas próximas gerações.

&nbsp;

## 💿 Estruturas de Dados

### Indivíduo

Cada solução candidata é representada pela seguinte estrutura:

```c
typedef struct {
    float a;        // coeficiente angular
    float b;        // coeficiente linear
    float fitness;  // qualidade da solução (calculada a partir do erro)
} Individuo;
```

### População

A população é um vetor de m indivíduos alocado dinamicamente:

```c
Individuo *populacao = malloc(m * sizeof(Individuo));
```

Cada posição do vetor armazena os parâmetros a e b e o valor de fitness correspondente, equivalendo a uma linha de uma matriz m × 2 com vetor auxiliar de fitness integrado.

### Conjunto de pontos

Os pontos de entrada são armazenados em dois vetores alocados dinamicamente:

```c
float *pontos_x = malloc(n * sizeof(float));
float *pontos_y = malloc(n * sizeof(float));
```

&nbsp;

## 📝 Etapas do Algoritmo

A SER IMPLEMENTADA

&nbsp;

## 📊 Análise de Complexidade

| Função                  | Complexidade | Justificativa                                                          |
|-------------------------|:------------:|------------------------------------------------------------------------|
| `calcular_erro`         | O(n)         | Percorre todos os `n` pontos uma vez                                   |
| `avaliar_populacao`     | O(m·n)       | Chama `calcular_erro` para cada um dos `m` indivíduos                  |
| `selecao_melhores`      | O(k·m)       | Para cada um dos `k` melhores, percorre toda a população               |
| `crossover`             | O(k·m)       | Gera até `k/2` filhos; cada inserção localiza o pior em O(m)           |
| `mutacao`               | O(1)         | Altera um único indivíduo por operação                                 |
| `substituir_pior`       | O(m)         | Percorre a população para achar o pior                                 |
| **Ciclo por geração**   | **O(m·n)**   | Dominado pela avaliação da população                                   |
| **Total (G gerações)**  | **O(G·m·n)** | G repetições do ciclo completo                                         |

Para os parâmetros padrão (`G = 500`, `m = 20`, `n = 30`), o total é de aproximadamente **300.000 operações**, resultando em tempo de execução de frações de segundo.

O crescimento do algoritmo é linear em relação a cada parâmetro. Assim, dobrar o número de gerações (`G`), o tamanho da população (`m`) ou a quantidade de pontos (`n`) implica, aproximadamente, dobrar o tempo de execução. Configurações como `G = 100000` ou `m = 1000` podem resultar em execuções significativamente mais lentas, pois a complexidade escala diretamente com esses valores.

&nbsp;

## 📥 Formato de Entrada e Saída

### Entrada — `input.dat`

```
n m G
x₁ y₁
x₂ y₂
...
xₙ yₙ
```

| Campo | Descrição                                 |
|-------|-------------------------------------------|
| `n`   | Número de pontos do conjunto de dados     |
| `m`   | Tamanho da população                      |
| `G`   | Número de gerações                        |

**Exemplo (`input.dat` utilizado):**

```
30 20 500
-20 -7.8
-18 -6.6
...
```

A reta alvo utilizada nos testes foi `f(x) = 0.50x + 2.30`.

### Saída — `output.dat`

A cada geração, é registrada uma linha com os dados do melhor indivíduo:

```
| Geracao   0:  Fitness = 0.3421   |   Erro = 1.9230   |   a = 1.2341   |   b = -3.1200   |
| Geracao   1:  Fitness = 0.4102   |   Erro = 1.4372   |   a = 0.8910   |   b =  1.4500   |
...
| Geracao 499:  Fitness = 0.9871   |   Erro = 0.0131   |   a = 0.5003   |   b =  2.2987   |
```

### Saída Visual — Terminal

O programa imprime dois gráficos ASCII coloridos no terminal:



1. **Antes da evolução:** os pontos de entrada `o` (azul) e a reta original `.` (verde)
<img width="600" height="500" alt="Captura de tela de 2026-04-01 09-53-53" src="https://github.com/user-attachments/assets/f0888c46-1ca2-424b-903a-c4380e430dfb" />


3. **Após a evolução:** a reta original `.` (verde), a reta encontrada pelo AG `*` (vermelho) e os pontos `o` (azul)

<img width="600" height="500" alt="Captura de tela de 2026-04-01 09-54-28" src="https://github.com/user-attachments/assets/81b0e571-2c41-482c-abb6-edac561328d9" />

&nbsp;

## 🔧 Compilação e Execução


> ⚠️ **Requisito:** ambiente Linux (Ubuntu ou Zorin). Necessário ter `gcc` e `make` instalados.

Os exemplos disponibilizados possuem um arquivo Makefile que realiza todo o procedimento de compilação e execução. Para tanto, temos as seguintes diretrizes de execução:

| Comando                |  Função                                                                                           |                     
| -----------------------| ------------------------------------------------------------------------------------------------- |
|  `make clean`          | Remove os arquivos objeto (`.o`) e o executável gerados na última compilação                      |
|  `make`                | Executa a compilação do programa utilizando o gcc, gerando os arquivos objeto e o executável      |
|  `make run`            | Executa o programa após a compilação                                                              |

&nbsp;


## 🧪 Experimentos e Resultados

&nbsp;

## 📈 Discussão sobre o Comportamento do Erro

&nbsp;

## ⛔ Limitações do Programa

&nbsp;

## 🏁 Considerações Finais

