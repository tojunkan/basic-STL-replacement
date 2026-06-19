#include "BSTHash.h"
#include <assert.h>

/* ========================================================================
   BST-based Chaining Hash Table

   Each bucket is a binary search tree (BSTHashNode). When a bucket
   accumulates many keys under a poor hash function, search degrades
   from O(L) to O(log L) rather than O(n). This provides worst-case
   guarantees for adversarial key sets.

   The bucket BST is a standalone implementation (not reusing Lib/Tree/BST
   which uses TreeDataType macros). It is ~60 lines of recursive BST code:
   insert, search, delete (3 cases, inorder successor), destroy (post-order).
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
   Bucket BST — Internal Helpers
   ======================================================================== */

static BSTHashNode* bstNodeCreate(const void *key, void *value) {
    BSTHashNode *node = (BSTHashNode*)malloc(sizeof(BSTHashNode));
    if (!node) return NULL;
    node->pair.key = key;
    node->pair.value = value;
    node->left = NULL;
    node->right = NULL;
    return node;
}

/** Recursive BST insert. Returns 1 (new), 0 (duplicate), -1 (malloc fail). */
static int bstInsert(BSTHashNode **root, const void *key, void *value,
                     KeyCompare cmp) {
    if (*root == NULL) {
        *root = bstNodeCreate(key, value);
        return *root ? 1 : -1;
    }
    int c = cmp(key, (*root)->pair.key);
    if (c == 0) return 0;   /* Duplicate */
    if (c < 0) return bstInsert(&(*root)->left, key, value, cmp);
    return bstInsert(&(*root)->right, key, value, cmp);
}

/** Find the minimum node in a BST (leftmost). */
static BSTHashNode* bstFindMin(BSTHashNode *root) {
    while (root && root->left) root = root->left;
    return root;
}

/**
 * Recursive BST delete — handles all 3 cases.
 * Case 1: leaf → just free it
 * Case 2: one child → bypass and free
 * Case 3: two children → replace with inorder successor, delete successor
 * Returns 1 if deleted, 0 if key not found.
 */
static int bstDelete(BSTHashNode **root, const void *key, KeyCompare cmp) {
    if (*root == NULL) return 0;

    int c = cmp(key, (*root)->pair.key);
    if (c < 0) return bstDelete(&(*root)->left, key, cmp);
    if (c > 0) return bstDelete(&(*root)->right, key, cmp);

    /* Found the target node */
    BSTHashNode *target = *root;

    /* Case 1 & 2: 0 or 1 child */
    if (target->left == NULL) {
        *root = target->right;
        free(target);
        return 1;
    }
    if (target->right == NULL) {
        *root = target->left;
        free(target);
        return 1;
    }

    /* Case 3: 2 children — replace with inorder successor */
    BSTHashNode *succ = bstFindMin(target->right);
    target->pair = succ->pair;  /* Copy successor's pair up */
    bstDelete(&target->right, succ->pair.key, cmp);  /* Delete successor */
    return 1;
}

static int bstHeight(BSTHashNode *root) {
    if (!root) return 0;
    int lh = bstHeight(root->left);
    int rh = bstHeight(root->right);
    return 1 + (lh > rh ? lh : rh);
}

/** Post-order traversal: free children, then self. */
static void bstDestroy(BSTHashNode *root) {
    if (!root) return;
    bstDestroy(root->left);
    bstDestroy(root->right);
    free(root);
}

/* ========================================================================
   Rehash — In-order Traverse, Re-insert into New Buckets
   ======================================================================== */

static int rehash(BSTHashTable *t, int newCapacity) {
    newCapacity = nextPrime(newCapacity);

    BSTHashNode **newRoots = (BSTHashNode**)calloc((size_t)newCapacity, sizeof(BSTHashNode*));
    if (!newRoots) {
        fprintf(stderr, "Error: bstHashRehash: malloc failed for %d roots\n", newCapacity);
        return 0;
    }

    int oldCapacity = t->capacity;
    BSTHashNode **oldRoots = t->bstRoots;

    t->bstRoots = newRoots;
    t->capacity = newCapacity;
    t->size = 0;

    for (int i = 0; i < oldCapacity; i++) {
        /* Iterative in-order traversal with explicit stack */
        BSTHashNode *stack[256];
        int top = 0;
        BSTHashNode *cur = oldRoots[i];

        while (cur || top > 0) {
            while (cur) {
                stack[top++] = cur;
                cur = cur->left;
            }
            cur = stack[--top];
            /* Re-insert into new table */
            int bucket = (int)(t->hashFunc(cur->pair.key) % (unsigned)newCapacity);
            int result = bstInsert(&newRoots[bucket], cur->pair.key,
                                   cur->pair.value, t->keyCompare);
            if (result == 1) t->size++;
            BSTHashNode *temp = cur;
            cur = cur->right;
            free(temp);  /* Free old BST node after migrating */
        }
    }
    free(oldRoots);
    t->rehashCount++;
    return 1;
}

/* ========================================================================
   Factory & Lifecycle
   ======================================================================== */

BSTHashTable* bstHashCreate(int capacity, HashFunc hashFunc,
                            KeyCompare keyCompare) {
    assert(hashFunc != NULL);
    assert(keyCompare != NULL);

    BSTHashTable *t = (BSTHashTable*)malloc(sizeof(BSTHashTable));
    if (!t) {
        fprintf(stderr, "Error: bstHashCreate: malloc failed for BSTHashTable\n");
        return NULL;
    }

    if (capacity < 1) capacity = 16;
    t->bstRoots = (BSTHashNode**)calloc((size_t)capacity, sizeof(BSTHashNode*));
    if (!t->bstRoots) {
        fprintf(stderr, "Error: bstHashCreate: malloc failed for %d roots\n", capacity);
        free(t);
        return NULL;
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

void bstHashDestroy(BSTHashTable *t) {
    if (!t) return;
    for (int i = 0; i < t->capacity; i++)
        bstDestroy(t->bstRoots[i]);
    free(t->bstRoots);
    free(t);
}

void bstHashClear(BSTHashTable *t) {
    if (!t) return;
    for (int i = 0; i < t->capacity; i++) {
        bstDestroy(t->bstRoots[i]);
        t->bstRoots[i] = NULL;
    }
    t->size = 0;
    t->totalProbes = 0;
}

/* ========================================================================
   Core Operations
   ======================================================================== */

int bstHashInsert(BSTHashTable *t, const void *key, void *value) {
    assert(t != NULL);
    assert(key != NULL);

    if ((float)(t->size + 1) / t->capacity > t->loadFactorThreshold)
        rehash(t, t->capacity * 2);

    int bucket = (int)(t->hashFunc(key) % (unsigned)t->capacity);
    int result = bstInsert(&t->bstRoots[bucket], key, value, t->keyCompare);
    if (result == -1) return 0;  /* Malloc failure */
    if (result == 0)  return 0;  /* Duplicate */

    t->size++;
    return 1;
}

void* bstHashSearch(const BSTHashTable *t, const void *key) {
    assert(t != NULL);
    assert(key != NULL);

    int bucket = (int)(t->hashFunc(key) % (unsigned)t->capacity);
    BSTHashNode *cur = t->bstRoots[bucket];
    int probes = 0;
    while (cur) {
        probes++;
        int c = t->keyCompare(key, cur->pair.key);
        if (c == 0) {
            ((BSTHashTable*)t)->totalProbes += probes;
            return cur->pair.value;
        }
        cur = (c < 0) ? cur->left : cur->right;
    }
    ((BSTHashTable*)t)->totalProbes += probes;
    return NULL;
}

int bstHashDelete(BSTHashTable *t, const void *key) {
    assert(t != NULL);
    assert(key != NULL);

    int bucket = (int)(t->hashFunc(key) % (unsigned)t->capacity);
    int result = bstDelete(&t->bstRoots[bucket], key, t->keyCompare);
    if (result) t->size--;
    return result;
}

int bstHashContains(const BSTHashTable *t, const void *key) {
    return bstHashSearch(t, key) != NULL;
}

/* ========================================================================
   Statistics & Debug
   ======================================================================== */

int bstHashSize(const BSTHashTable *t) {
    return t ? t->size : 0;
}

int bstHashCapacity(const BSTHashTable *t) {
    return t ? t->capacity : 0;
}

double bstHashLoadFactor(const BSTHashTable *t) {
    if (!t || t->capacity == 0) return 0.0;
    return (double)t->size / t->capacity;
}

void bstHashPrintStats(const BSTHashTable *t) {
    if (!t) { printf("BSTHashTable: NULL\n"); return; }

    printf("=== BST Chaining Statistics ===\n");
    printf("  Capacity:       %d\n", t->capacity);
    printf("  Size:           %d\n", t->size);
    printf("  Load Factor:    %.3f\n", bstHashLoadFactor(t));
    printf("  Total Probes:   %ld\n", t->totalProbes);
    double asl = (t->size > 0) ? (double)t->totalProbes / t->size : 0.0;
    printf("  Avg Search Len: %.3f\n", asl);
    printf("  Rehash Count:   %d\n", t->rehashCount);
    printf("===============================\n");
}

void bstHashPrintTable(const BSTHashTable *t) {
    if (!t) { printf("BSTHashTable: NULL\n"); return; }

    printf("=== BST Chaining (capacity=%d, size=%d) ===\n", t->capacity, t->size);
    for (int i = 0; i < t->capacity; i++) {
        int h = bstHeight(t->bstRoots[i]);
        if (h > 0)
            printf("  [%3d] BST (height=%d)\n", i, h);
    }
    printf("=============================================\n");
}
