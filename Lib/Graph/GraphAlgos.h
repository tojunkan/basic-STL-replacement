#ifndef GRAPH_ALGOS_H
#define GRAPH_ALGOS_H

#include "Graph.h"
#include "DSU.h"

/* ========================================================================
   Graph Algorithms Library

   All algorithms operate on the Graph type from Graph.h and are
   independent of each other. Link only the ones you need.
   ======================================================================== */

/* ========== Shortest Path Results ========== */

typedef struct {
    int  *dist;        /* dist[v] = shortest distance from source, GRAPH_INF if unreachable */
    int  *prev;        /* prev[v] = predecessor on shortest path, -1 if none */
    int   vertexCount;
} SPResult;

void  spresult_destroy(SPResult *r);
int*  spresult_get_path(const SPResult *r, int target, int *outLen);
      /* Returns malloc'd array of vertex IDs from source to target.
         Caller frees the returned array. *outLen receives the length. */

/* ========== Minimum Spanning Tree Results ========== */

typedef struct {
    int  u, v, w;      /* Edge endpoints and weight */
} MSTEdge;

typedef struct {
    MSTEdge *edges;     /* Array of edges in the MST */
    int      edgeCount; /* = vertexCount-1 if connected */
    int      totalWeight;
    int      vertexCount;
} MSTResult;

void mstresult_destroy(MSTResult *r);

/* ========== Shortest Path Algorithms ========== */

SPResult* graph_dijkstra(const Graph *g, int start);
SPResult* graph_floyd(const Graph *g);

/** Extract path from Floyd result (r->dist is treated as flattened V×V matrix). */
int* graph_floyd_get_path(const SPResult *r, int i, int j, int *outLen);

/* ========== MST Algorithms ========== */

MSTResult* graph_prim(const Graph *g);     /* Heap-optimized O(E log V) */
MSTResult* graph_kruskal(const Graph *g);  /* DSU-based O(E log E) */

/* ========== Topological Sort & Critical Path ========== */

int*  graph_topo_sort(const Graph *g, int *outLen);
      /* Returns malloc'd array of vertex IDs in topological order.
         Returns NULL if the graph has a cycle. */

int   graph_has_cycle(const Graph *g);

/* Critical path for AOE (Activity On Edge) networks.
 * Edge weight = activity duration.
 * ve[i] = earliest start time of event i (must be pre-allocated, V elements)
 * vl[i] = latest start time of event i (must be pre-allocated, V elements)
 * Returns: 0 if DAG (success), -1 if cycle detected. */
int   graph_critical_path(const Graph *g, int *ve, int *vl);

#endif /* GRAPH_ALGOS_H */
