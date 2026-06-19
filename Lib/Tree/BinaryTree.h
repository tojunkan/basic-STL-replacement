#ifndef BINARY_TREE_H
#define BINARY_TREE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ========== Configurable Type Macros ========== */
#ifndef ELEMENT_TYPE
#define ELEMENT_TYPE int
#endif

#ifndef ELEMENT_FORMAT
#define ELEMENT_FORMAT "%d"
#endif

#ifndef INPUT_FORMAT
#define INPUT_FORMAT "%d"
#endif

#ifndef ELEMENT_NULL_MARK
#define ELEMENT_NULL_MARK -1
#endif

#ifndef TREE_NULL_SYMBOL
#define TREE_NULL_SYMBOL '@'
#endif

#ifndef TREE_DATA_TYPE_DEFINED
#define TREE_DATA_TYPE_DEFINED
typedef ELEMENT_TYPE TreeDataType;
#endif

/* ========== Type Definitions ========== */

/* Node structure of the tree */
typedef struct TreeNode {
    TreeDataType data;
    struct TreeNode *left;
    struct TreeNode *right;
    int tag;          /* Per-node metadata: AVL=balance factor, RB=color, etc. Set to 0 by default */
} TreeNode;
typedef TreeNode *TreeNodePtr;

/* Comparison function type for TreeDataType — must precede Tree struct */
typedef int (*TreeDataCompare)(TreeDataType a, TreeDataType b);

/* Tree type structure */
typedef struct Tree {
    TreeNodePtr root;
    int count;                  /* Number of nodes in the tree */
    TreeDataCompare compare;    /* Comparison function stored at tree level (NULL for plain trees) */
} Tree;

/* Visit function interface definitions */
typedef void (*VisitFunc)(TreeNodePtr node, void *ctx);
typedef void (*DepthVisitFunc)(TreeNodePtr node, int depth, void *ctx);
typedef void (*PathVisitFunc)(TreeNodePtr node, int *path, int depth, void *ctx);

/* Configuration structure for tree printing */
typedef struct {
    int indent;           /* Number of spaces for indentation */
    char L_sign;          /* Character for left child indicator */
    char R_sign;          /* Character for right child indicator */
    char wait_sign;       /* Character for continuation line */
    char leaf_sign;       /* Character for leaf connection */
} PrintCtx;

/* ========== Core Tree Management ========== */
TreeNodePtr createTreeNode(TreeDataType data);
Tree* createTree(void);
void destroySubtree(TreeNodePtr root);
void destroyTree(Tree *tree);
int getHeight(TreeNodePtr root);
int countNodes(TreeNodePtr root);

/* ========== Tree Query / Predicate Functions ========== */
int isEmptyTree(const Tree *tree);
int isLeaf(const TreeNodePtr node);
int countLeaves(const TreeNodePtr root);
int isCompleteTree(const TreeNodePtr root);
int isFullTree(const TreeNodePtr root);
int isPerfectTree(const TreeNodePtr root);

/* ========== Node Search / Lookup Functions ========== */
TreeNodePtr findNode(TreeNodePtr root, TreeDataType val, TreeDataCompare compare);
TreeNodePtr findParent(TreeNodePtr root, TreeDataType val, TreeDataCompare compare);
TreeNodePtr findLeftmost(TreeNodePtr root);
TreeNodePtr findRightmost(TreeNodePtr root);

/* ========== Node / Subtree Modification Functions ========== */
int swapNodes(Tree *tree, TreeDataType a, TreeDataType b, TreeDataCompare compare);
void swapSubtrees(TreeNodePtr root);
void invertTree(Tree *tree);
TreeNodePtr insertLeftChild(TreeNodePtr parent, TreeDataType data);
TreeNodePtr insertRightChild(TreeNodePtr parent, TreeDataType data);
void clearTree(Tree *tree);

/* ========== Recursive Traversal Functions ========== */
void preOrder(TreeNodePtr root, VisitFunc func, void *ctx);
void inOrder(TreeNodePtr root, VisitFunc func, void *ctx);
void postOrder(TreeNodePtr root, VisitFunc func, void *ctx);
void levelOrder(TreeNodePtr root, VisitFunc func, void *ctx);

/* ========== Traversal Functions with Depth Information ========== */
void preOrder_Depth(TreeNodePtr root, DepthVisitFunc func, int depth, void *ctx);
void inOrder_Depth(TreeNodePtr root, DepthVisitFunc func, int depth, void *ctx);
void postOrder_Depth(TreeNodePtr root, DepthVisitFunc func, int depth, void *ctx);

/* ========== Iterative Traversal Functions ========== */
void preOrderIterative(TreeNodePtr root, VisitFunc func, void *ctx);
void inOrderIterative(TreeNodePtr root, VisitFunc func, void *ctx);
void postOrderIterative(TreeNodePtr root, VisitFunc func, void *ctx);

/* ========== Path-based Traversal ========== */
void inOrder_Path(TreeNodePtr root, PathVisitFunc func, int *path, int depth, void *ctx);

/* ========== Tree Construction Functions ========== */
int findIndex(TreeDataType arr[], int start, int end, TreeDataType value);
Tree* createTreeFromPreIn(TreeDataType preorder[], TreeDataType inorder[], int n);
Tree* createTreeFromPostIn(TreeDataType postorder[], TreeDataType inorder[], int n);
TreeNodePtr buildTreeFromExtendedHelper(char *str, int *index, int *count);
Tree* createTreeFromExtended(char *str);
Tree* createTreeFromArray(TreeDataType arr[], int n);

/* ========== Enhanced Tree Construction Functions ========== */
int compareTreeData(TreeDataType a, TreeDataType b);
Tree* createTreeFromTriplets(TreeDataType (*triplets)[3], int n,
                             TreeDataType null_val, TreeDataCompare compare);
Tree* createTreeFromIntTriplets(int (*triplets)[3], int n, int null_mark);

/* ========== Tree Comparison Functions ========== */
int areTreesIdentical(const TreeNode *a, const TreeNode *b, TreeDataCompare compare);
int areTreesIsomorphic(const TreeNode *a, const TreeNode *b, TreeDataCompare compare);

/* ========== Serialization / Export Functions ========== */
TreeDataType* treeToArray(const Tree *tree, TreeDataType nullMark, int *outSize);
int treeToExtendedString(const TreeNodePtr root, char *buffer, int bufSize);

/* ========== Tree Printing Functions ========== */
void print_lines(int code, PrintCtx *config);
void printTreeNodeGraphical(TreeNodePtr node, int *path, int depth, void *ctx);
void printTree(Tree *tree, PrintCtx *ctx);
void printTreeNode(TreeNodePtr node, void *ctx);

#endif /* BINARY_TREE_H */
