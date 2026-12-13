#include "Interface_Grafo.h"
#include "Interface_Deque.h"
#include <stdlib.h>

typedef struct Aresta {
    int destino;
    int peso;
    struct Aresta *proxima;
} Aresta;

struct Grafo {
    int num_vertices;
    Aresta **adj;
};

Grafo* criar_grafo(int num_vertices) {
    if (num_vertices <= 0) return NULL;

    Grafo *g = (Grafo*) malloc(sizeof(Grafo));
    if (g == NULL) return NULL;

    g->num_vertices = num_vertices;
    g->adj = (Aresta**) malloc(num_vertices * sizeof(Aresta*));
    if (g->adj == NULL) {
        free(g);
        return NULL;
    }

    for (int i = 0; i < num_vertices; i++) {
        g->adj[i] = NULL;
    }
    return g;
}

void adicionar_aresta(Grafo *g, int origem, int destino, int peso) {
    if (g == NULL || origem < 0 || origem >= g->num_vertices || 
        destino < 0 || destino >= g->num_vertices) {
        return;
    }
    if (peso != 0 && peso != 1) return;

    Aresta *nova = (Aresta*) malloc(sizeof(Aresta));
    if (nova == NULL) return;

    nova->destino = destino;
    nova->peso = peso;
    nova->proxima = g->adj[origem];
    g->adj[origem] = nova;
}

ResultadoBFS bfs_01(const Grafo *g, int origem, int destino) {
    ResultadoBFS res = { INF, NULL, 0 };

    if (g == NULL || origem < 0 || origem >= g->num_vertices ||
        destino < 0 || destino >= g->num_vertices) {
        return res;
    }

    int n = g->num_vertices;
    int *dist = (int*) malloc(n * sizeof(int));
    int *pai = (int*) malloc(n * sizeof(int));

    if (dist == NULL || pai == NULL) {
        free(dist);
        free(pai);
        return res;
    }

    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        pai[i] = -1;
    }

    Deque *dq = criar_deque();
    if (dq == NULL) {
        free(dist);
        free(pai);
        return res;
    }

    dist[origem] = 0;
    push_front(dq, origem);

    while (!deque_vazio(dq)) {
        int u = pop_front(dq);

        if (u == destino) {
            break;
        }

        Aresta *e = g->adj[u];
        while (e != NULL) {
            int v = e->destino;
            int peso = e->peso;

            if (dist[u] + peso < dist[v]) {
                dist[v] = dist[u] + peso;
                pai[v] = u;

                if (peso == 0) {
                    push_front(dq, v);
                } else {
                    push_back(dq, v);
                }
            }
            e = e->proxima;
        }
    }

    res.custo = dist[destino];

    
    if (res.custo != INF) {
        
        int tam = 0;
        for (int v = destino; v != -1; v = pai[v]) {
            tam++;
        }

        
        res.caminho = (int*) malloc(tam * sizeof(int));
        if (res.caminho != NULL) {
            res.tamanho_caminho = tam;
            int idx = tam - 1;
            for (int v = destino; v != -1; v = pai[v]) {
                res.caminho[idx--] = v;
            }
        }
    }

    free(dist);
    free(pai);
    liberar_deque(dq);
    return res;
}

void liberar_resultado_bfs(ResultadoBFS *res) {
    if (res != NULL && res->caminho != NULL) {
        free(res->caminho);
        res->caminho = NULL;
        res->tamanho_caminho = 0;
    }
}

void liberar_grafo(Grafo *g) {
    if (g == NULL) return;

    for (int i = 0; i < g->num_vertices; i++) {
        Aresta *atual = g->adj[i];
        while (atual != NULL) {
            Aresta *temp = atual;
            atual = atual->proxima;
            free(temp);
        }
    }
    free(g->adj);
    free(g);
}