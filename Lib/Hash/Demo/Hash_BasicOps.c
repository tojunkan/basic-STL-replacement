/*
 * Hash_BasicOps.c — Basic Insert / Search / Delete with All 3 Strategies
 *
 * Demonstrates the fundamental operations of hash tables across all three
 * collision resolution strategies. The same dataset is used for each.
 *
 * Operations demonstrated:
 *   1. Create tables (open addressing, separate chaining, BST chaining)
 *   2. Insert 10 integer keys
 *   3. Search for existing and non-existing keys
 *   4. Delete some keys
 *   5. Re-insert after deletion (tombstone reuse for open addressing)
 *   6. Print statistics and table contents
 */

#include "../Hash.h"
#include "../OAHash.h"
#include "../ChainHash.h"
#include "../BSTHash.h"

static void section(const char *title) {
    printf("\n----- %s -----\n\n", title);
}

static void insertBatchOATable(OATable *t, int *keys, int n) {
    for (int i = 0; i < n; i++)
        printf("  insert(%3d) -> %s\n", keys[i], oaInsert(t, &keys[i], &keys[i]) ? "ok" : "DUPLICATE");
}

static void searchBatchOATable(const OATable *t, int *keys, int n) {
    for (int i = 0; i < n; i++) {
        int *val = (int*)oaSearch(t, &keys[i]);
        printf("  search(%3d) -> %s", keys[i], val ? "found" : "NOT found");
        if (val) printf(" (value=%d)", *val);
        printf("\n");
    }
}

static int collidingKeys[] = {7, 14, 21, 35, 49, 56, 63, 77, 91, 98};

int main(void) {
    /* ======== Part 1: Open Addressing (quadratic probing) ======== */
    section("1. Open Addressing — Quadratic Probing");

    OATable *oa = oaCreate(7, hashInt, hashCompareInt, quadraticProbe);
    printf("Created: capacity=%d, probe=quadratic\n", oa->capacity);

    insertBatchOATable(oa, collidingKeys, 10);
    oaPrintStats(oa);

    printf("\nSearch test:\n");
    searchBatchOATable(oa, collidingKeys, 5);
    int nonexist = 999;
    printf("  search(999) -> %s\n", oaContains(oa, &nonexist) ? "found" : "NOT found (expected)");

    printf("\nDelete test (remove 7, 14, 21):\n");
    printf("  delete(7)  -> %s\n", oaDelete(oa, &collidingKeys[0]) ? "ok" : "not found");
    printf("  delete(14) -> %s\n", oaDelete(oa, &collidingKeys[1]) ? "ok" : "not found");
    printf("  delete(21) -> %s\n", oaDelete(oa, &collidingKeys[2]) ? "ok" : "not found");

    printf("\nRe-insert after delete (tombstones reused):\n");
    insertBatchOATable(oa, collidingKeys, 3);

    printf("\nFinal state:\n");
    oaPrintStats(oa);
    oaPrintTable(oa);
    oaDestroy(oa);

    /* ======== Part 2: Separate Chaining ======== */
    section("2. Separate Chaining");

    ChainTable *ch = chainCreate(7, hashInt, hashCompareInt);
    printf("Created: capacity=7 (linked-list buckets)\n");

    int *keys = collidingKeys;
    for (int i = 0; i < 10; i++)
        printf("  insert(%3d) -> %s\n", keys[i], chainInsert(ch, &keys[i], &keys[i]) ? "ok" : "DUPLICATE");
    chainPrintStats(ch);

    printf("\nSearch test:\n");
    for (int i = 0; i < 5; i++) {
        int *val = (int*)chainSearch(ch, &keys[i]);
        printf("  search(%3d) -> %s", keys[i], val ? "found" : "NOT found");
        if (val) printf(" (value=%d)", *val);
        printf("\n");
    }

    printf("\nDelete test:\n");
    printf("  delete(7)  -> %s\n", chainDelete(ch, &keys[0]) ? "ok" : "not found");
    printf("  delete(14) -> %s\n", chainDelete(ch, &keys[1]) ? "ok" : "not found");

    printf("\nFinal state:\n");
    chainPrintStats(ch);
    chainPrintTable(ch);
    chainDestroy(ch);

    /* ======== Part 3: BST Chaining ======== */
    section("3. BST-based Chaining");

    BSTHashTable *bh = bstHashCreate(7, hashInt, hashCompareInt);
    printf("Created: capacity=7 (BST buckets)\n");

    for (int i = 0; i < 10; i++)
        printf("  insert(%3d) -> %s\n", keys[i], bstHashInsert(bh, &keys[i], &keys[i]) ? "ok" : "DUPLICATE");
    bstHashPrintStats(bh);

    int extra[] = {28, 42, 70};
    printf("\nInsert additional keys:\n");
    for (int i = 0; i < 3; i++)
        printf("  insert(%3d) -> %s\n", extra[i], bstHashInsert(bh, &extra[i], &extra[i]) ? "ok" : "DUPLICATE");

    printf("\nSearch test:\n");
    for (int i = 0; i < 5; i++) {
        int *val = (int*)bstHashSearch(bh, &keys[i]);
        printf("  search(%3d) -> %s", keys[i], val ? "found" : "NOT found");
        if (val) printf(" (value=%d)", *val);
        printf("\n");
    }

    printf("\nFinal state:\n");
    bstHashPrintStats(bh);
    bstHashPrintTable(bh);
    bstHashDestroy(bh);

    printf("\n=== All 3 strategies demonstrated successfully. ===\n");
    return 0;
}
