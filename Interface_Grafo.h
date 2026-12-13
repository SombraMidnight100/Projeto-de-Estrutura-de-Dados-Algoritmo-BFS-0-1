#ifndef GRAFO_H
#define GRAFO_H

#define INF 1000000000

typedef struct Grafo Grafo;

// Estrutura pública para armazenar o retorno do algoritmo
typedef struct {
    int custo;           // Menor custo encontrado (ou INF se inalcançável)
    int *caminho;        // Vetor dinâmico com a sequência de vértices (origem -> destino)
    int tamanho_caminho; // Quantidade de vértices no caminho
} ResultadoBFS;

Grafo* criar_grafo(int num_vertices);
void liberar_grafo(Grafo *g);

void adicionar_aresta(Grafo *g, int origem, int destino, int peso);

// Executa o 0-1 BFS e retorna o custo + caminho
ResultadoBFS bfs_01(const Grafo *g, int origem, int destino);

// Libera a memória interna do resultado
void liberar_resultado_bfs(ResultadoBFS *res);

#endif