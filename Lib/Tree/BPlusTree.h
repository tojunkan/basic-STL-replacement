#ifndef BPLUS_TREE_H
#define BPLUS_TREE_H

#include <stdio.h>
#include <stdlib.h>
#include "BinaryTree.h"

/**
 * B+ Tree — all data stored in leaves, internal nodes only route.
 *
 * Key properties:
 *   - All keys are stored in leaf nodes. Internal nodes store copies
 *     of keys for routing only.
 *   - Leaf nodes are linked together (via next pointer) for efficient
 *     range queries and sequential scans.
 *   - Insert/delete/search work similarly to B-tree, but splits
 *     propagate a COPY of the separator key upward (not moving it).
 *
 * Use case: databases (MySQL InnoDB), file systems (NTFS, HFS+).
 * The leaf linked list enables O(1) transition from one range query
 * result to the next — no tree traversal needed.
 */

#ifndef B_TREE_ORDER
#define B_TREE_ORDER 5
#endif

#define BP_MAX_KEYS  (B_TREE_ORDER - 1)
#define BP_MIN_KEYS  ((B_TREE_ORDER + 1) / 2 - 1)

typedef struct BPlusNode {
    TreeDataType keys[BP_MAX_KEYS];          /* Keys (data in leaf, routing in internal) */
    struct BPlusNode *children[B_TREE_ORDER]; /* Child pointers (internal) or children[0]=next leaf */
    int n;                                    /* Number of keys */
    int isLeaf;                               /* 1 = leaf, 0 = internal */
} BPlusNode;

typedef struct {
    BPlusNode *root;
    int count;
    int order;
    TreeDataCompare compare;
    int nodeAccesses;
} BPlusTree;

/* ========== API ========== */
BPlusTree* bplusCreate(int order, TreeDataCompare compare);
void bplusDestroy(BPlusTree *tree);
int bplusInsert(BPlusTree *tree, TreeDataType val);
int bplusSearch(BPlusTree *tree, TreeDataType val);
void bplusTraverse(BPlusNode *root, void (*func)(TreeDataType, void*), void *ctx);

/**
 * @brief Range query: collect all keys in [low, high]
 *
 * Uses the leaf linked list: find the leaf containing low,
 * then walk forward via next pointers until exceeding high.
 *
 * @return Number of keys found, or -1 on failure
 */
int bplusRangeQuery(BPlusTree *tree, TreeDataType low, TreeDataType high,
                    TreeDataType *outArr, int maxOut);
void bplusPrint(BPlusTree *tree);
void bplusResetCounter(BPlusTree *tree);

#endif /* BPLUS_TREE_H */
