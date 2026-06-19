#ifndef GRAPH_H
#define GRAPH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ========================================================================
   Graph Library — Adjacency List + Optional Matrix

   Vertices are indexed 0..vertexCount-1. Edge weights are int.
   User data associated with vertices is managed externally (e.g., by a
   parallel array of void* or by using vertex index as key into a hash table).

   Storage modes:
     GRAPH_ADJLIST  — adjacency list only (default, O(V+E) space)
     GRAPH_MATRIX   — adjacency matrix (O(V²) space, built on demand)
   ======================================================================== */

/* ========== Constants ========== */

#define GRAPH_INF  0x3f3f3f3f       /* "Infinity" for unreachable vertices */

/* ========== Storage Mode ========== */

typedef enum {
    GRAPH_ADJLIST = 0,
    GRAPH_MATRIX  = 1
} GraphStorageMode;

/* ========== Types ========== */

/** A single node in the adjacency list (linked list) */
typedef struct AdjNode {
    int            to;        /* Target vertex */
    int            weight;    /* Edge weight */
    struct AdjNode *next;
} AdjNode;

/** The graph */
typedef struct {
    int              vertexCount;
    int              edgeCount;
    int              isDirected;   /* 0 = undirected, 1 = directed */
    AdjNode        **adjList;      /* Array of linked-list heads */

    /* Matrix (optional, allocated on demand by graph_build_matrix) */
    int             *matrix;       /* Flattened 2D: matrix[i*V + j] = weight */
    int              hasMatrix;    /* Whether the matrix is currently built */
} Graph;

/* ========== Lifecycle ========== */

Graph* graph_create(int vertexCount, int isDirected);
void   graph_destroy(Graph *g);
void   graph_clear_edges(Graph *g);      /* Remove all edges, keep vertices */

/* ========== Building ========== */

void graph_add_edge(Graph *g, int u, int v, int weight);
void graph_add_edge_undirected(Graph *g, int u, int v, int weight);

/** Build (or rebuild) the adjacency matrix. Call after adding all edges. */
void graph_build_matrix(Graph *g);

/** Get edge weight via matrix O(1). Returns GRAPH_INF if no edge. */
int  graph_get_weight(const Graph *g, int u, int v);
int  graph_has_edge(const Graph *g, int u, int v);

int  graph_vertex_count(const Graph *g);
int  graph_edge_count(const Graph *g);
int  graph_degree(const Graph *g, int u);

/* ========== Traversal ========== */

typedef void (*GraphVisitFunc)(int vertex, void *context);

void graph_bfs(const Graph *g, int start, GraphVisitFunc visit, void *ctx);
void graph_dfs(const Graph *g, int start, GraphVisitFunc visit, void *ctx);

/** Iterative DFS using an explicit stack (avoids recursion depth limits). */
void graph_dfs_iterative(const Graph *g, int start, GraphVisitFunc visit, void *ctx);

int graph_is_connected(const Graph *g);
int graph_count_components(const Graph *g);

#endif /* GRAPH_H */
