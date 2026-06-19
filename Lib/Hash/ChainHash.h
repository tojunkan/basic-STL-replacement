#ifndef CHAINHASH_H
#define CHAINHASH_H

#include "Hash.h"   /* HashFunc, KeyCompare, HashPair */

/* ========== Separate Chaining Types ========== */

/** Linked-list node for a chain bucket (dummy-head pattern) */
typedef struct ChainNode {
    HashPair         pair;    /* pair.key = NULL for dummy head */
    struct ChainNode *next;
} ChainNode;

/** Separate-chaining hash table */
typedef struct {
    ChainNode  **chainHeads;          /* Array of dummy-head pointers */
    int          capacity;
    int          size;                /* Number of stored key-value pairs */
    HashFunc     hashFunc;
    KeyCompare   keyCompare;
    float        loadFactorThreshold;  /* Default 0.75; rehash when avg chain > 1.0 */
    long         totalProbes;         /* Cumulative probe count */
    int          rehashCount;
} ChainTable;

/* ========== Factory ========== */

ChainTable* chainCreate(int capacity, HashFunc hashFunc,
                        KeyCompare keyCompare);

/* ========== Lifecycle ========== */

void chainDestroy(ChainTable *t);
void chainClear(ChainTable *t);

/* ========== Core Operations ========== */

int    chainInsert(ChainTable *t, const void *key, void *value);
void*  chainSearch(const ChainTable *t, const void *key);
int    chainDelete(ChainTable *t, const void *key);
int    chainContains(const ChainTable *t, const void *key);

/* ========== Statistics & Debug ========== */

int    chainSize(const ChainTable *t);
int    chainCapacity(const ChainTable *t);
double chainLoadFactor(const ChainTable *t);
void   chainPrintStats(const ChainTable *t);
void   chainPrintTable(const ChainTable *t);

#endif /* CHAINHASH_H */
