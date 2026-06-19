#ifndef BTREE_H
#define BTREE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "BinaryTree.h"  /* For TreeDataType, TreeDataCompare */

/**
 * B-Tree — a self-balancing multi-way search tree.
 *
 * A B-tree of ORDER m has these properties:
 *   - Every node has at most m-1 keys and at most m children.
 *   - Every non-root node has at least ceil(m/2)-1 keys (half-full).
 *   - Root may have as few as 1 key.
 *   - All leaves are at the same depth.
 *   - Keys within a node are sorted.
 *
 * B-trees are optimized for systems where reading/writing a large
 * block of data is much cheaper than accessing individual keys.
 * Typical order m is chosen so that one node fits in one disk page
 * (e.g., m=512 for 4KB pages with 8-byte keys).
 *
 * This implementation uses a "pre-split" insertion strategy:
 * during the search down, full nodes are split BEFORE the insertion
 * recurses. This guarantees the parent always has room.
 */

#ifndef B_TREE_ORDER
#define B_TREE_ORDER 5    /* Default: max 4 keys, max 5 children per node */
#endif

#define MAX_KEYS  (B_TREE_ORDER - 1)   /* Maximum keys per node */
#define MIN_KEYS  ((B_TREE_ORDER + 1) / 2 - 1)  /* Minimum keys (non-root) */

typedef struct BTreeNode {
    TreeDataType keys[MAX_KEYS];        /* Sorted keys */
    struct BTreeNode *children[B_TREE_ORDER];  /* Child pointers (children[i] is left of keys[i]) */
    int n;                              /* Current number of keys */
    int isLeaf;                         /* 1 = leaf, 0 = internal */
} BTreeNode;

typedef struct {
    BTreeNode *root;
    int count;              /* Total number of keys in the tree */
    int order;              /* B-tree order (m) */
    TreeDataCompare compare;
    int nodeAccesses;       /* Counter: number of node visits (proxy for disk I/O) */
} BTree;

/* ========== BTree API ========== */

BTree* btreeCreate(int order, TreeDataCompare compare);
void btreeDestroy(BTree *tree);

/**
 * @brief Insert a value into the B-tree
 *
 * Uses pre-split strategy: during recursion, any full node
 * encountered is split before descending. This guarantees
 * parent always has room for the split key.
 */
int btreeInsert(BTree *tree, TreeDataType val);

/**
 * @brief Search for a value in the B-tree
 *
 * Binary search within node, then recurse to appropriate child.
 * Each node visited increments the nodeAccesses counter.
 */
int btreeSearch(BTree *tree, TreeDataType val);

/**
 * @brief Inorder traversal (ascending key order)
 */
typedef void (*BTreeVisitFunc)(TreeDataType key, void *ctx);
void btreeTraverse(BTreeNode *root, BTreeVisitFunc func, void *ctx);

int btreeGetHeight(BTreeNode *root);

/**
 * @brief Print the B-tree level by level for debugging
 */
void btreePrint(BTree *tree);

/** Reset the node access counter */
void btreeResetCounter(BTree *tree);

#endif /* BTREE_H */
