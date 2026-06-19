/*
 * Graph_SCC.c — Strongly Connected Components (Tarjan + Kosaraju)
 *
 * Graph: 0→1→2→0 (SCC1) and 2→3→4 (SCC2) and 3→5→3 (SCC3)
 * Expected: 3 SCCs
 */
#include "../Graph.h"
#include "../GraphAdvanced.h"

int main(void) {
    printf("=== SCC (Strongly Connected Components) Demo ===\n\n");

    Graph *g = graph_create(6, 1);
    graph_add_edge(g, 0, 1, 1); graph_add_edge(g, 1, 2, 1);
    graph_add_edge(g, 2, 0, 1);  /* SCC: 0,1,2 */
    graph_add_edge(g, 2, 3, 1); graph_add_edge(g, 3, 4, 1);
    graph_add_edge(g, 4, 5, 1); graph_add_edge(g, 5, 3, 1);  /* SCC: 3,4,5 */

    int scc1[6], scc2[6];

    /* Tarjan */
    int cnt1 = graph_scc_tarjan(g, scc1);
    printf("--- Tarjan ---\n");
    printf("SCC count = %d\n", cnt1);
    printf("sccId: ");
    for (int i = 0; i < 6; i++) printf("v%d:%d ", i, scc1[i]);
    printf("\n\n");

    /* Kosaraju for verification */
    int cnt2 = graph_scc_kosaraju(g, scc2);
    printf("--- Kosaraju ---\n");
    printf("SCC count = %d\n", cnt2);
    printf("sccId: ");
    for (int i = 0; i < 6; i++) printf("v%d:%d ", i, scc2[i]);
    printf("\n");

    printf("\n(Tarjan=%d, Kosaraju=%d — should match)\n", cnt1, cnt2);
    graph_destroy(g);
    printf("\n=== SCC Demo complete ===\n");
    return 0;
}
