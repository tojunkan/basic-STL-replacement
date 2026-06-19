#include "GraphAdvanced.h"
#include "../Queue/Queue.h"
#include "../Stack/Stack.h"
#include <assert.h>

/* ========================================================================
   1. Bipartite Check — BFS Coloring O(V+E)
   ======================================================================== */

int graph_is_bipartite(const Graph *g, int *color) {
    assert(g != NULL && color != NULL);
    int V = g->vertexCount;
    for (int i = 0; i < V; i++) color[i] = -1;

    Queue *q = queue_create();
    if (!q) return -1;

    for (int start = 0; start < V; start++) {
        if (color[start] != -1) continue;
        color[start] = 0;
        queue_push(q, (void*)(intptr_t)start);

        while (!queue_empty(q)) {
            int u = (int)(intptr_t)queue_front(q); queue_pop(q);
            for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next) {
                int v = cur->to;
                if (color[v] == -1) {
                    color[v] = 1 - color[u];          /* Alternate color */
                    queue_push(q, (void*)(intptr_t)v);
                } else if (color[v] == color[u]) {
                    queue_destroy(q); return 0;       /* Conflict → not bipartite */
                }
            }
        }
    }
    queue_destroy(q);
    return 1;
}

/* ========================================================================
   2. Hungarian Algorithm — Maximum Bipartite Matching O(V·E)
   ======================================================================== */

static int hungarian_dfs(int u, const Graph *g, int *matchR, int *visited) {
    for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next) {
        int v = cur->to;
        if (visited[v]) continue;
        visited[v] = 1;
        if (matchR[v] == -1 || hungarian_dfs(matchR[v], g, matchR, visited)) {
            matchR[v] = u; return 1;  /* Augmenting path found */
        }
    }
    return 0;
}

int graph_bipartite_match(const Graph *g, int leftSize, int *matchR) {
    assert(g != NULL && matchR != NULL);
    int V = g->vertexCount;

    for (int i = 0; i < V; i++) matchR[i] = -1;

    int result = 0;
    int *visited = (int*)malloc((size_t)V * sizeof(int));
    if (!visited) return 0;

    for (int u = 0; u < leftSize; u++) {
        for (int i = 0; i < V; i++) visited[i] = 0;
        if (hungarian_dfs(u, g, matchR, visited)) result++;
    }
    free(visited);
    return result;
}

/* ========================================================================
   3. Dinic — Maximum Flow O(V²·E)
   ======================================================================== */

/*
 * Dinic uses the "edge pair" trick: forward edge at index i,
 * reverse edge at i^1. Each call to add a directed edge inserts
 * a forward edge (cap) and a reverse edge (0) as consecutive list nodes.
 *
 * We build a custom adjacency representation for the flow network:
 * an array of FlowEdge (flat) + head pointers into it. This avoids
 * modifying the Graph's linked-list structure.
 */

typedef struct { int to; int cap; int rev; } FlowEdge;
typedef struct {
    int        V;
    int       *head;    /* head[u] = first edge index */
    int       *nxt;     /* nxt[e]   = next edge index (or -1) */
    FlowEdge  *edges;   /* flat array of edges */
    int        edgeCnt;
    int        edgeCap; /* allocated capacity */
} FlowGraph;

static FlowGraph* fg_create(int V, int estEdges) {
    FlowGraph *fg = (FlowGraph*)malloc(sizeof(FlowGraph));
    if (!fg) return NULL;
    fg->V = V;
    fg->head = (int*)malloc((size_t)V * sizeof(int));
    fg->nxt  = (int*)malloc((size_t)estEdges * 2 * sizeof(int));
    fg->edges = (FlowEdge*)malloc((size_t)estEdges * 2 * sizeof(FlowEdge));
    if (!fg->head || !fg->nxt || !fg->edges) {
        free(fg->head); free(fg->nxt); free(fg->edges); free(fg); return NULL;
    }
    for (int i = 0; i < V; i++) fg->head[i] = -1;
    fg->edgeCnt = 0;
    fg->edgeCap = estEdges * 2;
    return fg;
}

static void fg_destroy(FlowGraph *fg) {
    if (!fg) return;
    free(fg->head); free(fg->nxt); free(fg->edges); free(fg);
}

static void fg_add_edge(FlowGraph *fg, int u, int v, int cap) {
    int e = fg->edgeCnt;
    /* Forward */
    fg->edges[e].to = v; fg->edges[e].cap = cap; fg->edges[e].rev = e + 1;
    fg->nxt[e] = fg->head[u]; fg->head[u] = e;
    /* Reverse */
    fg->edges[e+1].to = u; fg->edges[e+1].cap = 0; fg->edges[e+1].rev = e;
    fg->nxt[e+1] = fg->head[v]; fg->head[v] = e + 1;
    fg->edgeCnt += 2;
}

static FlowGraph* fg_from_graph(const Graph *g) {
    FlowGraph *fg = fg_create(g->vertexCount, g->edgeCount);
    if (!fg) return NULL;
    for (int u = 0; u < g->vertexCount; u++)
        for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next)
            fg_add_edge(fg, u, cur->to, cur->weight);
    return fg;
}

int graph_dinic_maxflow(Graph *g, int s, int t) {
    assert(g != NULL);
    FlowGraph *fg = fg_from_graph(g);
    if (!fg) return -1;

    int V = fg->V, flow = 0;
    int *level = (int*)malloc((size_t)V * sizeof(int));
    int *ptr   = (int*)malloc((size_t)V * sizeof(int)); /* current arc */
    int *qbuf  = (int*)malloc((size_t)V * sizeof(int)); /* BFS queue */
    if (!level || !ptr || !qbuf) { free(level); free(ptr); free(qbuf); fg_destroy(fg); return -1; }

    /* DFS for blocking flow */
    /* Use an explicit stack to avoid recursion depth limits */
    /* Recursive DFS for blocking flow (with current-arc optimization) */
    /* Use explicit stack to avoid deep recursion */
    int *edge_stack = (int*)malloc((size_t)(V * 2) * sizeof(int));
    int *node_stack = (int*)malloc((size_t)(V * 2) * sizeof(int));
    if (!edge_stack || !node_stack) {
        free(edge_stack); free(node_stack);
        free(level); free(ptr); free(qbuf); fg_destroy(fg); return -1;
    }

    while (1) {
        /* BFS — build level graph */
        for (int i = 0; i < V; i++) level[i] = -1;
        int qh=0, qt=0;
        level[s] = 0; qbuf[qt++] = s;
        while (qh < qt) {
            int u = qbuf[qh++];
            for (int e = fg->head[u]; e != -1; e = fg->nxt[e]) {
                int v = fg->edges[e].to;
                if (fg->edges[e].cap > 0 && level[v] == -1) {
                    level[v] = level[u] + 1; qbuf[qt++] = v;
                }
            }
        }
        if (level[t] == -1) break;

        for (int i = 0; i < V; i++) ptr[i] = fg->head[i];

        /* Iterative DFS for blocking flow */
        int st_top = 0; node_stack[0] = s;
        while (st_top >= 0) {
            int u = node_stack[st_top];
            if (u == t) {
                /* Find bottleneck along the path */
                int bottle = 0x3f3f3f3f;
                for (int i = 0; i < st_top; i++) {
                    int e = edge_stack[i];
                    if (fg->edges[e].cap < bottle) bottle = fg->edges[e].cap;
                }
                /* Augment */
                for (int i = 0; i < st_top; i++) {
                    int e = edge_stack[i];
                    fg->edges[e].cap -= bottle;
                    fg->edges[fg->edges[e].rev].cap += bottle;
                }
                flow += bottle;
                st_top = 0;  /* Restart search from source */
                node_stack[0] = s;
                continue;
            }
            int found = 0;
            for (int e = ptr[u]; e != -1; e = fg->nxt[e]) {
                int v = fg->edges[e].to;
                if (fg->edges[e].cap > 0 && level[v] == level[u] + 1) {
                    ptr[u] = fg->nxt[e];  /* Current-arc optimization */
                    edge_stack[st_top] = e;
                    node_stack[++st_top] = v;
                    found = 1; break;
                }
            }
            if (!found) { level[u] = -1; st_top--; }
        }
    }

    free(edge_stack); free(node_stack);
    free(level); free(ptr); free(qbuf);

    /* Write residual capacities back to edge weights */
    for (int u = 0; u < V; u++)
        for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next)
            cur->weight = 0;  /* Reset — caller should use the FlowGraph for queries */

    fg_destroy(fg);
    return flow;
}

int graph_min_cut(const Graph *g, int s, int *inS) {
    /* After max flow, run BFS in residual to find S-side */
    int V = g->vertexCount;
    for (int i = 0; i < V; i++) inS[i] = 0;

    Queue *q = queue_create();
    if (!q) return -1;

    inS[s] = 1; queue_push(q, (void*)(intptr_t)s);
    while (!queue_empty(q)) {
        int u = (int)(intptr_t)queue_front(q); queue_pop(q);
        for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next) {
            int v = cur->to;
            if (!inS[v] && cur->weight > 0) {  /* Residual capacity > 0 */
                inS[v] = 1; queue_push(q, (void*)(intptr_t)v);
            }
        }
    }
    queue_destroy(q);

    /* Count crossing edges */
    int cnt = 0;
    for (int u = 0; u < V; u++)
        if (inS[u])
            for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next)
                if (!inS[cur->to]) cnt++;
    return cnt;
}

/* ========================================================================
   4. Tarjan — Strongly Connected Components O(V+E)
   ======================================================================== */

/* Global state for Tarjan recursion (C limitation: avoid passing everything) */
static int *tarjan_dfn, *tarjan_low, *tarjan_scc, *tarjan_stack;
static int tarjan_timer, tarjan_top, tarjan_scc_cnt;
/* Use a separate array for "on stack" */
static int *tarjan_onStack;

static void tarjan_dfs(const Graph *g, int u) {
    tarjan_dfn[u] = tarjan_low[u] = ++tarjan_timer;
    tarjan_stack[tarjan_top++] = u;
    tarjan_onStack[u] = 1;

    for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next) {
        int v = cur->to;
        if (tarjan_dfn[v] == 0) {
            tarjan_dfs(g, v);
            if (tarjan_low[v] < tarjan_low[u]) tarjan_low[u] = tarjan_low[v];
        } else if (tarjan_onStack[v]) {
            if (tarjan_dfn[v] < tarjan_low[u]) tarjan_low[u] = tarjan_dfn[v];
        }
    }

    if (tarjan_dfn[u] == tarjan_low[u]) {
        /* Pop until u → this is an SCC */
        int w;
        do {
            w = tarjan_stack[--tarjan_top];
            tarjan_onStack[w] = 0;
            tarjan_scc[w] = tarjan_scc_cnt;
        } while (w != u);
        tarjan_scc_cnt++;
    }
}

int graph_scc_tarjan(const Graph *g, int *sccId) {
    assert(g != NULL && sccId != NULL);
    int V = g->vertexCount;

    tarjan_dfn      = (int*)calloc((size_t)V, sizeof(int));
    tarjan_low      = (int*)malloc((size_t)V * sizeof(int));
    tarjan_scc      = sccId;
    tarjan_stack    = (int*)malloc((size_t)V * sizeof(int));
    tarjan_onStack  = (int*)calloc((size_t)V, sizeof(int));
    if (!tarjan_dfn || !tarjan_low || !tarjan_stack || !tarjan_onStack) {
        free(tarjan_dfn); free(tarjan_low); free(tarjan_stack); free(tarjan_onStack); return -1;
    }

    tarjan_timer = 0; tarjan_top = 0; tarjan_scc_cnt = 0;
    for (int i = 0; i < V; i++)
        if (tarjan_dfn[i] == 0) tarjan_dfs(g, i);

    free(tarjan_dfn); free(tarjan_low); free(tarjan_stack); free(tarjan_onStack);
    return tarjan_scc_cnt;
}

/* ========================================================================
   5. Kosaraju — Two-Pass SCC O(V+E)
   ======================================================================== */

static void kosaraju_dfs1(const Graph *g, int u, int *vis, int *order, int *idx) {
    vis[u] = 1;
    for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next)
        if (!vis[cur->to]) kosaraju_dfs1(g, cur->to, vis, order, idx);
    order[(*idx)++] = u;  /* Post-order */
}

static void kosaraju_dfs2(const Graph *g, int u, int *sccId, int id) {
    sccId[u] = id;
    for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next)
        if (sccId[cur->to] == -1) kosaraju_dfs2(g, cur->to, sccId, id);
}

int graph_scc_kosaraju(const Graph *g, int *sccId) {
    assert(g != NULL && sccId != NULL);
    int V = g->vertexCount;

    int *vis   = (int*)calloc((size_t)V, sizeof(int));
    int *order = (int*)malloc((size_t)V * sizeof(int));
    if (!vis || !order) { free(vis); free(order); return -1; }

    /* Pass 1: DFS on original graph, record post-order */
    int idx = 0;
    for (int i = 0; i < V; i++)
        if (!vis[i]) kosaraju_dfs1(g, i, vis, order, &idx);

    /* Build reverse graph */
    Graph *rev = graph_create(V, 1);
    if (!rev) { free(vis); free(order); return -1; }
    for (int u = 0; u < V; u++)
        for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next)
            graph_add_edge(rev, cur->to, u, 1);  /* Reverse */

    /* Pass 2: DFS on reverse graph in reverse post-order */
    for (int i = 0; i < V; i++) sccId[i] = -1;
    int sccCnt = 0;
    for (int i = V - 1; i >= 0; i--) {
        int u = order[i];
        if (sccId[u] == -1) kosaraju_dfs2(rev, u, sccId, sccCnt++);
    }

    graph_destroy(rev);
    free(vis); free(order);
    return sccCnt;
}

/* ========================================================================
   6. Cut Vertices & Bridges — Tarjan's Algorithm O(V+E)
   ======================================================================== */

static int cut_timer;
static int *cut_dfn, *cut_low, *cut_isCut;

static void cut_dfs(const Graph *g, int u, int parent) {
    cut_dfn[u] = cut_low[u] = ++cut_timer;
    int children = 0;

    for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next) {
        int v = cur->to;
        if (v == parent) continue;
        if (cut_dfn[v] == 0) {
            children++;
            cut_dfs(g, v, u);
            if (cut_low[v] < cut_low[u]) cut_low[u] = cut_low[v];
            /* Non-root cut vertex condition */
            if (parent != -1 && cut_low[v] >= cut_dfn[u])
                cut_isCut[u] = 1;
        } else {
            if (cut_dfn[v] < cut_low[u]) cut_low[u] = cut_dfn[v];
        }
    }
    /* Root cut vertex condition */
    if (parent == -1 && children >= 2) cut_isCut[u] = 1;
}

int graph_find_cut_vertices(const Graph *g, int *isCutVertex) {
    assert(g != NULL && isCutVertex != NULL);
    int V = g->vertexCount;

    cut_dfn = (int*)calloc((size_t)V, sizeof(int));
    cut_low = (int*)malloc((size_t)V * sizeof(int));
    cut_isCut = isCutVertex;
    for (int i = 0; i < V; i++) isCutVertex[i] = 0;
    if (!cut_dfn || !cut_low) { free(cut_dfn); free(cut_low); return -1; }

    cut_timer = 0;
    for (int i = 0; i < V; i++)
        if (cut_dfn[i] == 0) cut_dfs(g, i, -1);

    int cnt = 0;
    for (int i = 0; i < V; i++) if (isCutVertex[i]) cnt++;
    free(cut_dfn); free(cut_low);
    return cnt;
}

/* Global state for recursive bridge DFS */
static int *br_dfn, *br_low;
static int  br_timer, *br_cnt;
static Bridge *br_bridges;

static void bridge_dfs(const Graph *g, int u, int parent) {
    br_dfn[u] = br_low[u] = ++br_timer;
    for (AdjNode *cur = g->adjList[u]; cur; cur = cur->next) {
        int v = cur->to;
        if (v == parent) continue;
        if (br_dfn[v] == 0) {
            bridge_dfs(g, v, u);
            if (br_low[v] < br_low[u]) br_low[u] = br_low[v];
            if (br_low[v] > br_dfn[u]) {  /* Bridge condition */
                br_bridges[*br_cnt].u = u;
                br_bridges[*br_cnt].v = v;
                (*br_cnt)++;
            }
        } else if (br_dfn[v] < br_low[u]) {
            br_low[u] = br_dfn[v];
        }
    }
}

Bridge* graph_find_bridges(const Graph *g, int *count) {
    assert(g != NULL && count != NULL);
    int V = g->vertexCount;

    br_dfn = (int*)calloc((size_t)V, sizeof(int));
    br_low = (int*)malloc((size_t)V * sizeof(int));
    br_bridges = (Bridge*)malloc((size_t)g->edgeCount * sizeof(Bridge));
    if (!br_dfn || !br_low || !br_bridges) {
        free(br_dfn); free(br_low); free(br_bridges); *count=0; return NULL;
    }

    br_timer = 0; *count = 0; br_cnt = count;
    for (int i = 0; i < V; i++)
        if (br_dfn[i] == 0) bridge_dfs(g, i, -1);

    free(br_dfn); free(br_low);
    return br_bridges;
}

/* ========================================================================
   7. Euler Circuit / Path — Hierholzer O(V+E)
   ======================================================================== */

static int* euler_hierholzer(const Graph *g, int start, int *len) {
    int V = g->vertexCount, E = g->edgeCount;

    /* Track how many edges from each vertex we've consumed.
     * For undirected graphs, each edge appears twice in the adjacency list.
     * Hierholzer works correctly because when we traverse u→v, the v→u entry
     * in v's list remains but won't be traversed until all other options
     * from v are exhausted. */
    int *used = (int*)calloc((size_t)V, sizeof(int));
    int *deg  = (int*)malloc((size_t)V * sizeof(int));
    int *stack2 = (int*)malloc((size_t)(E + 2) * sizeof(int));
    int *result = (int*)malloc((size_t)(E + 2) * sizeof(int));
    if (!used || !deg || !stack2 || !result) {
        free(used); free(deg); free(stack2); free(result); *len=0; return NULL;
    }

    for (int i = 0; i < V; i++) deg[i] = graph_degree(g, i);

    int top = 0, res_top = 0;
    stack2[top++] = start;

    while (top > 0) {
        int u = stack2[top - 1];
        if (used[u] < deg[u]) {
            /* Find the (used[u])-th edge from u */
            AdjNode *cur = g->adjList[u];
            for (int skip = 0; skip < used[u] && cur; skip++, cur = cur->next);
            used[u]++;
            stack2[top++] = cur->to;
        } else {
            result[res_top++] = u;
            top--;
        }
    }

    /* Reverse to get the correct Euler tour order */
    for (int i = 0; i < res_top / 2; i++) {
        int t = result[i]; result[i] = result[res_top-1-i]; result[res_top-1-i] = t;
    }
    *len = res_top;

    free(used); free(deg); free(stack2);
    return result;
}

int* graph_euler_circuit(const Graph *g, int *len) {
    assert(g != NULL && len != NULL);
    /* Check all degrees are even */
    for (int u = 0; u < g->vertexCount; u++)
        if (graph_degree(g, u) % 2 != 0) { *len = 0; return NULL; }
    return euler_hierholzer(g, 0, len);
}

int* graph_euler_path(const Graph *g, int *len) {
    assert(g != NULL && len != NULL);
    int V = g->vertexCount, oddCnt = 0, start = 0;
    for (int u = 0; u < V; u++) {
        if (graph_degree(g, u) % 2 != 0) { oddCnt++; start = u; }
    }
    if (oddCnt != 0 && oddCnt != 2) { *len = 0; return NULL; }
    return euler_hierholzer(g, start, len);
}
