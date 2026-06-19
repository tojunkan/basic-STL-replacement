#include "GraphAlgos.h"
#include "../Queue/Queue.h"
#include <assert.h>

/* ========================================================================
   Internal Min-Heap for Dijkstra and Prim

   Stores {key, vertex} pairs, where key=distance for Dijkstra or
   key=min_edge_weight for Prim. This avoids the ELEMENT_TYPE macro
   limitation of Lib/PriorityQueue — each algorithm can use the same
   heap code with a different meaning for 'key'.

   Heap array grows dynamically (doubling strategy).
   ======================================================================== */

typedef struct { int key; int vertex; } HeapItem;

typedef struct {
    HeapItem *data;
    int       size;
    int       capacity;
} MinHeap;

static MinHeap* heap_create(int cap) {
    MinHeap *h = (MinHeap*)malloc(sizeof(MinHeap));
    if (!h) return NULL;
    h->capacity = cap < 8 ? 8 : cap;
    h->data = (HeapItem*)malloc((size_t)h->capacity * sizeof(HeapItem));
    if (!h->data) { free(h); return NULL; }
    h->size = 0;
    return h;
}

static void heap_destroy(MinHeap *h) { if (h) { free(h->data); free(h); } }
static int heap_empty(MinHeap *h) { return h->size == 0; }

static void heap_ensure_cap(MinHeap *h) {
    if (h->size < h->capacity) return;
    h->capacity *= 2;
    h->data = (HeapItem*)realloc(h->data, (size_t)h->capacity * sizeof(HeapItem));
}

static void heap_push(MinHeap *h, int key, int vertex) {
    heap_ensure_cap(h);
    int i = h->size++;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h->data[p].key <= key) break;
        h->data[i] = h->data[p];
        i = p;
    }
    h->data[i].key = key; h->data[i].vertex = vertex;
}

static HeapItem heap_pop(MinHeap *h) {
    HeapItem result = h->data[0];
    HeapItem last = h->data[--h->size];
    int i = 0;
    while (1) {
        int child = 2 * i + 1;
        if (child >= h->size) break;
        if (child + 1 < h->size && h->data[child + 1].key < h->data[child].key) child++;
        if (last.key <= h->data[child].key) break;
        h->data[i] = h->data[child];
        i = child;
    }
    h->data[i] = last;
    return result;
}

/* ========================================================================
   Shortest Path — SPResult helpers
   ======================================================================== */

void spresult_destroy(SPResult *r) {
    if (!r) return;
    free(r->dist); free(r->prev); free(r);
}

int* spresult_get_path(const SPResult *r, int target, int *outLen) {
    assert(r != NULL);
    if (target < 0 || target >= r->vertexCount || r->dist[target] == GRAPH_INF) {
        if (outLen) *outLen = 0; return NULL;
    }
    /* Count length by walking prev backwards */
    int len = 0;
    for (int v = target; v != -1; v = r->prev[v]) len++;
    int *path = (int*)malloc((size_t)len * sizeof(int));
    if (!path) { if (outLen) *outLen = 0; return NULL; }
    int idx = len - 1;
    for (int v = target; v != -1; v = r->prev[v]) path[idx--] = v;
    if (outLen) *outLen = len;
    return path;
}

static SPResult* spresult_create(int V) {
    SPResult *r = (SPResult*)malloc(sizeof(SPResult));
    if (!r) return NULL;
    r->dist = (int*)malloc((size_t)V * sizeof(int));
    r->prev = (int*)malloc((size_t)V * sizeof(int));
    if (!r->dist || !r->prev) { spresult_destroy(r); return NULL; }
    for (int i = 0; i < V; i++) { r->dist[i] = GRAPH_INF; r->prev[i] = -1; }
    r->vertexCount = V;
    return r;
}

/* ========================================================================
   Dijkstra — Heap-Optimized O((V+E) log V)
   ======================================================================== */

SPResult* graph_dijkstra(const Graph *g, int start) {
    assert(g != NULL && start >= 0 && start < g->vertexCount);
    int V = g->vertexCount;
    SPResult *r = spresult_create(V);
    if (!r) return NULL;
    r->dist[start] = 0;

    MinHeap *h = heap_create(V);
    if (!h) { spresult_destroy(r); return NULL; }
    heap_push(h, 0, start);

    while (!heap_empty(h)) {
        HeapItem item = heap_pop(h);
        int d = item.key, u = item.vertex;
        if (d > r->dist[u]) continue;  /* Outdated entry — skip */

        for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next) {
            int v = cur->to, w = cur->weight;
            if (r->dist[v] > r->dist[u] + w) {
                r->dist[v] = r->dist[u] + w;
                r->prev[v] = u;
                heap_push(h, r->dist[v], v);
            }
        }
    }
    heap_destroy(h);
    return r;
}

/* ========================================================================
   Floyd — All-Pairs Shortest Path O(V³) with Path Reconstruction
   ======================================================================== */

SPResult* graph_floyd(const Graph *g) {
    assert(g != NULL);
    int V = g->vertexCount;
    SPResult *r = spresult_create(V);
    if (!r) return NULL;

    /* r->dist flattened as dist[i*V + j].
       r->prev flattened as prev[i*V + j] = predecessor of j on i→j path */
    free(r->dist); free(r->prev);
    int total = V * V;
    r->dist = (int*)malloc((size_t)total * sizeof(int));
    r->prev = (int*)malloc((size_t)total * sizeof(int));
    if (!r->dist || !r->prev) { spresult_destroy(r); return NULL; }

    /* Initialize */
    for (int i = 0; i < total; i++) r->dist[i] = GRAPH_INF;
    for (int i = 0; i < V; i++) r->dist[i * V + i] = 0;
    for (int i = 0; i < total; i++) r->prev[i] = -1;

    for (int u = 0; u < V; u++)
        for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next) {
            r->dist[u * V + cur->to] = cur->weight;
            r->prev[u * V + cur->to] = u;  /* Direct predecessor */
        }

    /* Floyd triple loop */
    for (int k = 0; k < V; k++)
        for (int i = 0; i < V; i++)
            for (int j = 0; j < V; j++) {
                int ik = r->dist[i * V + k], kj = r->dist[k * V + j];
                if (ik == GRAPH_INF || kj == GRAPH_INF) continue;
                int via_k = ik + kj;
                if (via_k < r->dist[i * V + j]) {
                    r->dist[i * V + j] = via_k;
                    r->prev[i * V + j] = r->prev[k * V + j];
                }
            }
    return r;
}

int* graph_floyd_get_path(const SPResult *r, int i, int j, int *outLen) {
    assert(r != NULL);
    int V = r->vertexCount;
    if (i < 0 || i >= V || j < 0 || j >= V || r->dist[i * V + j] == GRAPH_INF) {
        if (outLen) *outLen = 0; return NULL;
    }
    /* Walk backwards from j to i using prev array */
    int len = 1;
    for (int cur = j; cur != i; cur = r->prev[i * V + cur]) len++;
    int *path = (int*)malloc((size_t)len * sizeof(int));
    if (!path) { if (outLen) *outLen = 0; return NULL; }
    int idx = len - 1; path[idx--] = j;
    for (int cur = j; cur != i; ) {
        cur = r->prev[i * V + cur]; path[idx--] = cur;
    }
    if (outLen) *outLen = len;
    return path;
}

/* ========================================================================
   Prim — Heap-Optimized O(E log V)
   ======================================================================== */

void mstresult_destroy(MSTResult *r) {
    if (!r) return;
    free(r->edges); free(r);
}

MSTResult* graph_prim(const Graph *g) {
    assert(g != NULL && !g->isDirected);  /* MST requires undirected graph */
    int V = g->vertexCount;
    MSTResult *r = (MSTResult*)malloc(sizeof(MSTResult));
    if (!r) return NULL;
    r->edges = (MSTEdge*)malloc((size_t)(V - 1) * sizeof(MSTEdge));
    if (!r->edges) { free(r); return NULL; }
    r->edgeCount   = 0;
    r->totalWeight = 0;
    r->vertexCount = V;

    int *visited = (int*)calloc((size_t)V, sizeof(int));
    int *minEdge = (int*)malloc((size_t)V * sizeof(int));  /* min edge to visited set */
    int *parent  = (int*)malloc((size_t)V * sizeof(int));  /* which visited vertex this connects to */
    if (!visited || !minEdge || !parent) {
        free(visited); free(minEdge); free(parent); mstresult_destroy(r); return NULL;
    }
    for (int i = 0; i < V; i++) { minEdge[i] = GRAPH_INF; parent[i] = -1; }

    MinHeap *h = heap_create(V);
    if (!h) { free(visited); free(minEdge); free(parent); mstresult_destroy(r); return NULL; }

    minEdge[0] = 0; heap_push(h, 0, 0);

    while (!heap_empty(h)) {
        HeapItem item = heap_pop(h);
        int u = item.vertex;
        if (visited[u]) continue;
        visited[u] = 1;

        if (parent[u] != -1) {
            r->edges[r->edgeCount].u = parent[u];
            r->edges[r->edgeCount].v = u;
            r->edges[r->edgeCount].w = minEdge[u];
            r->edgeCount++;
            r->totalWeight += minEdge[u];
        }

        for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next) {
            int v = cur->to, w = cur->weight;
            if (!visited[v] && w < minEdge[v]) {
                minEdge[v] = w; parent[v] = u;
                heap_push(h, w, v);
            }
        }
    }

    heap_destroy(h);
    free(visited); free(minEdge); free(parent);

    if (r->edgeCount < V - 1) { mstresult_destroy(r); return NULL; }  /* Disconnected */
    return r;
}

/* ========================================================================
   Kruskal — DSU-based O(E log E)
   ======================================================================== */

/* Collect all edges into a flat array for sorting */
typedef struct { int u, v, w; } EdgeRec;

static int edge_cmp(const void *a, const void *b) {
    return ((const EdgeRec*)a)->w - ((const EdgeRec*)b)->w;
}

MSTResult* graph_kruskal(const Graph *g) {
    assert(g != NULL && !g->isDirected);
    int V = g->vertexCount, E = g->edgeCount;
    MSTResult *r = (MSTResult*)malloc(sizeof(MSTResult));
    if (!r) return NULL;
    r->edges = (MSTEdge*)malloc((size_t)(V - 1) * sizeof(MSTEdge));
    if (!r->edges) { free(r); return NULL; }
    r->edgeCount   = 0;
    r->totalWeight = 0;
    r->vertexCount = V;

    /* Collect all edges (each undirected edge appears twice in adjList) */
    EdgeRec *edges = (EdgeRec*)malloc((size_t)E * 2 * sizeof(EdgeRec));
    if (!edges) { mstresult_destroy(r); return NULL; }
    int m = 0;
    for (int u = 0; u < V; u++)
        for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next)
            if (u < cur->to) {  /* Only take each undirected edge once */
                edges[m].u = u; edges[m].v = cur->to; edges[m].w = cur->weight;
                m++;
            }
    qsort(edges, (size_t)m, sizeof(EdgeRec), edge_cmp);

    DSU *dsu = dsu_create(V);
    if (!dsu) { free(edges); mstresult_destroy(r); return NULL; }

    for (int i = 0; i < m && r->edgeCount < V - 1; i++) {
        if (!dsu_same(dsu, edges[i].u, edges[i].v)) {
            dsu_unite(dsu, edges[i].u, edges[i].v);
            r->edges[r->edgeCount].u = edges[i].u;
            r->edges[r->edgeCount].v = edges[i].v;
            r->edges[r->edgeCount].w = edges[i].w;
            r->edgeCount++; r->totalWeight += edges[i].w;
        }
    }

    dsu_destroy(dsu); free(edges);

    if (r->edgeCount < V - 1) { mstresult_destroy(r); return NULL; }
    return r;
}

/* ========================================================================
   Topological Sort — Kahn's Algorithm
   ======================================================================== */

int* graph_topo_sort(const Graph *g, int *outLen) {
    assert(g != NULL);
    int V = g->vertexCount;
    int *indeg = (int*)calloc((size_t)V, sizeof(int));
    if (!indeg) { if (outLen) *outLen = 0; return NULL; }

    for (int u = 0; u < V; u++)
        for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next)
            indeg[cur->to]++;

    Queue *q = queue_create();
    if (!q) { free(indeg); if (outLen) *outLen = 0; return NULL; }

    for (int i = 0; i < V; i++)
        if (indeg[i] == 0) queue_push(q, (void*)(intptr_t)i);

    int *result = (int*)malloc((size_t)V * sizeof(int));
    if (!result) { queue_destroy(q); free(indeg); if (outLen) *outLen = 0; return NULL; }
    int idx = 0;

    while (!queue_empty(q)) {
        int u = (int)(intptr_t)queue_front(q); queue_pop(q);
        result[idx++] = u;
        for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next) {
            int v = cur->to;
            if (--indeg[v] == 0) queue_push(q, (void*)(intptr_t)v);
        }
    }

    queue_destroy(q); free(indeg);
    if (idx < V) { free(result); if (outLen) *outLen = 0; return NULL; }
    if (outLen) *outLen = idx;
    return result;
}

int graph_has_cycle(const Graph *g) {
    int len;
    int *order = graph_topo_sort(g, &len);
    int has_cycle = (order == NULL);
    free(order);
    return has_cycle;
}

/* ========================================================================
   Critical Path — AOE Network
   ======================================================================== */

int graph_critical_path(const Graph *g, int *ve, int *vl) {
    assert(g != NULL && ve != NULL && vl != NULL);
    int V = g->vertexCount;
    int *indeg = (int*)calloc((size_t)V, sizeof(int));
    int *outdeg = (int*)calloc((size_t)V, sizeof(int));
    if (!indeg || !outdeg) { free(indeg); free(outdeg); return -1; }

    for (int u = 0; u < V; u++)
        for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next)
            { indeg[cur->to]++; outdeg[u]++; }

    /* Step 1: Forward topo — compute ve (earliest start) */
    for (int i = 0; i < V; i++) ve[i] = 0;
    Queue *q = queue_create();
    for (int i = 0; i < V; i++) if (indeg[i] == 0) queue_push(q, (void*)(intptr_t)i);

    int *topo = (int*)malloc((size_t)V * sizeof(int));
    if (!topo) { free(indeg); free(outdeg); queue_destroy(q); return -1; }
    int idx = 0;

    while (!queue_empty(q)) {
        int u = (int)(intptr_t)queue_front(q); queue_pop(q);
        topo[idx++] = u;
        for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next) {
            int v = cur->to, w = cur->weight;
            if (ve[v] < ve[u] + w) ve[v] = ve[u] + w;
            if (--indeg[v] == 0) queue_push(q, (void*)(intptr_t)v);
        }
    }
    if (idx < V) { free(topo); free(indeg); free(outdeg); queue_destroy(q); return -1; }

    /* Step 2: Reverse topo — compute vl (latest start) */
    for (int i = 0; i < V; i++) vl[i] = ve[topo[idx - 1]];  /* Init to project end time */
    for (int i = 0; i < V; i++) if (outdeg[i] == 0) queue_push(q, (void*)(intptr_t)i);

    while (!queue_empty(q)) {
        int u = (int)(intptr_t)queue_front(q); queue_pop(q);
        for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next) {
            /* In reverse: v → u, where we stored u → v originally */
            /* Actually need reverse graph. Simpler: use topo order backwards */
        }
    }

    /* Alternative: use the stored topo order backwards */
    for (int i = idx - 1; i >= 0; i--) {
        int u = topo[i];
        for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next) {
            int v = cur->to, w = cur->weight;
            if (vl[u] > vl[v] - w) vl[u] = vl[v] - w;
        }
    }

    queue_destroy(q); free(topo); free(indeg); free(outdeg);
    return 0;
}
