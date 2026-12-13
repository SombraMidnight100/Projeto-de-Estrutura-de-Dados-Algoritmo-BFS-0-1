# Algoritmo 0-1 BFS em C (TAD)

Implementação eficiente do algoritmo **0-1 BFS** (*Breadth-First Search* em grafos com pesos binários `0` ou `1`) escrita em **C puro (C11)**, sem bibliotecas externas, organizada sob o paradigma de **Tipos Abstratos de Dados (TADs)** e configurada com **CMake**.

---

## Sobre o Algoritmo

O **0-1 BFS** encontra o caminho de menor custo entre um vértice de origem e um de destino em grafos direcionados cujas arestas possuem peso exclusivamente `0` ou `1`.

* **Ideia principal:** Substitui a fila de prioridade (*Min-Heap*) do algoritmo de Dijkstra por uma fila de duas pontas (**Deque**).
* **Regra de inserção:**
  * Aresta com **peso `0`**: o destino é inserido na **frente** do Deque (`push_front`), mantendo a mesma distância atual.
  * Aresta com **peso `1`**: o destino é inserido no **final** do Deque (`push_back`), avançando para o próximo nível de distância.
* **Complexidade de Tempo:** $O(\vert{}V\vert{} + \vert{}E\vert{})$, pois cada vértice é processado no máximo duas vezes e cada aresta é relaxada em tempo constante $O(1)$.
* **Complexidade de Espaço:** $O(\vert{}V\vert{} + \vert{}E\vert{})$ para armazenar a lista de adjacência, o Deque e os vetores auxiliares de distância e predecessores.

---

## Estrutura do Projeto

```text
├── CMakeLists.txt   # Configuração de build multiplataforma
├── main.c           # Leitura da entrada, chamada da busca e exibição do resultado
├── grafo.h / .c     # TAD Grafo (Lista de Adjacência), algoritmo bfs_01 e ResultadoBFS
├── deque.h / .c     # TAD Deque (Lista Duplamente Encadeada com push_front/push_back/pop_front)
└── entrada.txt      # Arquivo de exemplo para testes via redirecionamento

---

## Como Compilar e Executar
Pré-requisitos

- Compilador C compatível com C11 (gcc, clang ou MSVC)

- CMake (versão 3.10 ou superior)
