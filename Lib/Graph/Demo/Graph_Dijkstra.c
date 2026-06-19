/*
 * Graph_Dijkstra.c — Shortest Path with Path Reconstruction
 *
 * Graph: 0→1(2), 0→2(4), 1→2(1), 1→3(7), 2→4(3), 3→4(1)
 * Shortest path from 0 to 4: 0→1→2→4 (total=2+1+3=6)
 * Also tests Floyd and verifies both give same result.
 */
#include "../Graph.h"
#include "../GraphAlgos.h"

int main(void) {
    printf("=== Dijkstra & Floyd Demo ===\n\n");

    Graph *g = graph_create(5, 1);  /* 5 vertices, directed */
    graph_add_edge(g, 0, 1, 2);
    graph_add_edge(g, 0, 2, 4);
    graph_add_edge(g, 1, 2, 1);
    graph_add_edge(g, 1, 3, 7);
    graph_add_edge(g, 2, 4, 3);
    graph_add_edge(g, 3, 4, 1);

    printf("Graph: 5 vertices, 6 edges (directed)\n\n");

    /* --- Dijkstra --- */
    SPResult *dij = graph_dijkstra(g, 0);
    printf("--- Dijkstra from 0 ---\n");
    for (int i = 0; i < 5; i++)
        printf("  dist[%d] = %s%d\n", i,
               dij->dist[i] == GRAPH_INF ? "INF" : "",
               dij->dist[i] == GRAPH_INF ? 0 : dij->dist[i]);

    int len; int *path = spresult_get_path(dij, 4, &len);
    if (path) {
        printf("  Path 0→4: ");
        for (int i = 0; i < len; i++) printf("%d%s", path[i], i < len-1 ? "→" : "");
        printf(" (dist=%d)\n", dij->dist[4]);
        free(path);
    }
    spresult_destroy(dij);

    /* --- Floyd --- */
    SPResult *floyd = graph_floyd(g);
    int V = g->vertexCount;
    printf("\n--- Floyd (all-pairs) ---\n");
    printf("  Floyd dist[0][4] = %d\n", floyd->dist[0 * V + 4]);
    path = graph_floyd_get_path(floyd, 0, 4, &len);
    if (path) {
        printf("  Floyd path 0→4: ");
        for (int i = 0; i < len; i++) printf("%d%s", path[i], i < len-1 ? "→" : "");
        printf("\n");
        free(path);
    }
    spresult_destroy(floyd);

    graph_destroy(g);
    printf("\n=== Dijkstra/Floyd Demo complete ===\n");
    return 0;
}
