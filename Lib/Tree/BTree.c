#include "BTree.h"
#include <assert.h>

/* ========================================================================
   Internal Helpers
   ======================================================================== */

static BTreeNode* createBTreeNode(int isLeaf) {
    BTreeNode *node = (BTreeNode*)malloc(sizeof(BTreeNode));
    if (!node) {
        fprintf(stderr, "Error: createBTreeNode: malloc failed\n");
        return NULL;
    }
    node->n = 0;
    node->isLeaf = isLeaf;
    for (int i = 0; i < B_TREE_ORDER; i++) node->children[i] = NULL;
    return node;
}

/* Binary search: find first index where key <= keys[i] (or return n if all smaller) */
static int findKeyIndex(BTreeNode *node, TreeDataType key, TreeDataCompare cmp) {
    int lo = 0, hi = node->n - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (cmp(key, node->keys[mid]) <= 0)
            hi = mid - 1;
        else
            lo = mid + 1;
    }
    return lo;
}

/* Shift keys[i..n] one position right, insert key at position i */
static void insertKeyInto(BTreeNode *node, int i, TreeDataType key, BTreeNode *child) {
    for (int j = node->n; j > i; j--) {
        node->keys[j] = node->keys[j - 1];
        node->children[j + 1] = node->children[j];
    }
    node->keys[i] = key;
    node->children[i + 1] = child;
    node->n++;
}

/* ========================================================================
   Node Splitting

   When a node is full (n == MAX_KEYS), we split it into two nodes.
   The median key is promoted to the parent.

   Split point: mid_index = MAX_KEYS / 2 (for MAX_KEYS=4, mid=2, the 3rd key)

   Before (m=5, MAX_KEYS=4):
       [K0 K1 K2 K3]    (n=4, full)

   After split:
       Left:  [K0 K1]           (n=2)
       Right: [K3]              (n=1)
       Promoted: K2             (goes to parent or becomes new root)

   Children (if not leaf) are split accordingly.
   ======================================================================== */

static BTreeNode* splitChild(BTreeNode *parent, int childIndex) {
    BTreeNode *full = parent->children[childIndex];
    assert(full->n == MAX_KEYS);  /* Only call on full nodes */

    int mid = MAX_KEYS / 2;  /* Index of key to promote */
    TreeDataType promoteKey = full->keys[mid];

    /* Create new right sibling */
    BTreeNode *right = createBTreeNode(full->isLeaf);
    if (!right) return NULL;

    /* Copy right half of keys and children from full to right */
    int rightCount = full->n - mid - 1;  /* Keys after the promoted one */
    for (int i = 0; i < rightCount; i++) {
        right->keys[i] = full->keys[mid + 1 + i];
    }
    if (!full->isLeaf) {
        for (int i = 0; i <= rightCount; i++) {
            right->children[i] = full->children[mid + 1 + i];
        }
    }
    right->n = rightCount;
    full->n = mid;  /* Left node keeps keys before the promoted one */

    /*
     * Insert the promoted key and right child into parent.
     * Shift parent's keys and children to make room, then insert.
     */
    for (int i = parent->n; i > childIndex; i--) {
        parent->keys[i] = parent->keys[i - 1];
        parent->children[i + 1] = parent->children[i];
    }
    parent->keys[childIndex] = promoteKey;
    parent->children[childIndex + 1] = right;
    parent->n++;

    return right;
}

/* ========================================================================
   Insertion

   Pre-split strategy:
   When we encounter a full node during the search, we split it BEFORE
   descending. This guarantees that when we return from recursion, the
   parent always has room (no cascading splits going upward).

   Special case: if the root is full, we create a new root with the
   promoted key, then split the old root as a child of the new root.
   ======================================================================== */

/**
 * @brief Recursive insertion helper
 *
 * Returns 1 if a new key was inserted, 0 if it was a duplicate.
 * The pre-split strategy ensures this node is never full on entry.
 */
static int btreeInsertNonFull(BTreeNode *node, TreeDataType key,
                               TreeDataCompare cmp, BTree *tree) {
    int i = findKeyIndex(node, key, cmp);

    /* Check for duplicate */
    if (i < node->n && cmp(key, node->keys[i]) == 0) return 0;

    if (node->isLeaf) {
        /* Insert directly into leaf — guaranteed to have room */
        insertKeyInto(node, i, key, NULL);
        return 1;
    }

    /* Internal node: may need to split child before descending */

    /* Count access to the child we're about to visit */
    tree->nodeAccesses++;

    if (node->children[i]->n == MAX_KEYS) {
        /* Child is full — split it first */
        splitChild(node, i);
        /* After split, decide which new child to descend into */
        if (cmp(key, node->keys[i]) > 0) i++;
        tree->nodeAccesses++;  /* Accessing the split sibling */
    }

    return btreeInsertNonFull(node->children[i], key, cmp, tree);
}

/* ========================================================================
   Public API
   ======================================================================== */

BTree* btreeCreate(int order, TreeDataCompare compare) {
    if (order < 3) order = 3;  /* Minimum order is 3 (at least 1 key, 2 children) */
    BTree *tree = (BTree*)malloc(sizeof(BTree));
    if (!tree) {
        fprintf(stderr, "Error: btreeCreate: malloc failed\n");
        return NULL;
    }
    tree->root = NULL;
    tree->count = 0;
    tree->order = order;
    tree->compare = compare;
    tree->nodeAccesses = 0;
    return tree;
}

void btreeDestroySubtree(BTreeNode *root) {
    if (!root) return;
    if (!root->isLeaf) {
        for (int i = 0; i <= root->n; i++) {
            btreeDestroySubtree(root->children[i]);
        }
    }
    free(root);
}

void btreeDestroy(BTree *tree) {
    if (!tree) return;
    btreeDestroySubtree(tree->root);
    free(tree);
}

int btreeInsert(BTree *tree, TreeDataType val) {
    assert(tree != NULL && tree->compare != NULL);

    /* Empty tree: create root */
    if (!tree->root) {
        tree->root = createBTreeNode(1);
        if (!tree->root) return 0;
        tree->root->keys[0] = val;
        tree->root->n = 1;
        tree->count = 1;
        tree->nodeAccesses = 1;
        return 1;
    }

    tree->nodeAccesses = 0;
    tree->nodeAccesses++;  /* Accessing root */

    /* If root is full, split it — tree grows in height */
    if (tree->root->n == MAX_KEYS) {
        BTreeNode *newRoot = createBTreeNode(0);  /* Internal node */
        if (!newRoot) return 0;
        newRoot->children[0] = tree->root;
        tree->root = newRoot;
        splitChild(newRoot, 0);
        tree->nodeAccesses += 2;  /* New root + split sibling */
    }

    int result = btreeInsertNonFull(tree->root, val, tree->compare, tree);
    if (result) tree->count++;
    return result;
}

int btreeSearch(BTree *tree, TreeDataType val) {
    assert(tree != NULL && tree->compare != NULL);
    if (!tree->root) return 0;

    tree->nodeAccesses = 0;
    BTreeNode *cur = tree->root;
    while (cur) {
        tree->nodeAccesses++;
        int i = findKeyIndex(cur, val, tree->compare);
        if (i < cur->n && tree->compare(val, cur->keys[i]) == 0) return 1;
        if (cur->isLeaf) break;
        cur = cur->children[i];
    }
    return 0;
}

void btreeTraverse(BTreeNode *root, BTreeVisitFunc func, void *ctx) {
    if (!root) return;
    /* Inorder: for each key i, traverse child i, then visit key i */
    int i;
    for (i = 0; i < root->n; i++) {
        if (!root->isLeaf) btreeTraverse(root->children[i], func, ctx);
        if (func) func(root->keys[i], ctx);
    }
    /* Traverse the last child */
    if (!root->isLeaf) btreeTraverse(root->children[i], func, ctx);
}

int btreeGetHeight(BTreeNode *root) {
    if (!root) return 0;
    if (root->isLeaf) return 1;
    return 1 + btreeGetHeight(root->children[0]);
}

void btreePrintLevel(BTreeNode *root, int level) {
    if (!root) return;
    if (level == 0) {
        printf("[");
        for (int i = 0; i < root->n; i++) {
            printf(ELEMENT_FORMAT, root->keys[i]);
            if (i < root->n - 1) printf(" ");
        }
        printf("] ");
        return;
    }
    if (!root->isLeaf) {
        for (int i = 0; i <= root->n; i++) {
            btreePrintLevel(root->children[i], level - 1);
        }
    }
}

void btreePrint(BTree *tree) {
    assert(tree != NULL);
    if (!tree->root) { printf("(empty)\n"); return; }
    int h = btreeGetHeight(tree->root);
    for (int i = 0; i < h; i++) {
        printf("Level %d: ", i);
        btreePrintLevel(tree->root, i);
        printf("\n");
    }
}

void btreeResetCounter(BTree *tree) {
    if (tree) tree->nodeAccesses = 0;
}
