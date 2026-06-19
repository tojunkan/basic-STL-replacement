#ifndef GRAPH_ADVANCED_H
#define GRAPH_ADVANCED_H

#include "Graph.h"

/* ========================================================================
   Advanced Graph Algorithms

   All operate on the Graph type from Graph.h. These are layered on top
   of the basic graph infrastructure and do not modify existing modules.
   ======================================================================== */

/* ========== Bipartite Graph ========== */

/** BFS-based bipartite check. Fills color[0..V-1] with 0/1.
 *  Returns 1 if bipartite, 0 otherwise. */
int graph_is_bipartite(const Graph *g, int *color);

/** Hungarian algorithm: maximum bipartite matching.
 *  Left side = vertices 0..leftSize-1, right side = leftSize..V-1.
 *  matchR[v] = matched left vertex or -1.
 *  Returns number of matched pairs. */
int graph_bipartite_match(const Graph *g, int leftSize, int *matchR);

/* ========== Maximum Flow (Dinic) ========== */

/**
 * Dinic max flow from s to t.
 * The graph must be directed with positive weights = capacities.
 * EDGE WEIGHTS ARE MODIFIED IN PLACE (residual).
 * Returns the max flow value.
 */
int graph_dinic_maxflow(Graph *g, int s, int t);

/** After maxflow, fill inS[0..V-1] with 1 if reachable from s in
 *  residual graph. Returns the min-cut capacity (= max flow). */
int graph_min_cut(const Graph *g, int s, int *inS);

/* ========== Strongly Connected Components ========== */

/** Tarjan's SCC: fills sccId[0..V-1] (0-indexed component IDs).
 *  Returns number of SCCs. O(V+E). */
int graph_scc_tarjan(const Graph *g, int *sccId);

/** Kosaraju's two-pass SCC: same output. O(V+E). */
int graph_scc_kosaraju(const Graph *g, int *sccId);

/* ========== Cut Vertices & Bridges (Tarjan) ========== */

/** Find articulation points. isCutVertex[0..V-1] = 1 if cut vertex.
 *  Returns number of cut vertices. O(V+E). */
int graph_find_cut_vertices(const Graph *g, int *isCutVertex);

typedef struct { int u; int v; } Bridge;

/** Find bridges (cut edges). Returns malloc'd array, *count = length.
 *  Caller frees the returned array. O(V+E). */
Bridge* graph_find_bridges(const Graph *g, int *count);

/* ========== Euler Path / Circuit ========== */

/**
 * Hierholzer's algorithm for Euler circuit.
 * Assumes the graph is undirected and an Euler circuit exists
 * (all vertices have even degree, graph is connected).
 * Returns vertex sequence of length edgeCount+1, or NULL on failure.
 * Caller frees the returned array. *len = sequence length.
 */
int* graph_euler_circuit(const Graph *g, int *len);

/** Euler path (allows exactly 2 odd-degree vertices as start/end). */
int* graph_euler_path(const Graph *g, int *len);

#endif /* GRAPH_ADVANCED_H */
