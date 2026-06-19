/*
 * Graph_MST.c — Minimum Spanning Tree: Prim vs Kruskal
 *
 * Graph (undirected):
 *     0 --1-- 1     0 --4-- 3
 *     |      /|      |      /|
 *    2|   1/  |3    5|   2/  |1
 *     |  /    |      |  /    |
 *     2 --2-- 3      1 --3-- 2
 *
 * Both Prim and Kruskal should produce MST with total weight = 7.
 */
#include "../Graph.h"
#include "../GraphAlgos.h"

int main(void) {
    printf("=== Prim vs Kruskal Demo ===\n\n");

    Graph *g = graph_create(4, 0);
    graph_add_edge_undirected(g, 0, 1, 1);
    graph_add_edge_undirected(g, 1, 2, 1);
    graph_add_edge_undirected(g, 2, 3, 2);
    graph_add_edge_undirected(g, 3, 0, 4);
    graph_add_edge_undirected(g, 0, 2, 2);

    printf("Graph: 4 vertices, undirected\n");
    printf("Edges: 0-1(1) 1-2(1) 2-3(2) 3-0(4) 0-2(2)\n\n");

    /* --- Prim --- */
    MSTResult *prim_r = graph_prim(g);
    if (prim_r) {
        printf("--- Prim ---\n");
        printf("  Total weight: %d\n", prim_r->totalWeight);
        printf("  MST edges (%d):\n", prim_r->edgeCount);
        for (int i = 0; i < prim_r->edgeCount; i++)
            printf("    %d - %d (w=%d)\n",
                   prim_r->edges[i].u, prim_r->edges[i].v, prim_r->edges[i].w);
        mstresult_destroy(prim_r);
    } else printf("  Prim: graph disconnected\n");

    /* --- Kruskal --- */
    MSTResult *kruskal_r = graph_kruskal(g);
    if (kruskal_r) {
        printf("\n--- Kruskal ---\n");
        printf("  Total weight: %d\n", kruskal_r->totalWeight);
        printf("  MST edges (%d):\n", kruskal_r->edgeCount);
        for (int i = 0; i < kruskal_r->edgeCount; i++)
            printf("    %d - %d (w=%d)\n",
                   kruskal_r->edges[i].u, kruskal_r->edges[i].v, kruskal_r->edges[i].w);
        mstresult_destroy(kruskal_r);
    } else printf("  Kruskal: graph disconnected\n");

    graph_destroy(g);
    printf("\n=== MST Demo complete ===\n");
    return 0;
}
