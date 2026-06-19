#include "OAHash.h"
#include <assert.h>

/* ========================================================================
   Open Addressing Hash Table

   Keys and values are stored directly in a flat array of OAEntry slots.
   Collisions are resolved by probing: linear, quadratic, or double-hash.
   Deleted slots use tombstone (OA_DELETED) to avoid breaking probe chains.
   Rehashes when load factor exceeds threshold (default 0.75).

   Balance convention: BF = height(left) - height(right) — not used here.
   ======================================================================== */

/* ========================================================================
   Math Helpers — Prime Number Utilities
   ======================================================================== */

static int isPrime(int n) {
    if (n <= 1) return 0;
    if (n <= 3) return 1;
    if (n % 2 == 0 || n % 3 == 0) return 0;
    for (int i = 5; i * i <= n; i += 6)
        if (n % i == 0 || n % (i + 2) == 0) return 0;
    return 1;
}

static int nextPrime(int n) {
    if (n < 7) return 7;
    while (!isPrime(n)) n++;
    return n;
}

/* ========================================================================
   Internal Probe Helpers
   ======================================================================== */

/**
 * @brief Find the slot containing a key (for search / delete).
 * @return Slot index if found, -1 if not present.
 */
static int findSlot(const OATable *t, const void *key, int *outProbes) {
    int hash = (int)(t->hashFunc(key) % (unsigned)t->capacity);
    int probes = 0;

    for (int step = 0; step < t->capacity; step++) {
        int pos = t->probeFunc(hash, step, t->capacity);
        probes++;

        if (t->entries[pos].status == OA_EMPTY) {
            if (outProbes) *outProbes = probes;
            return -1;
        }
        if (t->entries[pos].status == OA_OCCUPIED &&
            t->keyCompare(t->entries[pos].pair.key, key) == 0) {
            if (outProbes) *outProbes = probes;
            return pos;
        }
        /* OA_DELETED: keep probing */
    }
    if (outProbes) *outProbes = probes;
    return -1;
}

/**
 * @brief Find a slot suitable for insertion (EMPTY or DELETED).
 *        Also checks for duplicate key.
 * @return Slot index on success, -1 if duplicate, -2 if table is full.
 */
static int findEmptyForInsert(const OATable *t, const void *key, int *outProbes) {
    int hash = (int)(t->hashFunc(key) % (unsigned)t->capacity);
    int firstDeleted = -1;
    int probes = 0;

    for (int step = 0; step < t->capacity; step++) {
        int pos = t->probeFunc(hash, step, t->capacity);
        probes++;

        if (t->entries[pos].status == OA_EMPTY) {
            int target = (firstDeleted != -1) ? firstDeleted : pos;
            if (outProbes) *outProbes = probes;
            return target;
        }
        if (t->entries[pos].status == OA_DELETED) {
            if (firstDeleted == -1) firstDeleted = pos;
        }
        if (t->entries[pos].status == OA_OCCUPIED &&
            t->keyCompare(t->entries[pos].pair.key, key) == 0) {
            if (outProbes) *outProbes = probes;
            return -1;  /* Duplicate key */
        }
    }
    if (outProbes) *outProbes = probes;
    if (firstDeleted != -1) return firstDeleted;
    return -2;  /* Table completely full */
}

/* ========================================================================
   Rehash — Grow and Re-distribute
   ======================================================================== */

static int rehash(OATable *t, int newCapacity) {
    newCapacity = nextPrime(newCapacity);

    OAEntry *newEntries = (OAEntry*)calloc((size_t)newCapacity, sizeof(OAEntry));
    if (!newEntries) {
        fprintf(stderr, "Error: oaRehash: malloc failed for %d entries\n", newCapacity);
        return 0;
    }
    for (int i = 0; i < newCapacity; i++)
        newEntries[i].status = OA_EMPTY;

    int oldCapacity = t->capacity;
    OAEntry *oldEntries = t->entries;

    t->entries = newEntries;
    t->capacity = newCapacity;
    t->size = 0;

    for (int i = 0; i < oldCapacity; i++) {
        if (oldEntries[i].status == OA_OCCUPIED) {
            int slot = findEmptyForInsert(t, oldEntries[i].pair.key, NULL);
            if (slot < 0) {
                fprintf(stderr, "Error: oaRehash: unexpected insertion failure\n");
                free(newEntries);
                t->entries = oldEntries;
                t->capacity = oldCapacity;
                return 0;
            }
            t->entries[slot] = oldEntries[i];
            t->size++;
        }
    }
    free(oldEntries);
    t->rehashCount++;
    return 1;
}

/* ========================================================================
   Factory & Lifecycle
   ======================================================================== */

OATable* oaCreate(int capacity, HashFunc hashFunc,
                  KeyCompare keyCompare, ProbeFunc probeFunc) {
    assert(hashFunc != NULL);
    assert(keyCompare != NULL);
    assert(probeFunc != NULL);

    OATable *t = (OATable*)malloc(sizeof(OATable));
    if (!t) {
        fprintf(stderr, "Error: oaCreate: malloc failed for OATable\n");
        return NULL;
    }

    capacity = nextPrime(capacity);
    t->entries = (OAEntry*)calloc((size_t)capacity, sizeof(OAEntry));
    if (!t->entries) {
        fprintf(stderr, "Error: oaCreate: malloc failed for %d entries\n", capacity);
        free(t);
        return NULL;
    }
    for (int i = 0; i < capacity; i++)
        t->entries[i].status = OA_EMPTY;

    t->capacity            = capacity;
    t->size                = 0;
    t->hashFunc            = hashFunc;
    t->keyCompare          = keyCompare;
    t->probeFunc           = probeFunc;
    t->loadFactorThreshold = 0.75f;
    t->totalProbes         = 0;
    t->rehashCount         = 0;

    return t;
}

void oaDestroy(OATable *t) {
    if (!t) return;
    free(t->entries);
    free(t);
}

void oaClear(OATable *t) {
    if (!t) return;
    for (int i = 0; i < t->capacity; i++)
        t->entries[i].status = OA_EMPTY;
    t->size = 0;
    t->totalProbes = 0;
}

/* ========================================================================
   Core Operations
   ======================================================================== */

int oaInsert(OATable *t, const void *key, void *value) {
    assert(t != NULL);
    assert(key != NULL);

    /* Pre-insert rehash if load factor would exceed threshold */
    if ((float)(t->size + 1) / t->capacity > t->loadFactorThreshold) {
        if (!rehash(t, t->capacity * 2)) return 0;
    }

    int probes = 0;
    int slot = findEmptyForInsert(t, key, &probes);
    t->totalProbes += probes;

    if (slot == -1) return 0;   /* Duplicate */
    if (slot == -2) {
        /* Table full: force rehash and retry */
        if (!rehash(t, t->capacity * 2)) return 0;
        probes = 0;
        slot = findEmptyForInsert(t, key, &probes);
        t->totalProbes += probes;
        if (slot < 0) return 0;
    }

    t->entries[slot].pair.key   = key;
    t->entries[slot].pair.value = value;
    t->entries[slot].status     = OA_OCCUPIED;
    t->size++;
    return 1;
}

void* oaSearch(const OATable *t, const void *key) {
    assert(t != NULL);
    assert(key != NULL);

    int probes = 0;
    int slot = findSlot(t, key, &probes);
    ((OATable*)t)->totalProbes += probes;  /* Const-cast for stats (logically const) */
    return (slot >= 0) ? t->entries[slot].pair.value : NULL;
}

int oaDelete(OATable *t, const void *key) {
    assert(t != NULL);
    assert(key != NULL);

    int probes = 0;
    int slot = findSlot(t, key, &probes);
    t->totalProbes += probes;
    if (slot < 0) return 0;

    t->entries[slot].status = OA_DELETED;
    t->size--;
    return 1;
}

int oaContains(const OATable *t, const void *key) {
    return oaSearch(t, key) != NULL;
}

/* ========================================================================
   Statistics & Debug
   ======================================================================== */

int oaSize(const OATable *t) {
    return t ? t->size : 0;
}

int oaCapacity(const OATable *t) {
    return t ? t->capacity : 0;
}

double oaLoadFactor(const OATable *t) {
    if (!t || t->capacity == 0) return 0.0;
    return (double)t->size / t->capacity;
}

void oaPrintStats(const OATable *t) {
    if (!t) { printf("OATable: NULL\n"); return; }

    printf("=== Open Addressing Statistics ===\n");
    printf("  Capacity:       %d\n", t->capacity);
    printf("  Size:           %d\n", t->size);
    printf("  Load Factor:    %.3f\n", oaLoadFactor(t));
    printf("  Total Probes:   %ld\n", t->totalProbes);
    double asl = (t->size > 0) ? (double)t->totalProbes / t->size : 0.0;
    printf("  Avg Search Len: %.3f\n", asl);
    printf("  Rehash Count:   %d\n", t->rehashCount);
    printf("==================================\n");
}

void oaPrintTable(const OATable *t) {
    if (!t) { printf("OATable: NULL\n"); return; }

    printf("=== Open Addressing (capacity=%d, size=%d) ===\n", t->capacity, t->size);
    for (int i = 0; i < t->capacity; i++) {
        OAEntryStatus st = t->entries[i].status;
        if (st == OA_OCCUPIED) {
            printf("  [%3d] OCCUPIED  key=%p value=%p\n",
                   i, (void*)t->entries[i].pair.key, t->entries[i].pair.value);
        } else if (st == OA_DELETED) {
            printf("  [%3d] DELETED\n", i);
        }
    }
    printf("===============================================\n");
}
