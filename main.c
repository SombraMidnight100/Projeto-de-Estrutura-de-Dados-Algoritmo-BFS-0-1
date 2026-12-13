#include <stdio.h>
#include "Interface_Grafo.h"

int main(void) {
    int num_vertices, num_arestas;

    if (scanf("%d %d", &num_vertices, &num_arestas) != 2) {
        return 1;
    }

    Grafo *g = criar_grafo(num_vertices);
    if (g == NULL) {
        return 1;
    }

    for (int i = 0; i < num_arestas; i++) {
        int u, v, peso;
        if (scanf("%d %d %d", &u, &v, &peso) != 3) {
            liberar_grafo(g);
            return 1;
        }
        adicionar_aresta(g, u, v, peso);
      
    }

    int origem, destino;
    if (scanf("%d %d", &origem, &destino) == 2) {
        ResultadoBFS res = bfs_01(g, origem, destino);

        if (res.custo == INF) {
            printf("Nao existe caminho de %d ate %d.\n", origem, destino);
        } else {
            printf("Menor custo de %d ate %d: %d\n", origem, destino, res.custo);
            printf("Caminho: ");
            for (int i = 0; i < res.tamanho_caminho; i++) {
                printf("%d", res.caminho[i]);
                if (i < res.tamanho_caminho - 1) {
                    printf(" -> ");
                }
            }
            printf("\n");
        }

        liberar_resultado_bfs(&res);
    }

    liberar_grafo(g);
    return 0;
}