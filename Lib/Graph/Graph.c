#include "Graph.h"
#include "../Queue/Queue.h"
#include "../Stack/Stack.h"
#include <assert.h>

/* ========================================================================
   Graph — Adjacency List Implementation
   ======================================================================== */

static AdjNode* new_adj_node(int to, int weight) {
    AdjNode *node = (AdjNode*)malloc(sizeof(AdjNode));
    if (!node) { fprintf(stderr, "Error: Graph: malloc failed for AdjNode\n"); return NULL; }
    node->to = to; node->weight = weight; node->next = NULL;
    return node;
}

/* ========================================================================
   Lifecycle
   ======================================================================== */

Graph* graph_create(int n, int isDirected) {
    assert(n > 0);
    Graph *g = (Graph*)malloc(sizeof(Graph));
    if (!g) { fprintf(stderr, "Error: graph_create: malloc failed\n"); return NULL; }
    g->vertexCount = n;
    g->edgeCount   = 0;
    g->isDirected  = isDirected;
    g->adjList = (AdjNode**)calloc((size_t)n, sizeof(AdjNode*));
    if (!g->adjList) {
        fprintf(stderr, "Error: graph_create: malloc failed for adjList\n");
        free(g); return NULL;
    }
    g->matrix    = NULL;
    g->hasMatrix = 0;
    return g;
}

void graph_destroy(Graph *g) {
    if (!g) return;
    /* Free adjacency lists */
    for (int i = 0; i < g->vertexCount; i++) {
        AdjNode *cur = g->adjList[i];
        while (cur) { AdjNode *t = cur; cur = cur->next; free(t); }
    }
    free(g->adjList);
    free(g->matrix);
    free(g);
}

void graph_clear_edges(Graph *g) {
    assert(g != NULL);
    for (int i = 0; i < g->vertexCount; i++) {
        AdjNode *cur = g->adjList[i];
        while (cur) { AdjNode *t = cur; cur = cur->next; free(t); }
        g->adjList[i] = NULL;
    }
    g->edgeCount = 0;
    if (g->matrix) memset(g->matrix, 0, (size_t)g->vertexCount * g->vertexCount * sizeof(int));
}

/* ========================================================================
   Building
   ======================================================================== */

/* Internal: insert edge at head of adjacency list (O(1)) */
static void adjlist_insert(Graph *g, int u, int v, int w) {
    AdjNode *node = new_adj_node(v, w);
    if (!node) return;
    node->next = g->adjList[u];
    g->adjList[u] = node;
}

void graph_add_edge(Graph *g, int u, int v, int weight) {
    assert(g != NULL);
    assert(u >= 0 && u < g->vertexCount);
    assert(v >= 0 && v < g->vertexCount);
    adjlist_insert(g, u, v, weight);
    if (!g->isDirected) adjlist_insert(g, v, u, weight);
    g->edgeCount++;
}

void graph_add_edge_undirected(Graph *g, int u, int v, int weight) {
    adjlist_insert(g, u, v, weight);
    adjlist_insert(g, v, u, weight);
    g->edgeCount++;
}

void graph_build_matrix(Graph *g) {
    assert(g != NULL);
    int V = g->vertexCount;
    int size = V * V;
    free(g->matrix);
    g->matrix = (int*)malloc((size_t)size * sizeof(int));
    if (!g->matrix) {
        fprintf(stderr, "Error: graph_build_matrix: malloc failed for %d entries\n", size);
        return;
    }
    /* Initialize: no edges (INF), diagonal = 0 */
    for (int i = 0; i < size; i++) g->matrix[i] = GRAPH_INF;
    for (int i = 0; i < V; i++) g->matrix[i * V + i] = 0;
    /* Fill from adjacency list */
    for (int u = 0; u < V; u++)
        for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next)
            g->matrix[u * V + cur->to] = cur->weight;
    g->hasMatrix = 1;
}

int graph_get_weight(const Graph *g, int u, int v) {
    assert(g != NULL && g->hasMatrix);
    return g->matrix[u * g->vertexCount + v];
}

int graph_has_edge(const Graph *g, int u, int v) {
    if (g->hasMatrix) return graph_get_weight(g, u, v) != GRAPH_INF;
    for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next)
        if (cur->to == v) return 1;
    return 0;
}

int graph_vertex_count(const Graph *g) { return g ? g->vertexCount : 0; }
int graph_edge_count(const Graph *g)   { return g ? g->edgeCount   : 0; }

int graph_degree(const Graph *g, int u) {
    assert(g != NULL);
    int d = 0;
    for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next) d++;
    return d;
}

/* ========================================================================
   BFS — Level-order traversal using Lib/Queue
   ======================================================================== */

void graph_bfs(const Graph *g, int start, GraphVisitFunc visit, void *ctx) {
    assert(g != NULL && visit != NULL);
    int V = g->vertexCount;
    int *visited = (int*)calloc((size_t)V, sizeof(int));
    if (!visited) { fprintf(stderr, "Error: graph_bfs: malloc failed\n"); return; }

    Queue *q = queue_create();
    if (!q) { free(visited); return; }

    visited[start] = 1;
    /* Pack start into void* (small int → pointer cast, safe for indexing) */
    queue_push(q, (void*)(intptr_t)start);

    while (!queue_empty(q)) {
        int u = (int)(intptr_t)queue_front(q); queue_pop(q);
        visit(u, ctx);
        for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next) {
            int v = cur->to;
            if (!visited[v]) {
                visited[v] = 1;
                queue_push(q, (void*)(intptr_t)v);
            }
        }
    }
    queue_destroy(q);
    free(visited);
}

/* ========================================================================
   DFS — Recursive + Iterative (using Lib/Stack)
   ======================================================================== */

static void dfs_recursive(const Graph *g, int u, int *visited,
                          GraphVisitFunc visit, void *ctx) {
    visited[u] = 1;
    visit(u, ctx);
    for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next) {
        int v = cur->to;
        if (!visited[v]) dfs_recursive(g, v, visited, visit, ctx);
    }
}

void graph_dfs(const Graph *g, int start, GraphVisitFunc visit, void *ctx) {
    assert(g != NULL && visit != NULL);
    int V = g->vertexCount;
    int *visited = (int*)calloc((size_t)V, sizeof(int));
    if (!visited) { fprintf(stderr, "Error: graph_dfs: malloc failed\n"); return; }
    dfs_recursive(g, start, visited, visit, ctx);
    free(visited);
}

void graph_dfs_iterative(const Graph *g, int start, GraphVisitFunc visit, void *ctx) {
    assert(g != NULL && visit != NULL);
    int V = g->vertexCount;
    int *visited = (int*)calloc((size_t)V, sizeof(int));
    if (!visited) { fprintf(stderr, "Error: graph_dfs_iter: malloc failed\n"); return; }

    Stack *st = stack_create();
    if (!st) { free(visited); return; }

    stack_push(st, (void*)(intptr_t)start);

    while (!stack_empty(st)) {
        int u = (int)(intptr_t)stack_top(st); stack_pop(st);
        if (visited[u]) continue;
        visited[u] = 1;
        visit(u, ctx);
        /* Push neighbors in reverse order so first neighbor is visited first */
        /* First count neighbors to push in reverse */
        int cnt = 0; AdjNode *tmp[1024]; /* reasonable upper bound for a single push batch */
        for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next) {
            if (!visited[cur->to] && cnt < 1024) tmp[cnt++] = cur;
        }
        for (int i = cnt - 1; i >= 0; i--)
            stack_push(st, (void*)(intptr_t)tmp[i]->to);
    }
    stack_destroy(st);
    free(visited);
}

/* ========================================================================
   Connectivity
   ======================================================================== */

int graph_is_connected(const Graph *g) {
    assert(g != NULL);
    int V = g->vertexCount;
    int *visited = (int*)calloc((size_t)V, sizeof(int));
    if (!visited) return 0;

    /* BFS from vertex 0 — count visited */
    Queue *q = queue_create();
    visited[0] = 1; queue_push(q, (void*)(intptr_t)0);
    int cnt = 0;
    while (!queue_empty(q)) {
        int u = (int)(intptr_t)queue_front(q); queue_pop(q); cnt++;
        for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next)
            if (!visited[cur->to]) { visited[cur->to] = 1; queue_push(q, (void*)(intptr_t)cur->to); }
    }
    queue_destroy(q);
    free(visited);
    return cnt == V;
}

int graph_count_components(const Graph *g) {
    assert(g != NULL);
    int V = g->vertexCount, comp = 0;
    int *visited = (int*)calloc((size_t)V, sizeof(int));
    if (!visited) return -1;

    for (int i = 0; i < V; i++) {
        if (visited[i]) continue;
        comp++;
        /* BFS from i */
        Queue *q = queue_create();
        visited[i] = 1; queue_push(q, (void*)(intptr_t)i);
        while (!queue_empty(q)) {
            int u = (int)(intptr_t)queue_front(q); queue_pop(q);
            for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next)
                if (!visited[cur->to]) { visited[cur->to] = 1; queue_push(q, (void*)(intptr_t)cur->to); }
        }
        queue_destroy(q);
    }
    free(visited);
    return comp;
}
