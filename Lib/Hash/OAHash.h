#ifndef OAHASH_H
#define OAHASH_H

#include "Hash.h"   /* HashFunc, KeyCompare, ProbeFunc, HashPair */

/* ========== Open Addressing Types ========== */

/** Slot status for open addressing (tombstone-based deletion) */
typedef enum {
    OA_EMPTY    = 0,
    OA_OCCUPIED = 1,
    OA_DELETED  = 2
} OAEntryStatus;

/** A single open-addressing slot: a key-value pair plus its tombstone status */
typedef struct {
    HashPair       pair;
    OAEntryStatus  status;
} OAEntry;

/** Open-addressing hash table */
typedef struct {
    OAEntry    *entries;              /* Flat array of slots             */
    int         capacity;             /* Number of slots (prime)         */
    int         size;                 /* Current number of key-value pairs */
    HashFunc    hashFunc;
    KeyCompare  keyCompare;
    ProbeFunc   probeFunc;            /* linearProbe / quadraticProbe / doubleHashProbe */
    float       loadFactorThreshold;  /* Default 0.75; triggers rehash when exceeded */
    long        totalProbes;          /* Cumulative probe count (educational) */
    int         rehashCount;          /* Number of rehash operations */
} OATable;

/* ========== Factory ========== */

/**
 * @brief Create an open-addressing hash table.
 * @param capacity     Initial capacity (adjusted to next prime)
 * @param hashFunc     Hash function (must not be NULL)
 * @param keyCompare   Key comparison (must not be NULL)
 * @param probeFunc    Probing strategy (must not be NULL)
 * @return New OATable*, or NULL on malloc failure
 */
OATable* oaCreate(int capacity, HashFunc hashFunc,
                  KeyCompare keyCompare, ProbeFunc probeFunc);

/* ========== Lifecycle ========== */

/** Destroy the table, freeing all internal memory. Does NOT free user key/value data. */
void oaDestroy(OATable *t);

/** Remove all entries but keep the table structure and capacity. */
void oaClear(OATable *t);

/* ========== Core Operations ========== */

/** Insert a key-value pair. Rejects duplicate keys. Returns 1 (ok), 0 (dup/malloc fail). */
int    oaInsert(OATable *t, const void *key, void *value);

/** Search for a key. Returns the stored value pointer, or NULL if not found. */
void*  oaSearch(const OATable *t, const void *key);

/** Delete a key. Returns 1 if found and deleted, 0 if not found. */
int    oaDelete(OATable *t, const void *key);

/** Check whether a key exists. Returns 1/0. */
int    oaContains(const OATable *t, const void *key);

/* ========== Statistics & Debug ========== */

int    oaSize(const OATable *t);
int    oaCapacity(const OATable *t);
double oaLoadFactor(const OATable *t);

/** Print formatted summary: capacity, size, load factor, probes, ASL, rehashes. */
void oaPrintStats(const OATable *t);

/** Print full table contents — each occupied/deleted slot. */
void oaPrintTable(const OATable *t);

#endif /* OAHASH_H */
