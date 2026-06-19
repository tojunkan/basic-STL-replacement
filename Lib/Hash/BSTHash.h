#ifndef BSTHASH_H
#define BSTHASH_H

#include "Hash.h"   /* HashFunc, KeyCompare, HashPair */

/* ========== BST Chaining Types ========== */

/** BST node for a single bucket entry */
typedef struct BSTHashNode {
    HashPair           pair;
    struct BSTHashNode *left;
    struct BSTHashNode *right;
} BSTHashNode;

/** BST-based chaining hash table */
typedef struct {
    BSTHashNode **bstRoots;            /* Array of BST root pointers */
    int           capacity;
    int           size;                /* Number of stored key-value pairs */
    HashFunc      hashFunc;
    KeyCompare    keyCompare;
    float         loadFactorThreshold;  /* Default 0.75 */
    long          totalProbes;
    int           rehashCount;
} BSTHashTable;

/* ========== Factory ========== */

BSTHashTable* bstHashCreate(int capacity, HashFunc hashFunc,
                            KeyCompare keyCompare);

/* ========== Lifecycle ========== */

void bstHashDestroy(BSTHashTable *t);
void bstHashClear(BSTHashTable *t);

/* ========== Core Operations ========== */

int    bstHashInsert(BSTHashTable *t, const void *key, void *value);
void*  bstHashSearch(const BSTHashTable *t, const void *key);
int    bstHashDelete(BSTHashTable *t, const void *key);
int    bstHashContains(const BSTHashTable *t, const void *key);

/* ========== Statistics & Debug ========== */

int    bstHashSize(const BSTHashTable *t);
int    bstHashCapacity(const BSTHashTable *t);
double bstHashLoadFactor(const BSTHashTable *t);
void   bstHashPrintStats(const BSTHashTable *t);
void   bstHashPrintTable(const BSTHashTable *t);

#endif /* BSTHASH_H */
