/*
 * Graph_Bridges.c — Cut Vertices, Bridges, and Euler Circuit
 *
 * Part 1: Cut vertices & bridges on a graph with a bridge edge
 * Part 2: Euler circuit on a graph where all vertices have even degree
 */
#include "../Graph.h"
#include "../GraphAdvanced.h"

int main(void) {
    printf("=== Cut Vertices, Bridges & Euler Demo ===\n\n");

    /* --- Cut Vertices & Bridges --- */
    printf("--- Part 1: Cut Vertices & Bridges ---\n");
    /* Graph: 0-1-2-3-4  with extra edge 1-3 (creates a cycle 1-2-3-1) */
    Graph *g = graph_create(5, 0);
    graph_add_edge_undirected(g,0,1,1); graph_add_edge_undirected(g,1,2,1);
    graph_add_edge_undirected(g,2,3,1); graph_add_edge_undirected(g,3,4,1);
    graph_add_edge_undirected(g,1,3,1);  /* makes 1,2,3 a cycle → no bridge inside */
    printf("Graph: 0-1-2-3-4 + 1-3 (extra)\n");

    int isCut[5];
    int cutCnt = graph_find_cut_vertices(g, isCut);
    printf("Cut vertices (%d): ", cutCnt);
    for (int i=0;i<5;i++) if(isCut[i]) printf("%d ", i);
    printf("expected: 1 3\n");

    int brCnt;
    Bridge *bridges = graph_find_bridges(g, &brCnt);
    printf("Bridges (%d): ", brCnt);
    for (int i=0;i<brCnt;i++) printf("%d-%d ", bridges[i].u, bridges[i].v);
    printf("expected: 0-1 3-4\n");
    free(bridges);
    graph_destroy(g);

    /* --- Euler Circuit --- */
    printf("\n--- Part 2: Euler Circuit ---\n");
    /* Graph where all vertices have even degree */
    Graph *eg = graph_create(5, 0);
    graph_add_edge_undirected(eg,0,1,1); graph_add_edge_undirected(eg,1,2,1);
    graph_add_edge_undirected(eg,2,3,1); graph_add_edge_undirected(eg,3,4,1);
    graph_add_edge_undirected(eg,4,0,1); graph_add_edge_undirected(eg,0,2,1);
    graph_add_edge_undirected(eg,1,4,1);  /* all deg=2 or 4 → even → has Euler circuit */
    printf("5-cycle + 2 diagonals (all degrees even)\n");

    int eulerLen;
    int *circuit = graph_euler_circuit(eg, &eulerLen);
    if (circuit) {
        printf("Euler circuit (%d vertices): ", eulerLen);
        for (int i=0;i<eulerLen;i++) printf("%d ", circuit[i]);
        printf("\n");
        free(circuit);
    } else printf("No Euler circuit\n");
    graph_destroy(eg);

    printf("\n=== Bridges & Euler Demo complete ===\n");
    return 0;
}
