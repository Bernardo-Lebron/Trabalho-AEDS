<img width="1200" height="300" alt="image" src="https://github.com/user-attachments/assets/13058450-0c25-422a-a6e0-4ad93a94a369" />


# Algoritmo Genético para Ajuste de Função Linear

Implementação de um Algoritmo Genético (AG) simplificado para ajuste de parâmetros de uma função linear `y = ax + b` 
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

```bash
.
├── build/
│   ├── objects/     # Arquivos objeto (.o) gerados na compilação
│   └── app          # Executável final do programa
├── include/
│   ├── ag.h         # Declarações, structs e constantes do algoritmo genético
│   └── matriz.h     # Declarações e constantes da visualização
├── src/
│   ├── ag.c         # Implementação das funções do algoritmo genético
│   ├── main.c       # Ponto de entrada, leitura de dados e ciclo evolutivo
│   └── matriz.c     # Funções de visualização gráfica no terminal
├── input.dat        # Arquivo de entrada com os dados
├── output.dat       # Arquivo de saída gerado a cada execução
├── makefile         # Script de compilação e automação
└── README.md        # Documentação do projeto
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
 
O ciclo evolutivo é executado por G gerações e pode ser dividido nas seguintes etapas:

1. **Leitura dos Dados e Inicialização**  
O programa lê o arquivo `input.dat` para obter os parâmetros `n`, `m` e `G`, seguidos das coordenadas dos `n` pontos. Esses pontos são armazenados em dois vetores dinâmicos (`pontos_x` e `pontos_y`). Em seguida, a população de `m` indivíduos é alocada e inicializada com valores aleatórios de `a` (entre `A_MIN` e `A_MAX`) e `b` (entre `B_MIN` e `B_MAX`) por meio da função `inicializar_populacao`.

2. **Avaliação Inicial (`avaliar_populacao`)**  
Antes do ciclo evolutivo começar, cada indivíduo da população tem seu fitness calculado. Para isso, `calcular_erro` percorre todos os `n` pontos e computa o MAE entre os valores reais e os previstos pela reta `ŷ = ax + b`. O resultado é transformado em fitness pela expressão `1.0 / (1.0 + MAE)`.

3. **Seleção dos Melhores (`selecao_melhores`)**  
A cada geração, ``selecao_melhores`` é chamada duas vezes: antes do crossover, para identificar os pais da geração atual, e após a reavaliação, para atualizar o vetor ``melhores`` com os índices mais aptos já considerando os filhos inseridos e as mutações aplicadas. Em ambas as chamadas, os ``k = 6`` indivíduos com maior fitness são identificados por busca sequencial, marcando os já escolhidos para evitar repetição.

4. **Cruzamento / Crossover (`crossover`)**  
Os 6 melhores são combinados em 3 pares consecutivos (`melhores[0]` com `melhores[1]`, `melhores[2]` com `melhores[3]`, `melhores[4]` com `melhores[5]`). Para cada par, um filho é gerado herdando o coeficiente angular `a` do primeiro pai e o coeficiente linear `b` do segundo. O filho é inserido na população apenas se seu fitness for superior ao do pior indivíduo atual, substituindo-o via `substituir_pior`.

5. **Mutação (`mutacao`)**  
Com probabilidade definida por `TAXA_MUTACAO = 0.5`, um indivíduo aleatório da população tem um de seus coeficientes (`a` ou `b`) perturbado por um valor `delta` sorteado no intervalo `[-1.0, +1.0]`. O resultado é limitado ao espaço de busca definido pelas constantes `A_MIN`, `A_MAX`, `B_MIN` e `B_MAX`, prevenindo que indivíduos se afastem do domínio válido.

6. **Nova Avaliação e Registro**  
Após cruzamento e mutação, a população é reavaliada por ``avaliar_populacao``. Em seguida, ``selecao_melhores`` é chamada novamente para atualizar o vetor ``melhores``, garantindo que o índice ``melhores[0]`` aponte para o melhor indivíduo considerando todas as alterações da geração. Os dados desse indivíduo — geração, fitness, erro, ``a`` e ``b`` — são então gravados no arquivo ``output.dat`` com formatação alinhada.

7. **Visualização Final**  
Ao término das `G` gerações, o programa plota dois gráficos ASCII coloridos no terminal: o estado inicial (reta original e pontos) e o estado final (reta original, reta encontrada pelo AG e pontos), permitindo comparação visual imediata do resultado.

O fluxo completo pode ser resumido como:  

<p align="center">
    <strong>Inicializar → Avaliar → [Selecionar → Cruzar → Mutar → Avaliar → Registrar] × G → Visualizar</strong>
</p>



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
| Geracao   0:  Fitness = 0.1913   |   Erro =   4.2278   |   a = 0.8290   |   b =  1.4268   |
| Geracao   1:  Fitness = 0.1913   |   Erro =   4.2278   |   a = 0.8290   |   b =  1.4268   |
...
| Geracao 499:  Fitness = 0.4646   |   Erro =   1.1526   |   a = 0.4931   |   b =  2.2768   |
```

### Saída Visual — Terminal

O programa imprime dois gráficos ASCII coloridos no terminal:



 **Antes da evolução:** os pontos de entrada `o` (azul) e a reta original `.` (verde)

<img width="500" height="500" alt="Captura de tela de 2026-04-01 12-16-48" src="https://github.com/user-attachments/assets/8090bcbd-2069-48ea-b685-cbb3da494e48" />

&nbsp;


 **Após a evolução:** a reta original `.` (verde), a reta encontrada pelo AG `*` (vermelho) e os pontos `o` (azul)

<img width="500" height="500" alt="Captura de tela de 2026-04-01 12-17-05" src="https://github.com/user-attachments/assets/b77f7b4f-eb00-4a20-b710-1690d40846fb" />


&nbsp;

## 🔧 Compilação e Execução


> ⚠️ **Requisito:** ambiente Linux (Ubuntu ou Zorin). Necessário ter `gcc` e `make` instalados.

Os exemplos disponibilizados possuem um arquivo Makefile que realiza todo o procedimento de compilação e execução. Para tanto, temos as seguintes diretrizes de execução:

| Comando                |  Função                                                                                           |                     
| -----------------------| ------------------------------------------------------------------------------------------------- |
|  `make clean`          | Apaga a última compilação realizada contida na pasta build                                        |
|  `make`                | Executa a compilação do programa utilizando o gcc, e o resultado vai para a pasta build           |
|  `make run`            | Executa o programa da pasta build após a realização da compilação                                 |

&nbsp;


## 🧪 Experimentos e Resultados

Foram realizados múltiplos experimentos variando as configurações do algoritmo e o dataset utilizado. A reta real usada como referência em todos os experimentos foi ``y = 0.5x + 2.3``.

Os testes foram divididos em três cenários distintos para avaliar a robustez do algoritmo frente a ruídos e dispersões:

&nbsp;

### Input 1 (Baixo Ruído):

**Comportamento:**  
O algoritmo apresentou a melhor performance de aproximação, com uma evolução de aptidão consistente.

<p align="center">
  <img src="https://github.com/user-attachments/assets/e888da9b-9764-47ba-8792-2369f345a206" width="400" />
  <img src="https://github.com/user-attachments/assets/4e1acfea-2dc8-4eaa-a768-0be553e72fd6" width="400" />
</p>

**Fitness e Erro:**  
Atingiu um ``Fitness de 0.9277`` e um ``Erro de 0.0780``.

**Resultado Final:**  
Os coeficientes encontrados foram ``a = 0.4997`` e ``b = 2.2634``.

**Conclusão:**  
Com pontos muito próximos à reta original, o algoritmo convergiu com certa precisão para os parâmetros reais (``a=0.5, b=2.3``).

&nbsp;

### Input 2 (Ruído Médio e Outliers):

**Comportamento:**  
A presença de ruídos e outliers elevou o erro residual em comparação ao primeiro teste, refletindo-se em uma aptidão menor.
<p align="center">
    <img src="https://github.com/user-attachments/assets/2e396602-4218-43af-8c0c-5722c43e87ab" width="400"/>
    <img src="https://github.com/user-attachments/assets/68daa03a-2f46-4ddb-a8ed-5e1e5eb49dd8" width="400"/>
</p>

**Fitness e Erro:**  
O sistema estabilizou com um ``Fitness de 0.4646`` e um ``Erro de 1.1526``.

**Resultado Final:**  
Os valores obtidos foram ``a = 0.4931`` e ``b = 2.2768``.

**Conclusão:**  
Mesmo com interferências, o algoritmo demonstrou robustez ao manter o coeficiente angular (``a``) muito próximo do ideal, embora o fitness reduzido indique o esforço do modelo para acomodar os pontos dispersos.

&nbsp;

### Input 3 (Alta Dispersão):

**Comportamento:**  
Este dataset apresentou o maior desafio, com pontos significativamente distantes da reta de referência.

<p align="center">
    <img src="https://github.com/user-attachments/assets/90595d25-c984-40c7-9ab7-7b849bd879d3" width="400"/>
    <img src="https://github.com/user-attachments/assets/945a105b-e9c3-4fb9-a6bc-9e09b8cc4cee" width="400"/>

</p>

**Fitness e Erro:**  
Resultou no menor desempenho, com ``Fitness de 0.1574`` e ``Erro de 5.3517``.

**Resultado Final:**  
Os parâmetros encontrados foram ``a = 0.4550`` e ``b = -0.2759``.

**Conclusão:**  
A alta dispersão impediu uma recuperação precisa do coeficiente linear (``b``), resultando em um fitness baixo que reflete a dificuldade de ajuste linear em dados com variância extrema.

## Resumo Comparativo dos Resultados Finais

| Dataset | Fitness Final | Erro Final | Valor de a (Ref: 0.5) | Valor de b (Ref: 2.3) |
|----------|--------------:|-----------:|----------------------:|----------------------:|
| Input 1  | 0.9277        | 0.0780     | 0.4997                | 2.2634                |
| Input 2  | 0.4646        | 1.1526     | 0.4931                | 2.2768                |
| Input 3  | 0.1574        | 5.3517     | 0.4550                | -0.2759               |


&nbsp;

## 📈 Discussão sobre o Comportamento

### Estagnação e Saltos de Evolução

Em todas as execuções, observou-se que o algoritmo permanece estável por longas sequências de gerações, evoluindo apenas quando a mutação introduz uma variação benéfica. No Input 1, por exemplo, o fitness permaneceu estagnado em ``0.4128`` da geração 31 até a 92, saltando para ``0.6705`` apenas na geração 93. Esse comportamento é característico de AGs onde a evolução depende da exploração do espaço de busca via mutação para escapar de platôs de otimização local.

### Sensibilidade ao Ruído e Outliers

O algoritmo demonstrou alta sensibilidade à qualidade dos dados de entrada. No Input 1 (baixo ruído), o fitness atingiu o excelente patamar de ``0.9277``. Já no Input 2, a presença de ruídos e outliers limitou o fitness máximo a ``0.4646``. Como a função de aptidão busca minimizar o erro médio, dados muito dispersos impedem que o fitness se aproxime de 1.0, mesmo que a reta encontrada represente bem a tendência central dos pontos.

### Dinâmica da Mutação e Regressões

A mutação atuou como o motor da melhoria, mas também causou regressões temporárias, simulando um comportamento biológico real. No Input 1, observou-se o fitness cair de ``0.8206`` (geração 152) para ``0.8204`` (geração 153). A resiliência do algoritmo permitiu a recuperação rápida, saltando para ``0.8901`` na geração 156. A estratégia de substituir apenas o pior indivíduo garantiu que essas mutações prejudiciais não descartassem as melhores soluções já encontradas.

### Impacto da Dispersão Extrema (Input 3)

O Input 3 revelou os limites do modelo frente a dados com alta variância. O fitness estabilizou em um valor muito baixo (``0.1574``), e o coeficiente linear final (``-0.2759``) distanciou-se significativamente do valor real (``2.3``). Isso indica que, em cenários de alta dispersão, a pressão seletiva pode ter dificuldade em refinar todos os parâmetros simultaneamente, especialmente se a inicialização da população for desfavorável.

### Estabilidade Pós-Convergência

Após encontrar uma solução satisfatória, o algoritmo demonstrou grande estabilidade. No Input 2, após atingir o fitness de ``0.4646`` na geração 459, o AG manteve esse valor rigorosamente constante até a geração 499. Isso comprova que a estratégia de substituição adotada é eficaz para preservar o material genético de elite, garantindo uma convergência estável e segura para o resultado final.

&nbsp;

## ⛔ Limitações do Programa

O sistema apresenta algumas restrições decorrentes da implementação atual e das escolhas de design para visualização em terminal:

### 1. Limitação Espacial (Visualização)

**Matriz de Plotagem:**  
A visualização gráfica é limitada a uma grade fixa de 40 linhas por 90 colunas.

**Intervalo de Coordenadas:**  
Apenas pontos dentro do intervalo de X `[-22, 22]` e Y `[-15, 15]` são renderizados na matriz. Pontos ou partes da reta que excedam esses limites não aparecem no gráfico impresso no terminal, embora ainda sejam considerados no cálculo matemático do erro.

### 2. Restrições dos Coeficientes (Espaço de Busca)

**Intervalo de 'a' e 'b':**  
O algoritmo genético está restrito a buscar o coeficiente angular (`a`) entre `-5.0` e `5.0` e o coeficiente linear (`b`) entre `-10.0` e `10.0`. Se a reta real possuir parâmetros fora desses limites (ex: `b=15.0`), o algoritmo nunca encontrará a solução exata.

**Mutação Limitada:**  
A variação introduzida pela mutação é de no máximo `±1.0` por ocorrência, o que pode tornar a convergência lenta se o indivíduo estiver muito distante do valor ideal e a taxa de mutação não for alta o suficiente.

### 3. Resolução e Precisão Visual

**Discretização:**  
A plotagem utiliza caracteres (`char`), o que causa uma perda de precisão visual (arredondamento para o inteiro mais próximo na grade). Dois pontos muito próximos podem ocupar a mesma célula na matriz.

**Sobreposição:**  
Caso um ponto do dataset coincida com a posição da reta, o símbolo do ponto (`'o'`) ou da reta (`'*'` ou `'.'`) será sobreposto conforme a ordem de chamada das funções, podendo ocultar informações visualmente.

&nbsp;

## 🏁 Considerações Finais

Este trabalho apresentou a implementação de um Algoritmo Genético simplificado para o ajuste de uma função linear a um conjunto de pontos amostrais. Os experimentos realizados com três datasets de ruído crescente confirmaram o comportamento esperado do algoritmo: boa convergência em dados limpos, robustez razoável na presença de outliers e dificuldade de ajuste preciso em cenários de alta dispersão. No geral, o AG demonstrou ser uma abordagem eficaz para o problema proposto, encontrando coeficientes próximos aos valores reais mesmo sem nenhuma garantia matemática de convergência, apoiando-se exclusivamente na pressão seletiva e na exploração aleatória do espaço de busca.  

Do ponto de vista da linguagem C, o projeto permitiu aplicar de forma integrada os principais recursos estudados na disciplina. A população foi representada como um vetor de structs alocado dinamicamente com `malloc`, os dados de entrada foram manipulados via ponteiros passados entre funções modulares, e o controle do ciclo evolutivo foi feito inteiramente com arrays e aritmética direta, sem dependência de bibliotecas externas além de `stdlib.h` e `math.h`. A separação entre os módulos `ag.c`, `matriz.c` e `main.c`, com suas respectivas interfaces em `.h`, reforçou boas práticas de organização e reaproveitamento de código.  

Como possíveis melhorias, o algoritmo poderia se beneficiar de um crossover mais sofisticado, como a combinação convexa dos coeficientes dos pais em vez da herança direta de um único parâmetro por progenitor. A seleção por torneio ou roleta substituiria o ranqueamento fixo atual, introduzindo maior diversidade genética. Uma taxa de mutação adaptativa, que decresce conforme o fitness do melhor indivíduo se estabiliza, também reduziria o risco de estagnação em platôs. Por fim, estender o modelo para suportar funções polinomiais ou com mais parâmetros seria um passo natural para ampliar a aplicabilidade do programa.

&nbsp;


## 👤 Autor do Projeto

<img src="https://github.com/user-attachments/assets/926e02b5-f7db-4a97-a220-f5b7b650d477" width="150">

Projeto desenvolvido por **Bernardo Lebron**  
Estudante de **Engenharia de Computação – CEFET-MG**

### 💻 Ambiente de Desenvolvimento

- **Sistema Operacional:** Zorin OS (Linux)
- **Compilador:** GCC 13.3.0
- **Hardware:** Intel(R) Core(TM) Ultra 7 155H @ 4.80GHz, 16GB RAM, SSD 512GB, Intel Arc Graphics integrada (Galaxy Book4 Pro).
