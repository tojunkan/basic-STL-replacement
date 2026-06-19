#include "ChainHash.h"
#include <assert.h>

/* ========================================================================
   Separate Chaining Hash Table

   Each bucket is a linked list with a dummy head node. Head-insertion
   gives O(1) insert. Search traverses the chain (O(L) where L = chain
   length). Handles high load factors gracefully; rehashes when average
   chain length exceeds 1.0.

   The dummy-head pattern simplifies deletion: prev always points to a
   real node, so there is no special-case for deleting the first element.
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
   Chain Node Helpers
   ======================================================================== */

static ChainNode* nodeCreate(const void *key, void *value) {
    ChainNode *node = (ChainNode*)malloc(sizeof(ChainNode));
    if (!node) return NULL;
    node->pair.key = key;
    node->pair.value = value;
    node->next = NULL;
    return node;
}

/** @return 1 = new entry inserted, 0 = duplicate, -1 = malloc failure */
static int chainBucketInsert(ChainNode *head, const void *key, void *value,
                             KeyCompare cmp) {
    /* Check for duplicate */
    ChainNode *cur = head->next;
    while (cur) {
        if (cmp(cur->pair.key, key) == 0) return 0;
        cur = cur->next;
    }
    /* Head-insertion: new node goes right after dummy head */
    ChainNode *node = nodeCreate(key, value);
    if (!node) return -1;
    node->next = head->next;
    head->next = node;
    return 1;
}

/** @return 1 if deleted, 0 if not found */
static int chainBucketDelete(ChainNode *head, const void *key, KeyCompare cmp) {
    ChainNode *prev = head;
    ChainNode *cur  = head->next;
    while (cur) {
        if (cmp(cur->pair.key, key) == 0) {
            prev->next = cur->next;
            free(cur);
            return 1;
        }
        prev = cur;
        cur = cur->next;
    }
    return 0;
}

static int chainBucketLength(ChainNode *head) {
    int len = 0;
    ChainNode *cur = head->next;
    while (cur) { len++; cur = cur->next; }
    return len;
}

/** Destroy a full chain, including the dummy head */
static void chainBucketDestroy(ChainNode *head) {
    ChainNode *cur = head;
    while (cur) {
        ChainNode *next = cur->next;
        free(cur);
        cur = next;
    }
}

/* ========================================================================
   Rehash
   ======================================================================== */

static int rehash(ChainTable *t, int newCapacity) {
    newCapacity = nextPrime(newCapacity);

    ChainNode **newHeads = (ChainNode**)malloc((size_t)newCapacity * sizeof(ChainNode*));
    if (!newHeads) {
        fprintf(stderr, "Error: chainRehash: malloc failed for %d heads\n", newCapacity);
        return 0;
    }
    for (int i = 0; i < newCapacity; i++) {
        newHeads[i] = nodeCreate(NULL, NULL);
        if (!newHeads[i]) {
            for (int j = 0; j < i; j++) free(newHeads[j]);
            free(newHeads);
            return 0;
        }
    }

    int oldCapacity = t->capacity;
    ChainNode **oldHeads = t->chainHeads;

    t->chainHeads = newHeads;
    t->capacity = newCapacity;
    t->size = 0;

    for (int i = 0; i < oldCapacity; i++) {
        ChainNode *cur = oldHeads[i]->next;
        while (cur) {
            int bucket = (int)(t->hashFunc(cur->pair.key) % (unsigned)newCapacity);
            int result = chainBucketInsert(newHeads[bucket], cur->pair.key,
                                           cur->pair.value, t->keyCompare);
            if (result == 1) t->size++;
            cur = cur->next;
        }
        chainBucketDestroy(oldHeads[i]);
    }
    free(oldHeads);
    t->rehashCount++;
    return 1;
}

/* ========================================================================
   Factory & Lifecycle
   ======================================================================== */

ChainTable* chainCreate(int capacity, HashFunc hashFunc,
                        KeyCompare keyCompare) {
    assert(hashFunc != NULL);
    assert(keyCompare != NULL);

    ChainTable *t = (ChainTable*)malloc(sizeof(ChainTable));
    if (!t) {
        fprintf(stderr, "Error: chainCreate: malloc failed for ChainTable\n");
        return NULL;
    }

    if (capacity < 1) capacity = 16;
    t->chainHeads = (ChainNode**)malloc((size_t)capacity * sizeof(ChainNode*));
    if (!t->chainHeads) {
        fprintf(stderr, "Error: chainCreate: malloc failed for %d heads\n", capacity);
        free(t);
        return NULL;
    }
    for (int i = 0; i < capacity; i++) {
        t->chainHeads[i] = nodeCreate(NULL, NULL);
        if (!t->chainHeads[i]) {
            for (int j = 0; j < i; j++) chainBucketDestroy(t->chainHeads[j]);
            free(t->chainHeads);
            free(t);
            return NULL;
        }
    }

    t->capacity            = capacity;
    t->size                = 0;
    t->hashFunc            = hashFunc;
    t->keyCompare          = keyCompare;
    t->loadFactorThreshold = 0.75f;
    t->totalProbes         = 0;
    t->rehashCount         = 0;

    return t;
}

void chainDestroy(ChainTable *t) {
    if (!t) return;
    for (int i = 0; i < t->capacity; i++)
        chainBucketDestroy(t->chainHeads[i]);
    free(t->chainHeads);
    free(t);
}

void chainClear(ChainTable *t) {
    if (!t) return;
    for (int i = 0; i < t->capacity; i++) {
        /* Free real nodes, keep dummy head */
        ChainNode *cur = t->chainHeads[i]->next;
        while (cur) {
            ChainNode *next = cur->next;
            free(cur);
            cur = next;
        }
        t->chainHeads[i]->next = NULL;
    }
    t->size = 0;
    t->totalProbes = 0;
}

/* ========================================================================
   Core Operations
   ======================================================================== */

int chainInsert(ChainTable *t, const void *key, void *value) {
    assert(t != NULL);
    assert(key != NULL);

    int bucket = (int)(t->hashFunc(key) % (unsigned)t->capacity);
    int result = chainBucketInsert(t->chainHeads[bucket], key, value,
                                   t->keyCompare);
    if (result == -1) return 0;  /* Malloc failure */
    if (result == 0)  return 0;  /* Duplicate */

    t->size++;

    /* Rehash if average chain length exceeds 1.0 */
    if ((float)t->size / t->capacity > 1.0f)
        rehash(t, t->capacity * 2);

    return 1;
}

void* chainSearch(const ChainTable *t, const void *key) {
    assert(t != NULL);
    assert(key != NULL);

    int bucket = (int)(t->hashFunc(key) % (unsigned)t->capacity);
    ChainNode *cur = t->chainHeads[bucket]->next;
    int probes = 0;
    while (cur) {
        probes++;
        if (t->keyCompare(cur->pair.key, key) == 0) {
            ((ChainTable*)t)->totalProbes += probes;
            return cur->pair.value;
        }
        cur = cur->next;
    }
    ((ChainTable*)t)->totalProbes += probes;
    return NULL;
}

int chainDelete(ChainTable *t, const void *key) {
    assert(t != NULL);
    assert(key != NULL);

    int bucket = (int)(t->hashFunc(key) % (unsigned)t->capacity);
    int result = chainBucketDelete(t->chainHeads[bucket], key, t->keyCompare);
    if (result) t->size--;
    return result;
}

int chainContains(const ChainTable *t, const void *key) {
    return chainSearch(t, key) != NULL;
}

/* ========================================================================
   Statistics & Debug
   ======================================================================== */

int chainSize(const ChainTable *t) {
    return t ? t->size : 0;
}

int chainCapacity(const ChainTable *t) {
    return t ? t->capacity : 0;
}

double chainLoadFactor(const ChainTable *t) {
    if (!t || t->capacity == 0) return 0.0;
    return (double)t->size / t->capacity;
}

void chainPrintStats(const ChainTable *t) {
    if (!t) { printf("ChainTable: NULL\n"); return; }

    printf("=== Separate Chaining Statistics ===\n");
    printf("  Capacity:       %d\n", t->capacity);
    printf("  Size:           %d\n", t->size);
    printf("  Load Factor:    %.3f\n", chainLoadFactor(t));
    printf("  Total Probes:   %ld\n", t->totalProbes);
    double asl = (t->size > 0) ? (double)t->totalProbes / t->size : 0.0;
    printf("  Avg Search Len: %.3f\n", asl);
    printf("  Rehash Count:   %d\n", t->rehashCount);
    printf("=====================================\n");
}

void chainPrintTable(const ChainTable *t) {
    if (!t) { printf("ChainTable: NULL\n"); return; }

    printf("=== Separate Chaining (capacity=%d, size=%d) ===\n", t->capacity, t->size);
    for (int i = 0; i < t->capacity; i++) {
        int len = chainBucketLength(t->chainHeads[i]);
        if (len > 0) {
            printf("  [%3d] chain(%d):", i, len);
            ChainNode *cur = t->chainHeads[i]->next;
            while (cur) {
                printf(" -> (key=%p val=%p)", (void*)cur->pair.key, cur->pair.value);
                cur = cur->next;
            }
            printf("\n");
        }
    }
    printf("==================================================\n");
}
