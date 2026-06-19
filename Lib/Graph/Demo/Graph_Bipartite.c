/*
 * Graph_Bipartite.c — Bipartite Check & Maximum Matching
 */
#include "../Graph.h"
#include "../GraphAdvanced.h"

int main(void) {
    printf("=== Bipartite Graph Demo ===\n\n");

    /* --- Part 1: Bipartite Check --- */
    printf("--- Bipartite Coloring ---\n");
    Graph *g = graph_create(6, 0);
    graph_add_edge_undirected(g,0,1,1); graph_add_edge_undirected(g,1,2,1);
    graph_add_edge_undirected(g,2,3,1); graph_add_edge_undirected(g,3,4,1);
    graph_add_edge_undirected(g,4,5,1); graph_add_edge_undirected(g,5,0,1);
    int color[6];
    int ok = graph_is_bipartite(g, color);
    printf("6-cycle is bipartite? %s\n", ok ? "YES" : "NO");
    if (ok) {
        printf("Colors: ");
        for(int i=0;i<6;i++) printf("%d ", color[i]);
        printf("\n");
    }
    graph_clear_edges(g);

    /* Add an odd cycle (triangle) → not bipartite */
    graph_add_edge_undirected(g,0,1,1); graph_add_edge_undirected(g,1,2,1);
    graph_add_edge_undirected(g,2,0,1);
    ok = graph_is_bipartite(g, color);
    printf("Triangle is bipartite? %s\n\n", ok ? "YES" : "NO");
    graph_destroy(g);

    /* --- Part 2: Maximum Matching --- */
    printf("--- Maximum Bipartite Matching ---\n");
    Graph *bg = graph_create(6, 1);
    graph_add_edge(bg,0,3,1); graph_add_edge(bg,0,4,1);
    graph_add_edge(bg,1,3,1); graph_add_edge(bg,1,5,1);
    graph_add_edge(bg,2,4,1);
    printf("Left: 0,1,2  Right: 3,4,5\nEdges: 0-3,0-4,1-3,1-5,2-4\n");

    int matchR[6];
    int matches = graph_bipartite_match(bg, 3, matchR);
    printf("Max matching = %d\n", matches);
    for (int i=3; i<6; i++)
        if (matchR[i]!=-1) printf("  %d matched with %d\n", matchR[i], i);
    graph_destroy(bg);

    printf("\n=== Bipartite Demo complete ===\n");
    return 0;
}
