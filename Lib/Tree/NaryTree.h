#ifndef NARY_TREE_H
#define NARY_TREE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ========== Configurable Type Macros ========== */
#ifndef ELEMENT_TYPE
#define ELEMENT_TYPE int
#endif
#ifndef ELEMENT_FORMAT
#define ELEMENT_FORMAT "%d"
#endif

#ifndef TREE_DATA_TYPE_DEFINED
#define TREE_DATA_TYPE_DEFINED
typedef ELEMENT_TYPE TreeDataType;
#endif

/* ========== Type Definitions ========== */

/*
 * N-ary tree node using left-child right-sibling representation.
 *   child   → first child of this node
 *   sibling → next sibling (same parent) of this node
 *
 * Example: root with children A, B, C
 *   root->child = A
 *   A->sibling = B
 *   B->sibling = C
 *   C->sibling = NULL
 *
 * This representation needs only two pointers per node,
 * regardless of the number of children.
 */
typedef struct NaryNode {
    TreeDataType data;
    struct NaryNode *child;    /* First child */
    struct NaryNode *sibling;  /* Next sibling */
} NaryNode;
typedef NaryNode *NaryNodePtr;

typedef struct {
    NaryNodePtr root;
    int count;
} NaryTree;

/* ========== Core Management ========== */
NaryNodePtr createNaryNode(TreeDataType data);
NaryTree* createNaryTree(void);
void destroyNarySubtree(NaryNodePtr root);
void destroyNaryTree(NaryTree *tree);

/* ========== Tree Properties ========== */
int getNaryHeight(NaryNodePtr root);         /* Logical depth (edge count) of the N-ary tree */
int getBinaryHeight(NaryNodePtr root);       /* Height treating child/sibling as left/right binary tree */
int countNaryNodes(NaryNodePtr root);
int isNaryEmpty(const NaryTree *tree);

/* ========== Traversals ========== */
typedef void (*NaryVisitFunc)(NaryNodePtr node, void *ctx);
void naryPreOrder(NaryNodePtr root, NaryVisitFunc func, void *ctx);
void naryPostOrder(NaryNodePtr root, NaryVisitFunc func, void *ctx);
void naryLevelOrder(NaryNodePtr root, NaryVisitFunc func, void *ctx);
/* No inorder — inorder is undefined for N-ary trees */

/* ========== Node Operations ========== */
NaryNodePtr naryFindNode(NaryNodePtr root, TreeDataType val);
NaryNodePtr naryFindMostChildChild(NaryNodePtr root);  /* Leftmost deepest descendant */
NaryNodePtr naryAddChild(NaryNodePtr parent, TreeDataType val);
int naryCountChildren(NaryNodePtr node);

/* ========== Construction ========== */
NaryTree* naryBuildFromDU(const char *str, int *depth);  /* d/u string construction */

/* ========== Conversion to BinaryTree ========== */
/* Returns a new TreeNode* that mirrors the child/sibling structure
 * as left/right pointers. Can be used with BinaryTree library for
 * printing and comparison. */
struct TreeNode* naryToBinaryTree(NaryNodePtr root);

/* ========== Serialization ========== */
/* Serialize to d/u string. Returns chars written, or -1 on failure. */
int narySerializeToDU(NaryNodePtr root, char *buffer, int bufSize);

/* ========== Printing ========== */
void naryPrintNode(NaryNodePtr node, void *ctx);  /* Simple print callback */

#endif /* NARY_TREE_H */
