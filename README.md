# Projeto de Estrutura de Dados

Nome: Ilay Gonçalves Vieira Alves
Matrícula: 20250019170
Algoritmo Escolhido: BFS 0-1

Implementação eficiente do algoritmo **BFS 0-1** (*Breadth-First Search* em grafos com pesos binários `0` ou `1`) escrita em **C puro (C11)**, sem bibliotecas externas, organizada sob o paradigma de **Tipos Abstratos de Dados (TADs)** e configurada com **CMake**.

---

## Sobre o Algoritmo

O **BFS 0-1** encontra o caminho de menor custo entre um vértice de origem e um de destino em grafos direcionados cujas arestas possuem peso exclusivamente `0` ou `1`.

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
```
---

## Como Compilar e Executar

### 1. Clonar o repositório
```bash
git clone [https://github.com/SombraMidnight100/Projeto-de-Estrutura-de-Dados-Algoritmo-BFS-0-1.git](https://github.com/SombraMidnight100/Projeto-de-Estrutura-de-Dados-Algoritmo-BFS-0-1.git)
cd Projeto-de-Estrutura-de-Dados-Algoritmo-BFS-0-1
```

## 2. Compilar com CMake

```comando
cmake -B build
cmake --build build
```

## 3. Executar utilizando o arquivo **entrada.txt**

- Linux / macOS / Git Bash:

```bash
./build/bfs_01 < entrada.txt
```

- Windows (CMD):

```DOS
.\build\Release\bfs_01.exe < entrada.txt
```

- Windows (PowerShell):

```PowerShell
Get-Content entrada.txt | .\build\Release\bfs_01.exe
```

---

## Formato da Entrada e Saída

```Exemplo de entrada.txt
5 6
0 1 0
0 2 1
1 3 1
1 2 0
2 4 0
3 4 1
0 4
```
- Linha 1: V E — quantidade de vértices (indexados de 0 a V - 1) e quantidade de arestas.

- Próximas E linhas: u v w — aresta direcionada de u para v com peso w (0 ou 1).

- Última linha: origem destino — vértices inicial e final da busca.

**Saída esperada para o exemplo acima:**

```
Menor custo de 0 ate 4: 0
Caminho: 0 -> 1 -> 2 -> 4
```
