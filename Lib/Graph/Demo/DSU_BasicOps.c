/*
 * DSU_BasicOps.c — Union-Find Demo
 *
 * Part 1: Standard DSU — unite and query
 * Part 2: Weighted DSU — food chain simulation
 *   Input: N animals, K statements. type 1=same, type 2=X eats Y.
 *   Count false statements.
 */
#include "../DSU.h"

int main(void) {
    printf("=== DSU (Union-Find) Demo ===\n\n");

    /* --- Standard DSU --- */
    printf("--- Part 1: Standard DSU ---\n");
    DSU *d = dsu_create(6);
    dsu_unite(d, 0, 1); dsu_unite(d, 1, 2);
    dsu_unite(d, 3, 4);
    printf("  unite(0,1), unite(1,2), unite(3,4)\n");
    printf("  same(0,2) = %d (expected: 1)\n", dsu_same(d, 0, 2));
    printf("  same(0,3) = %d (expected: 0)\n", dsu_same(d, 0, 3));
    printf("  set count = %d\n", dsu_set_count(d));
    printf("  set size(0) = %d\n", dsu_set_size(d, 0));
    dsu_destroy(d);

    /* --- Weighted DSU (food chain) --- */
    printf("\n--- Part 2: Weighted DSU (food chain) ---\n");
    WeightedDSU *wd = wdsu_create(10);
    /* Known: 1 eats 2, 2 eats 3 → 1 eats 3 (by transitivity) */
    int ok = wdsu_unite(wd, 1, 2, 1);  /* 1 eats 2 */
    printf("  unite(1 eats 2) → %s\n", ok ? "ok" : "contradiction");
    ok = wdsu_unite(wd, 2, 3, 1);      /* 2 eats 3 */
    printf("  unite(2 eats 3) → %s\n", ok ? "ok" : "contradiction");
    /* Now check: 1 should eat 3 */
    int rel = wdsu_relation(wd, 1, 3);
    printf("  relation(1,3) = %d (expected: 1 = eats)\n", rel);
    /* Try a contradiction: say 3 eats 1 */
    ok = wdsu_unite(wd, 3, 1, 1);
    printf("  unite(3 eats 1) → %s (expected: contradiction)\n",
           ok ? "ok" : "contradiction");
    wdsu_destroy(wd);

    printf("\n=== DSU Demo complete ===\n");
    return 0;
}
