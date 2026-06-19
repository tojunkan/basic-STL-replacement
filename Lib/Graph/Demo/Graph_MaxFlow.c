/*
 * Graph_MaxFlow.c — Dinic Max Flow Demo
 *
 * Flow network:
 *   s(0) → 1(cap=10)  s(0) → 2(cap=5)
 *   1 → 2(cap=15)  1 → 3(cap=5)  1 → t(4)(cap=10)
 *   2 → t(4)(cap=10)
 *   3 → t(4)(cap=5)
 *
 * Max flow = 15 (0→1→t:10, 0→2→t:5)
 */
#include "../Graph.h"
#include "../GraphAdvanced.h"

int main(void) {
    printf("=== Dinic Max Flow Demo ===\n\n");

    Graph *g = graph_create(5, 1);  /* directed */
    /* Source=0, Sink=4 */
    graph_add_edge(g, 0, 1, 10);
    graph_add_edge(g, 0, 2, 5);
    graph_add_edge(g, 1, 2, 15);
    graph_add_edge(g, 1, 3, 5);
    graph_add_edge(g, 1, 4, 10);
    graph_add_edge(g, 2, 4, 10);
    graph_add_edge(g, 3, 4, 5);

    printf("Network: 5 vertices, source=0, sink=4\n");
    printf("Edges: 0→1(10) 0→2(5) 1→2(15) 1→3(5) 1→4(10) 2→4(10) 3→4(5)\n\n");

    int maxflow = graph_dinic_maxflow(g, 0, 4);
    printf("Max flow = %d (expected: 15)\n", maxflow);

    /* Min cut */
    int inS[5];
    int cutSize = graph_min_cut(g, 0, inS);
    printf("Min-cut edges crossing S→T: %d\n", cutSize);
    printf("S-side vertices: ");
    for (int i = 0; i < 5; i++) if (inS[i]) printf("%d ", i);
    printf("\n");

    graph_destroy(g);
    printf("\n=== MaxFlow Demo complete ===\n");
    return 0;
}
