/*
 * Graph_TopoSort.c — Topological Sort & Critical Path
 *
 * Part 1: DAG with topological order 0→1→2→3→4→5
 * Part 2: AOE network — critical path (edge weight = activity duration)
 *   Events: 0→1(3), 0→2(2), 1→3(2), 1→4(3), 2→3(4), 2→5(3), 3→5(2), 4→5(1)
 *   Project duration = 8 (0→2→3→5)
 */
#include "../Graph.h"
#include "../GraphAlgos.h"

int main(void) {
    printf("=== Topological Sort & Critical Path Demo ===\n\n");

    /* --- Topological Sort --- */
    printf("--- Part 1: Topological Sort ---\n");
    Graph *g1 = graph_create(6, 1);
    graph_add_edge(g1, 0, 1, 1); graph_add_edge(g1, 1, 2, 1);
    graph_add_edge(g1, 2, 3, 1); graph_add_edge(g1, 3, 4, 1);
    graph_add_edge(g1, 4, 5, 1); graph_add_edge(g1, 0, 2, 1);

    int len;
    int *order = graph_topo_sort(g1, &len);
    if (order) {
        printf("  Topo order (%d vertices): ", len);
        for (int i = 0; i < len; i++) printf("%d ", order[i]);
        printf("\n");
        free(order);
    }
    printf("  Has cycle: %s\n", graph_has_cycle(g1) ? "YES" : "NO");
    graph_destroy(g1);

    /* --- Critical Path (AOE) --- */
    printf("\n--- Part 2: Critical Path (AOE) ---\n");
    Graph *g2 = graph_create(6, 1);
    graph_add_edge(g2, 0, 1, 3); graph_add_edge(g2, 0, 2, 2);
    graph_add_edge(g2, 1, 3, 2); graph_add_edge(g2, 1, 4, 3);
    graph_add_edge(g2, 2, 3, 4); graph_add_edge(g2, 2, 5, 3);
    graph_add_edge(g2, 3, 5, 2); graph_add_edge(g2, 4, 5, 1);

    int ve[6], vl[6];
    if (graph_critical_path(g2, ve, vl) == 0) {
        printf("  Event | ve (earliest) | vl (latest) | Slack\n");
        printf("  ------+---------------+-------------+------\n");
        for (int i = 0; i < 6; i++)
            printf("  %5d | %13d | %11d | %5d\n", i, ve[i], vl[i], vl[i] - ve[i]);

        printf("\n  Critical activities (ve[u] == vl[v] - w):\n");
        for (int u = 0; u < 6; u++)
            for (AdjNode *cur = g2->adjList[u]; cur; cur = cur->next) {
                int v = cur->to, w = cur->weight;
                if (ve[u] == vl[v] - w)
                    printf("    %d → %d (w=%d)\n", u, v, w);
            }
    }
    graph_destroy(g2);

    printf("\n=== TopoSort/Critical Path Demo complete ===\n");
    return 0;
}
