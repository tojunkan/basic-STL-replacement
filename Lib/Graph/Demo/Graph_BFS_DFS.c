/*
 * Graph_BFS_DFS.c — Graph Traversal Demo
 *
 * Builds a simple graph and demonstrates BFS (with distance) and DFS
 * traversal orders, plus connectivity checking.
 *
 * Graph:
 *   0 -- 1 -- 2
 *   |    |    |
 *   3 -- 4 -- 5
 */
#include "../Graph.h"

static void print_vertex(int v, void *ctx) {
    int *first = (int*)ctx;
    if (!*first) printf(" "); *first = 0;
    printf("%d", v);
}

int main(void) {
    printf("=== Graph BFS/DFS Demo ===\n\n");

    Graph *g = graph_create(6, 0);  /* 6 vertices, undirected */
    graph_add_edge_undirected(g, 0, 1, 1);
    graph_add_edge_undirected(g, 1, 2, 1);
    graph_add_edge_undirected(g, 0, 3, 1);
    graph_add_edge_undirected(g, 1, 4, 1);
    graph_add_edge_undirected(g, 2, 5, 1);
    graph_add_edge_undirected(g, 3, 4, 1);
    graph_add_edge_undirected(g, 4, 5, 1);

    printf("BFS from 0: ");
    int first = 1; graph_bfs(g, 0, print_vertex, &first); printf("\n");

    printf("DFS from 0: ");
    first = 1; graph_dfs(g, 0, print_vertex, &first); printf("\n");

    printf("DFS iterative from 0: ");
    first = 1; graph_dfs_iterative(g, 0, print_vertex, &first); printf("\n");

    printf("\nConnected: %s\n", graph_is_connected(g) ? "YES" : "NO");
    printf("Components: %d\n", graph_count_components(g));

    graph_destroy(g);
    printf("\n=== BFS/DFS Demo complete ===\n");
    return 0;
}
