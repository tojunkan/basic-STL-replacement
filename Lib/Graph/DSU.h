#ifndef DSU_H
#define DSU_H

#include <stdio.h>
#include <stdlib.h>

/* ========================================================================
   Disjoint Set Union (Union-Find)

   DSU — standard union-find with path compression + union by size.
     Nearly O(1) amortized per operation.

   WeightedDSU — extends DSU with a relation array (0=同类, 1=吃父亲,
     2=被父亲吃 in the modulo-3 food-chain model). Used for problems
     like "food chain" and "criminal gangs" where elements have typed
     relationships.
   ======================================================================== */

/* ========== Standard DSU ========== */

typedef struct {
    int *parent;   /* parent[x] = representative; root if parent[x]==x */
    int *size;     /* size[x] = subtree size (only valid for roots) */
    int  count;    /* Number of elements */
} DSU;

DSU* dsu_create(int n);
void dsu_destroy(DSU *d);
int  dsu_find(DSU *d, int x);
void dsu_unite(DSU *d, int a, int b);
int  dsu_same(DSU *d, int a, int b);
int  dsu_set_count(DSU *d);      /* Number of disjoint sets */
int  dsu_set_size(DSU *d, int x); /* Size of the set containing x */

/* ========== Weighted DSU (for food chain / typed relations) ========== */

/*
 * Relation values (modulo 3):
 *   0 — x and its parent are of the same type
 *   1 — x eats its parent
 *   2 — x is eaten by its parent
 *
 * Usage:
 *   wdsu_unite(x, y, 0) → declare x and y are same type
 *   wdsu_unite(x, y, 1) → declare x eats y
 *   wdsu_relation(x, y) → returns 0/1/2 as above, or -1 if unrelated
 */

typedef struct {
    int *parent;
    int *rel;      /* rel[x] = relation from x to parent[x] */
    int  count;
} WeightedDSU;

WeightedDSU* wdsu_create(int n);
void wdsu_destroy(WeightedDSU *d);
int  wdsu_find(WeightedDSU *d, int x);  /* Updates rel along the path */
int  wdsu_unite(WeightedDSU *d, int x, int y, int type);
     /* Returns 0 if contradicts existing info, 1 on success */
int  wdsu_relation(WeightedDSU *d, int x, int y);
     /* Returns 0/1/2, or -1 if not in same set */

#endif /* DSU_H */
