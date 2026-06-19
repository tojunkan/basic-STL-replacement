/*
 * Hash_Benchmark.c — Performance Comparison: 3 Hash Strategies
 *
 * Benchmarks all three hash table strategies across multiple workloads.
 * Uses clock() for timing.
 *
 * Workloads:
 *   1. Random insert (N=20000)
 *   2. Sequential search (50000 random queries)
 *   3. Worst-case collision (all keys hash to same bucket)
 *
 * Metrics: insert time, search time, load factor, rehash count, ASL.
 * Produces real data for OAHash.md, ChainHash.md, and BSTHash.md.
 */

#include "../Hash.h"
#include "../OAHash.h"
#include "../ChainHash.h"
#include "../BSTHash.h"
#include <time.h>

#define N_INSERT   20000
#define N_SEARCH   50000
#define COLLIDE    11

static void generateRandom(int *arr, int n) {
    for (int i = 0; i < n; i++) arr[i] = rand() % 100000000 + 1;
}

static double elapsed(clock_t start) {
    return (double)(clock() - start) / CLOCKS_PER_SEC;
}

static void section(const char *title) {
    printf("\n  --- %s ---\n", title);
}

int main(void) {
    srand((unsigned)time(NULL));

    int data[N_INSERT], queries[N_SEARCH];
    generateRandom(data, N_INSERT);
    generateRandom(queries, N_SEARCH);

    printf("=================================================================\n");
    printf("  Hash Table Benchmark — 3 Strategies\n");
    printf("  N_insert=%d, N_search=%d\n", N_INSERT, N_SEARCH);
    printf("=================================================================\n");

    /* ========================================================================
       1. Random Insert
       ======================================================================== */
    printf("\n  --- 1. Random Insert (N=%d) ---\n", N_INSERT);
    printf("  %-28s %10s %10s %10s %10s\n",
           "Strategy", "Time(s)", "Capacity", "Load", "Rehashes");
    printf("  %-28s %10s %10s %10s %10s\n",
           "--------", "------", "--------", "----", "--------");

    /* Open Addressing — Linear */
    {
        OATable *t = oaCreate(32, hashInt, hashCompareInt, linearProbe);
        clock_t t0 = clock();
        for (int i = 0; i < N_INSERT; i++) oaInsert(t, &data[i], &data[i]);
        double et = elapsed(t0);
        printf("  %-28s %10.4f %10d %9.3f %10d\n",
               "Open Addr (linear)", et, t->capacity, oaLoadFactor(t), t->rehashCount);
        oaDestroy(t);
    }
    /* Open Addressing — Quadratic */
    {
        OATable *t = oaCreate(32, hashInt, hashCompareInt, quadraticProbe);
        clock_t t0 = clock();
        for (int i = 0; i < N_INSERT; i++) oaInsert(t, &data[i], &data[i]);
        double et = elapsed(t0);
        printf("  %-28s %10.4f %10d %9.3f %10d\n",
               "Open Addr (quadratic)", et, t->capacity, oaLoadFactor(t), t->rehashCount);
        oaDestroy(t);
    }
    /* Open Addressing — Double Hash */
    {
        OATable *t = oaCreate(32, hashInt, hashCompareInt, doubleHashProbe);
        clock_t t0 = clock();
        for (int i = 0; i < N_INSERT; i++) oaInsert(t, &data[i], &data[i]);
        double et = elapsed(t0);
        printf("  %-28s %10.4f %10d %9.3f %10d\n",
               "Open Addr (double)", et, t->capacity, oaLoadFactor(t), t->rehashCount);
        oaDestroy(t);
    }
    /* Separate Chaining */
    {
        ChainTable *t = chainCreate(32, hashInt, hashCompareInt);
        clock_t t0 = clock();
        for (int i = 0; i < N_INSERT; i++) chainInsert(t, &data[i], &data[i]);
        double et = elapsed(t0);
        printf("  %-28s %10.4f %10d %9.3f %10d\n",
               "Separate Chaining", et, t->capacity, chainLoadFactor(t), t->rehashCount);
        chainDestroy(t);
    }
    /* BST Chaining */
    {
        BSTHashTable *t = bstHashCreate(32, hashInt, hashCompareInt);
        clock_t t0 = clock();
        for (int i = 0; i < N_INSERT; i++) bstHashInsert(t, &data[i], &data[i]);
        double et = elapsed(t0);
        printf("  %-28s %10.4f %10d %9.3f %10d\n",
               "BST Chaining", et, t->capacity, bstHashLoadFactor(t), t->rehashCount);
        bstHashDestroy(t);
    }

    /* ========================================================================
       2. Search Benchmark
       ======================================================================== */
    printf("\n  --- 2. Search (50k queries) ---\n");
    printf("  %-28s %10s %10s\n", "Strategy", "Time(s)", "Avg Probes");
    printf("  %-28s %10s %10s\n", "--------", "------", "----------");

    /* Open Addressing — Linear */
    {
        OATable *t = oaCreate(N_INSERT * 2, hashInt, hashCompareInt, linearProbe);
        for (int i = 0; i < N_INSERT; i++) oaInsert(t, &data[i], &data[i]);
        long before = t->totalProbes;
        clock_t t0 = clock();
        int found = 0;
        for (int i = 0; i < N_SEARCH; i++)
            if (oaSearch(t, &queries[i])) found++;
        double et = elapsed(t0);
        long probes = t->totalProbes - before;
        printf("  %-28s %10.4f %9.2f  (found %d/%d)\n",
               "Open Addr (linear)", et, (double)probes / N_SEARCH, found, N_SEARCH);
        oaDestroy(t);
    }
    /* Separate Chaining */
    {
        ChainTable *t = chainCreate(N_INSERT, hashInt, hashCompareInt);
        for (int i = 0; i < N_INSERT; i++) chainInsert(t, &data[i], &data[i]);
        long before = t->totalProbes;
        clock_t t0 = clock();
        int found = 0;
        for (int i = 0; i < N_SEARCH; i++)
            if (chainSearch(t, &queries[i])) found++;
        double et = elapsed(t0);
        long probes = t->totalProbes - before;
        printf("  %-28s %10.4f %9.2f  (found %d/%d)\n",
               "Separate Chaining", et, (double)probes / N_SEARCH, found, N_SEARCH);
        chainDestroy(t);
    }
    /* BST Chaining */
    {
        BSTHashTable *t = bstHashCreate(N_INSERT, hashInt, hashCompareInt);
        for (int i = 0; i < N_INSERT; i++) bstHashInsert(t, &data[i], &data[i]);
        long before = t->totalProbes;
        clock_t t0 = clock();
        int found = 0;
        for (int i = 0; i < N_SEARCH; i++)
            if (bstHashSearch(t, &queries[i])) found++;
        double et = elapsed(t0);
        long probes = t->totalProbes - before;
        printf("  %-28s %10.4f %9.2f  (found %d/%d)\n",
               "BST Chaining", et, (double)probes / N_SEARCH, found, N_SEARCH);
        bstHashDestroy(t);
    }

    /* ========================================================================
       3. Worst-Case Collision
       ======================================================================== */
    printf("\n  --- 3. Worst-Case Collision (all keys map to bucket 0) ---\n");

    int nC = N_INSERT / 100;
    int *cKeys = (int*)malloc(sizeof(int) * nC);
    for (int i = 0; i < nC; i++) cKeys[i] = COLLIDE * (i + 1);

    printf("  Inserting %d colliding keys...\n", nC);
    printf("  %-28s %10s %10s\n", "Strategy", "Time(s)", "Search(s)");
    printf("  %-28s %10s %10s\n", "--------", "------", "---------");

    /* Open Addressing */
    {
        OATable *t = oaCreate(COLLIDE * 2, hashInt, hashCompareInt, linearProbe);
        clock_t t0 = clock();
        for (int i = 0; i < nC; i++) oaInsert(t, &cKeys[i], &cKeys[i]);
        double tIns = elapsed(t0);
        clock_t t1 = clock();
        int found = 0;
        for (int i = 0; i < nC; i++) found += oaSearch(t, &cKeys[i]) ? 1 : 0;
        double tSearch = elapsed(t1);
        printf("  %-28s %10.4f %10.4f  (found %d)\n",
               "Open Addr (linear)", tIns, tSearch, found);
        oaDestroy(t);
    }
    /* Separate Chaining */
    {
        ChainTable *t = chainCreate(COLLIDE, hashInt, hashCompareInt);
        clock_t t0 = clock();
        for (int i = 0; i < nC; i++) chainInsert(t, &cKeys[i], &cKeys[i]);
        double tIns = elapsed(t0);
        clock_t t1 = clock();
        int found = 0;
        for (int i = 0; i < nC; i++) found += chainSearch(t, &cKeys[i]) ? 1 : 0;
        double tSearch = elapsed(t1);
        printf("  %-28s %10.4f %10.4f  (found %d)\n",
               "Separate Chaining", tIns, tSearch, found);
        chainDestroy(t);
    }
    /* BST Chaining */
    {
        BSTHashTable *t = bstHashCreate(COLLIDE, hashInt, hashCompareInt);
        clock_t t0 = clock();
        for (int i = 0; i < nC; i++) bstHashInsert(t, &cKeys[i], &cKeys[i]);
        double tIns = elapsed(t0);
        clock_t t1 = clock();
        int found = 0;
        for (int i = 0; i < nC; i++) found += bstHashSearch(t, &cKeys[i]) ? 1 : 0;
        double tSearch = elapsed(t1);
        printf("  %-28s %10.4f %10.4f  (found %d)\n",
               "BST Chaining", tIns, tSearch, found);
        bstHashDestroy(t);
    }

    free(cKeys);
    printf("\n=================================================================\n");
    printf("  Benchmark complete.\n");
    printf("=================================================================\n");
    return 0;
}
