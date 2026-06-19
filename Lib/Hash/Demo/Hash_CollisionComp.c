/*
 * Hash_CollisionComp.c — Collision Strategy Comparison
 *
 * Intentionally constructs keys that all hash to the same bucket to
 * stress-test each strategy. All keys are multiples of capacity=11,
 * so they collide in bucket 0.
 *
 * Comparison dimensions:
 *   - Open addressing: probe count grows under primary clustering
 *   - Separate chaining: chain length grows, search is O(L)
 *   - BST chaining: tree height grows logarithmically, search is O(log L)
 */

#include "../Hash.h"
#include "../OAHash.h"
#include "../ChainHash.h"
#include "../BSTHash.h"

static int capacity = 11;

static int makeCollidingKey(int i) { return capacity * (i + 1); }

static void section(const char *title) {
    printf("\n===== %s =====\n\n", title);
}

int main(void) {
    const int N = 20;
    int keys[20];
    for (int i = 0; i < N; i++) keys[i] = makeCollidingKey(i);

    /* ======== Open Addressing — Linear ======== */
    section("1. Open Addressing — Linear Probing");

    OATable *oa1 = oaCreate(capacity, hashInt, hashCompareInt, linearProbe);
    oa1->loadFactorThreshold = 2.0f;  /* Prevent auto-rehash during demo */
    printf("All %d keys hash to bucket 0. Linear probing forms a primary cluster.\n\n", N);

    for (int i = 0; i < N; i++) {
        long before = oa1->totalProbes;
        int ok = oaInsert(oa1, &keys[i], &keys[i]);
        long probes = oa1->totalProbes - before + 1;
        printf("  insert(%3d) ok=%d  probes=%-3ld  load=%.2f\n",
               keys[i], ok, probes, oaLoadFactor(oa1));
    }
    printf("\n");
    oaPrintStats(oa1);

    printf("\nSearch all %d keys:\n", N);
    long before = oa1->totalProbes;
    for (int i = 0; i < N; i++) oaSearch(oa1, &keys[i]);
    long total = oa1->totalProbes - before;
    printf("  Total probes for %d searches: %ld (avg %.2f per lookup)\n",
           N, total, (double)total / N);
    oaDestroy(oa1);

    /* ======== Open Addressing — Quadratic ======== */
    section("2. Open Addressing — Quadratic Probing");

    OATable *oa2 = oaCreate(capacity, hashInt, hashCompareInt, quadraticProbe);
    oa2->loadFactorThreshold = 2.0f;
    printf("Quadratic probing avoids primary clustering.\n\n");

    for (int i = 0; i < N; i++) {
        long before = oa2->totalProbes;
        int ok = oaInsert(oa2, &keys[i], &keys[i]);
        long probes = oa2->totalProbes - before + 1;
        printf("  insert(%3d) ok=%d  probes=%-3ld  load=%.2f\n",
               keys[i], ok, probes, oaLoadFactor(oa2));
    }
    printf("\n");
    oaPrintStats(oa2);
    oaDestroy(oa2);

    /* ======== Separate Chaining ======== */
    section("3. Separate Chaining");

    ChainTable *ch = chainCreate(capacity, hashInt, hashCompareInt);
    ch->loadFactorThreshold = 3.0f;
    printf("All keys chain in bucket 0. Search is O(L).\n\n");

    for (int i = 0; i < N; i++) {
        int ok = chainInsert(ch, &keys[i], &keys[i]);
        printf("  insert(%3d) ok=%d  (head-insert O(1))\n", keys[i], ok);
    }
    printf("\n");
    chainPrintStats(ch);
    chainPrintTable(ch);
    chainDestroy(ch);

    /* ======== BST Chaining ======== */
    section("4. BST-based Chaining");

    BSTHashTable *bh = bstHashCreate(capacity, hashInt, hashCompareInt);
    bh->loadFactorThreshold = 3.0f;
    printf("All keys form a BST in bucket 0. Search is O(log L).\n\n");

    for (int i = 0; i < N; i++) {
        int ok = bstHashInsert(bh, &keys[i], &keys[i]);
        printf("  insert(%3d) ok=%d\n", keys[i], ok);
    }
    printf("\n");
    bstHashPrintStats(bh);
    bstHashPrintTable(bh);
    bstHashDestroy(bh);

    /* ======== Summary ======== */
    section("Summary: Worst-Case Collision Behavior");
    printf("  Open Addressing (linear):  O(n) per insert with primary clustering\n");
    printf("  Open Addressing (quad):    O(n) per insert, no clustering\n");
    printf("  Separate Chaining:         O(1) insert, O(L) search\n");
    printf("  BST Chaining:              O(log L) search, O(log L) insert\n");
    printf("\nWhen high collision is expected, BST chaining provides\n");
    printf("the best worst-case guarantees.\n");

    return 0;
}
