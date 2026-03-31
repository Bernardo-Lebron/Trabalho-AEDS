# Algoritmo Genético para Ajuste de Função Linear

Implementação de um Algoritmo Genético (AG) simplificado para ajuste de parâmetros de uma função linear y = ax + b 
a um conjunto de pontos fornecidos como entrada. Trabalho de aquecimento da disciplina de Algoritmos e Estruturas de Dados I — CEFET-MG.

## 📋 Sumário

- Objetivos e Motivação
- Descrição do Problema
- Estruturas de Dados
- Etapas do Algoritmo
- Análise de Complexidade
- Estrutura do Projeto
- Formato de Entrada e Saída
- Compilação e Execução
- Experimentos e Resultados
- Discussão sobre o Comportamento do Erro
- Considerações Finais

## 🎯 Objetivos e Motivação

<p>O objetivo deste trabalho é implementar um Algoritmo Genético (AG) simplificado capaz de estimar os parâmetros <code>a</code> e <code>b</code> de uma
função linear <code> ŷ = ax + b </code>, encontrando a reta que melhor se ajusta a um conjunto de pontos bidimensionais fornecidos como entrada.
</p>
<p>Cada indivíduo da população representa uma solução candidata — uma combinação de (a, b) avaliada pelo Erro Médio Absoluto (MAE) em
relação aos pontos reais. Ao longo das gerações, as soluções são selecionadas, recombinadas e mutadas, simulando um processo 
evolutivo que conduz a população a retas cada vez mais próximas da ideal.
</p>
<p>Além do objetivo computacional, o projeto aplica na prática conceitos centrais da disciplina: alocação dinâmica de memória, 
modularização em C, análise de complexidade e implementação de heurísticas de otimização — incluindo a análise do comportamento 
do algoritmo sob diferentes cenários, como dados com ruído e presença de outliers.
</p>

## 📐 Descrição do Problema

Dado um conjunto de observações:

```
D = {(x₁, y₁), (x₂, y₂), ..., (xₙ, yₙ)}
```

cada indivíduo da população representa uma reta candidata `ŷ = ax + b`. O erro de um indivíduo é medido como a discrepância vertical média entre os pontos reais e os valores estimados pela reta.

### Função de Erro (MAE)

Para cada indivíduo `(a, b)`:

```
eᵢ = yᵢ - ŷᵢ = yᵢ - (a·xᵢ + b)

MAE = (1/n) · Σ |eᵢ|
```

### Função de Fitness

```
fitness = 1 / (1 + MAE)
```

Quanto menor o erro, mais próximo de `1` é o fitness. Indivíduos com fitness maior têm melhor adaptação ao conjunto de dados.


## 🗂 Estruturas de Dados

### Indivíduo (`Individuo`)

Cada indivíduo da população é representado por uma `struct` contendo os parâmetros da reta candidata e seu fitness:

```c
typedef struct {
    float a;        // coeficiente angular
    float b;        // coeficiente linear
    float fitness;  // qualidade do indivíduo
} Individuo;
```

### População

A população é armazenada como um **vetor dinâmico de `m` indivíduos**, alocado via `malloc`:

```c
Individuo *populacao = malloc(m * sizeof(Individuo));
```

Essa estrutura equivale a uma matriz `m × 3` (campos `a`, `b`, `fitness`), em que cada linha corresponde a um indivíduo.

### Pontos do Conjunto de Dados

Os pontos de entrada são armazenados em dois vetores separados de floats:

```c
float *pontos_x = malloc(n * sizeof(float));
float *pontos_y  = malloc(n * sizeof(float));
```

### Limites dos Parâmetros

Os limites de busca para `a` e `b` são definidos como constantes no cabeçalho `ag.h`:

| Parâmetro | Mínimo | Máximo |
|-----------|--------|--------|
| `a`       | -5.0   | +5.0   |
| `b`       | -10.0  | +10.0  |


## ⚙️ Etapas do Algoritmo

### 1. Inicialização

A população inicial é gerada com valores aleatórios dentro dos limites definidos para `a` e `b`:

```c
populacao[i].a = A_MIN + ((float)rand() / RAND_MAX) * (A_MAX - A_MIN);
populacao[i].b = B_MIN + ((float)rand() / RAND_MAX) * (B_MAX - B_MIN);
```

### 2. Avaliação

Para cada indivíduo, calcula-se o MAE em relação a todos os `n` pontos e o fitness correspondente. Essa etapa é executada uma vez na inicialização e ao final de cada geração.

### 3. Seleção

Os `k = 6` melhores indivíduos são selecionados com base no fitness (seleção por ranking). O algoritmo percorre a população marcando os já selecionados, garantindo a escolha dos `k` mais aptos sem repetição.

### 4. Crossover

A cada 2 pais dentre os 6 selecionados, é gerado 1 filho pela combinação dos parâmetros:

```
Pai 1: (a₁, b₁)
Pai 2: (a₂, b₂)
Filho: (a₁, b₂)   ← herda 'a' do pai 1 e 'b' do pai 2
```

O filho substitui o **pior indivíduo** da população atual, mas somente se seu fitness for superior ao do pior.

### 5. Mutação

Com probabilidade `TAXA_MUTACAO = 0.5`, um indivíduo aleatório da população sofre uma pequena perturbação `δ ∈ [-1, 1]` em `a`, `b` ou em ambos:

```c
populacao[indice].a += delta;  // onde == 0
populacao[indice].b += delta;  // onde == 1
// ou ambos                    // onde == 2
```

Os valores são clipados aos limites definidos após a mutação.

### 6. Repetição por G Gerações

O ciclo **Seleção → Crossover → Mutação → Avaliação** se repete por `G` gerações. A cada iteração, o melhor indivíduo da geração é registrado no arquivo de saída.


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

Para a configuração padrão (`n=30`, `m=20`, `G=500`): **300.000 operações de avaliação**, o que é computacionalmente leve e executa em tempo desprezível.


## 📁 Estrutura do Projeto

```
.
├── include/
│   ├── ag.h          # Constantes, tipos e protótipos do AG
│   └── matriz.h      # Constantes e protótipos da visualização
├── src/
│   ├── main.c        # Ponto de entrada e fluxo principal
│   ├── ag.c          # Implementação do Algoritmo Genético
│   └── matriz.c      # Implementação da visualização ASCII
├── input.dat         # Arquivo de entrada com os pontos
├── output.dat        # Arquivo de saída gerado na execução
└── Makefile          # Script de compilação
```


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

1. **Antes da evolução:** os pontos de entrada `o` e a reta original `.`
2. **Após a evolução:** a reta original `.` (verde), a reta encontrada pelo AG `*` (vermelho) e os pontos `o` (azul)


## 🔧 Compilação e Execução

> ⚠️ **Requisito:** ambiente Linux (Ubuntu ou Zorin). Necessário ter `gcc` e `make` instalados.

### Compilar

```bash
make
```

### Compilar e executar

```bash
make run
```

### Limpar arquivos gerados

```bash
make clean
```

### Compilação manual (alternativa)

```bash
gcc -Wall -Wextra -std=c17 -I./include -o programa src/main.c src/matriz.c src/ag.c -lm
./programa
```

## 🧪 Experimentos e Resultados

Foram realizados testes com a configuração padrão do `input.dat`:

- **Reta alvo:** `f(x) = 0.50x + 2.30`
- **Pontos:** 30 observações, incluindo 9 pontos com ruído (fora da tendência linear)
- **Configuração:** `m = 20` indivíduos, `G = 500` gerações

### Resultado Típico

| Métrica          | Valor encontrado |
|------------------|-----------------|
| Coeficiente `a`  | ≈ 0.50          |
| Coeficiente `b`  | ≈ 2.30          |
| MAE final        | < 0.10          |
| Fitness final    | > 0.90          |

O AG consegue convergir para valores muito próximos da reta original mesmo com a presença de pontos ruidosos no conjunto de dados, demonstrando a robustez da abordagem heurística.


## 📈 Discussão sobre o Comportamento do Erro

Ao longo das gerações, observa-se o seguinte padrão típico de evolução:

- **Gerações iniciais (0–50):** queda acentuada do erro, pois a população está distribuída aleatoriamente no espaço de busca e os operadores genéticos rapidamente eliminam as soluções mais distantes da reta ideal.

- **Gerações intermediárias (50–300):** a taxa de melhoria desacelera. A população começa a convergir em torno de uma região promissora do espaço `(a, b)`, e as mutações passam a ter papel fundamental para escapar de possíveis ótimos locais.

- **Gerações finais (300–500):** o erro se estabiliza em valores baixos, com pequenas oscilações introduzidas pela mutação. A `TAXA_MUTACAO = 0.5` mantém diversidade suficiente para que o algoritmo não fique preso em um único ponto.

A presença de pontos ruidosos (fora da tendência linear) eleva o piso mínimo do erro, o que é esperado: o MAE mede o desvio médio em relação a *todos* os pontos, incluindo os outliers. Ainda assim, o AG encontra a reta que melhor representa o comportamento *global* do conjunto.

---

## 🏁 Considerações Finais

Este trabalho demonstrou na prática como um Algoritmo Genético simplificado é capaz de resolver um problema de ajuste de parâmetros de forma eficiente, com uma implementação modular e de baixo custo computacional. As principais lições obtidas foram:

- A função de fitness baseada no inverso do erro direciona consistentemente a busca para soluções melhores.
- A taxa de mutação de 50% mostrou-se adequada para manter diversidade sem impedir a convergência.
- A modularização em `ag.c` e `matriz.c` facilita a manutenção e o entendimento do código.
- A análise de complexidade confirma que o custo total é **O(G·m·n)**, linear em todos os parâmetros de configuração.
