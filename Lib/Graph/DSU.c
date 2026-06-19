#include "DSU.h"
#include <assert.h>

/* ========================================================================
   Standard DSU — Path Compression + Union by Size
   ======================================================================== */

DSU* dsu_create(int n) {
    assert(n > 0);
    DSU *d = (DSU*)malloc(sizeof(DSU));
    if (!d) { fprintf(stderr, "Error: dsu_create: malloc failed\n"); return NULL; }
    d->parent = (int*)malloc((size_t)n * sizeof(int));
    d->size   = (int*)malloc((size_t)n * sizeof(int));
    if (!d->parent || !d->size) {
        fprintf(stderr, "Error: dsu_create: malloc failed for arrays\n");
        free(d->parent); free(d->size); free(d); return NULL;
    }
    for (int i = 0; i < n; i++) { d->parent[i] = i; d->size[i] = 1; }
    d->count = n;
    return d;
}

void dsu_destroy(DSU *d) {
    if (!d) return;
    free(d->parent); free(d->size); free(d);
}

int dsu_find(DSU *d, int x) {
    assert(d != NULL);
    /* Path compression: point x directly to the root */
    if (d->parent[x] != x) d->parent[x] = dsu_find(d, d->parent[x]);
    return d->parent[x];
}

void dsu_unite(DSU *d, int a, int b) {
    assert(d != NULL);
    a = dsu_find(d, a); b = dsu_find(d, b);
    if (a == b) return;
    /* Union by size: smaller tree hangs under the larger one */
    if (d->size[a] < d->size[b]) { int t = a; a = b; b = t; }
    d->parent[b] = a;
    d->size[a] += d->size[b];
}

int dsu_same(DSU *d, int a, int b) {
    assert(d != NULL);
    return dsu_find(d, a) == dsu_find(d, b);
}

int dsu_set_count(DSU *d) {
    assert(d != NULL);
    int cnt = 0;
    for (int i = 0; i < d->count; i++) if (d->parent[i] == i) cnt++;
    return cnt;
}

int dsu_set_size(DSU *d, int x) {
    assert(d != NULL);
    return d->size[dsu_find(d, x)];
}

/* ========================================================================
   Weighted DSU — Relations in a Modulo-3 Ring
   ======================================================================== */

WeightedDSU* wdsu_create(int n) {
    assert(n > 0);
    WeightedDSU *d = (WeightedDSU*)malloc(sizeof(WeightedDSU));
    if (!d) { fprintf(stderr, "Error: wdsu_create: malloc failed\n"); return NULL; }
    d->parent = (int*)malloc((size_t)n * sizeof(int));
    d->rel    = (int*)calloc((size_t)n, sizeof(int));
    if (!d->parent || !d->rel) {
        fprintf(stderr, "Error: wdsu_create: malloc failed for arrays\n");
        free(d->parent); free(d->rel); free(d); return NULL;
    }
    for (int i = 0; i < n; i++) d->parent[i] = i;
    d->count = n;
    return d;
}

void wdsu_destroy(WeightedDSU *d) {
    if (!d) return;
    free(d->parent); free(d->rel); free(d);
}

int wdsu_find(WeightedDSU *d, int x) {
    assert(d != NULL);
    if (d->parent[x] == x) return x;
    int root = wdsu_find(d, d->parent[x]);
    /* When climbing up, accumulate the relation chain:
     *   rel[x] = (rel[x] + rel[original_parent]) % 3
     * After compression, x points to root. The relation from x to root
     * is the sum of relations along the path. */
    d->rel[x] = (d->rel[x] + d->rel[d->parent[x]]) % 3;
    return d->parent[x] = root;
}

int wdsu_unite(WeightedDSU *d, int x, int y, int type) {
    assert(d != NULL);
    /* type: 0=same, 1=x eats y, 2=x is eaten by y */
    int rx = wdsu_find(d, x), ry = wdsu_find(d, y);
    if (rx == ry) {
        /* Already in same set — verify consistency */
        return (d->rel[x] - d->rel[y] + 3) % 3 == type;
    }
    /* Merge: rx → ry. Derive rel[rx] from the known relations:
     *   rel[x] + rel[rx] ≡ type + rel[y] (mod 3)
     * → rel[rx] = (type - rel[x] + rel[y] + 3) % 3 */
    d->parent[rx] = ry;
    d->rel[rx] = (type - d->rel[x] + d->rel[y] + 3) % 3;
    return 1;
}

int wdsu_relation(WeightedDSU *d, int x, int y) {
    assert(d != NULL);
    if (wdsu_find(d, x) != wdsu_find(d, y)) return -1;
    return (d->rel[x] - d->rel[y] + 3) % 3;
}
