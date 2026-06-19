#include "BinaryTree.h"
#include "../Queue/Queue.h"
#include "../Stack/Stack.h"
#include "../Hash/Hash.h"
#include "../Hash/OAHash.h"
#include <assert.h>

/* ========================================================================
   Core Tree Management Functions
   ======================================================================== */

/**
 * @brief Create a new tree node with given data
 * @param data Data to be stored in the node
 * @return Pointer to the created tree node, or NULL on failure
 */
TreeNodePtr createTreeNode(TreeDataType data) {
    TreeNodePtr node = (TreeNodePtr)malloc(sizeof(TreeNode));
    if (!node) {
        fprintf(stderr, "Error: createTreeNode: malloc failed\n");
        return NULL;
    }
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    node->tag = 0;
    return node;
}

/**
 * @brief Create a new empty tree
 * @return Pointer to the created tree, or NULL on failure
 */
Tree* createTree(void) {
    Tree *tree = (Tree*)malloc(sizeof(Tree));
    if (!tree) {
        fprintf(stderr, "Error: createTree: malloc failed\n");
        return NULL;
    }
    tree->root = NULL;
    tree->count = 0;
    tree->compare = NULL;
    return tree;
}

/**
 * @brief Destroy a subtree and free all memory
 * @param root Root of the subtree to be destroyed
 */
void destroySubtree(TreeNodePtr root) {
    if (!root) return;
    destroySubtree(root->left);
    destroySubtree(root->right);
    free(root);
}

/**
 * @brief Destroy a tree and free all memory
 * @param tree Pointer to the tree
 */
void destroyTree(Tree *tree) {
    if (!tree) return;
    destroySubtree(tree->root);
    free(tree);
}

/**
 * @brief Get the height of a tree/subtree
 * @param root Root of the tree/subtree
 * @return Height of the tree (height of single node is 1, empty tree is 0)
 */
int getHeight(TreeNodePtr root) {
    if (!root) return 0;
    int leftHeight = getHeight(root->left);
    int rightHeight = getHeight(root->right);
    return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}

/**
 * @brief Count the number of nodes in a subtree
 * @param root Root of the subtree
 * @return Number of nodes in the subtree
 */
int countNodes(TreeNodePtr root) {
    if (!root) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

/* ========================================================================
   Tree Query / Predicate Functions
   ======================================================================== */

/**
 * @brief Check if the tree is empty
 * @param tree Pointer to the tree
 * @return 1 if empty or NULL, 0 otherwise
 */
int isEmptyTree(const Tree *tree) {
    return !tree || !tree->root;
}

/**
 * @brief Check if a node is a leaf (no children)
 * @param node Pointer to the node
 * @return 1 if leaf, 0 otherwise (including NULL)
 */
int isLeaf(const TreeNodePtr node) {
    return node && !node->left && !node->right;
}

/**
 * @brief Count the number of leaf nodes in a tree/subtree
 * @param root Root of the tree/subtree
 * @return Number of leaf nodes
 */
int countLeaves(const TreeNodePtr root) {
    if (!root) return 0;
    if (isLeaf(root)) return 1;
    return countLeaves(root->left) + countLeaves(root->right);
}

/**
 * @brief Check if the tree is a complete binary tree
 * @param root Root of the tree
 * @return 1 if complete, 0 otherwise
 */
int isCompleteTree(const TreeNodePtr root) {
    if (!root) return 1;

    Queue *q = queue_create();
    if (!q) return 0;
    queue_push(q, (void*)root);
    int mustBeLeaf = 0;

    while (!queue_empty(q)) {
        TreeNodePtr node = (TreeNodePtr)queue_front(q); queue_pop(q);

        if (node->left) {
            if (mustBeLeaf) { queue_destroy(q); return 0; }
            queue_push(q, (void*)node->left);
        } else {
            mustBeLeaf = 1;
        }

        if (node->right) {
            if (mustBeLeaf) { queue_destroy(q); return 0; }
            queue_push(q, (void*)node->right);
        } else {
            mustBeLeaf = 1;
        }
    }

    queue_destroy(q);
    return 1;
}

/**
 * @brief Check if the tree is a full binary tree (every node has 0 or 2 children)
 * @param root Root of the tree
 * @return 1 if full, 0 otherwise
 */
int isFullTree(const TreeNodePtr root) {
    if (!root) return 1;
    if (isLeaf(root)) return 1;
    if (root->left && root->right)
        return isFullTree(root->left) && isFullTree(root->right);
    return 0;
}

/**
 * @brief Helper: get depth of leftmost leaf
 */
static int leftmostDepth(const TreeNodePtr root) {
    if (!root) return 0;
    int d = 0;
    const TreeNode *cur = root;
    while (cur) { d++; cur = cur->left; }
    return d;
}

/**
 * @brief Helper: check perfect tree recursively
 */
static int isPerfectHelper(const TreeNodePtr root, int depth, int targetDepth) {
    if (!root) return depth == targetDepth;
    if (!root->left && !root->right) return depth == targetDepth;
    if (!root->left || !root->right) return 0;
    return isPerfectHelper(root->left, depth + 1, targetDepth) &&
           isPerfectHelper(root->right, depth + 1, targetDepth);
}

/**
 * @brief Check if the tree is a perfect binary tree
 * @param root Root of the tree
 * @return 1 if perfect, 0 otherwise
 */
int isPerfectTree(const TreeNodePtr root) {
    if (!root) return 1;
    if (!isFullTree(root)) return 0;
    int targetDepth = leftmostDepth(root);
    return isPerfectHelper(root, 1, targetDepth);
}

/* ========================================================================
   Node Search / Lookup Functions
   ======================================================================== */

/**
 * @brief Find a node by value using BFS
 * @param root Root of the tree/subtree to search
 * @param val Value to search for
 * @param compare Comparison function (NULL uses default compareTreeData)
 * @return Pointer to the first node found, or NULL if not found
 */
TreeNodePtr findNode(TreeNodePtr root, TreeDataType val, TreeDataCompare compare) {
    if (!root) return NULL;

    TreeDataCompare cmp = compare ? compare : compareTreeData;
    if (cmp(root->data, val) == 0) return root;

    Queue *q = queue_create();
    if (!q) return NULL;
    queue_push(q, (void*)root);

    while (!queue_empty(q)) {
        TreeNodePtr cur = (TreeNodePtr)queue_front(q); queue_pop(q);

        if (cur->left) {
            if (cmp(cur->left->data, val) == 0) { queue_destroy(q); return cur->left; }
            queue_push(q, (void*)cur->left);
        }
        if (cur->right) {
            if (cmp(cur->right->data, val) == 0) { queue_destroy(q); return cur->right; }
            queue_push(q, (void*)cur->right);
        }
    }

    queue_destroy(q);
    return NULL;
}

/**
 * @brief Find the parent of a node by value using BFS
 * @param root Root of the tree/subtree
 * @param val Value of the child node to find
 * @param compare Comparison function (NULL uses default)
 * @return Pointer to the parent node, or NULL if not found
 */
TreeNodePtr findParent(TreeNodePtr root, TreeDataType val, TreeDataCompare compare) {
    if (!root) return NULL;

    TreeDataCompare cmp = compare ? compare : compareTreeData;
    if (cmp(root->data, val) == 0) return NULL;  /* Root has no parent */

    Queue *q = queue_create();
    if (!q) return NULL;
    queue_push(q, (void*)root);

    while (!queue_empty(q)) {
        TreeNodePtr cur = (TreeNodePtr)queue_front(q); queue_pop(q);

        if (cur->left) {
            if (cmp(cur->left->data, val) == 0) { queue_destroy(q); return cur; }
            queue_push(q, (void*)cur->left);
        }
        if (cur->right) {
            if (cmp(cur->right->data, val) == 0) { queue_destroy(q); return cur; }
            queue_push(q, (void*)cur->right);
        }
    }

    queue_destroy(q);
    return NULL;
}

/**
 * @brief Find the leftmost node in a subtree
 * @param root Root of the subtree
 * @return Pointer to the leftmost node, or NULL if root is NULL
 */
TreeNodePtr findLeftmost(TreeNodePtr root) {
    if (!root) return NULL;
    while (root->left) root = root->left;
    return root;
}

/**
 * @brief Find the rightmost node in a subtree
 * @param root Root of the subtree
 * @return Pointer to the rightmost node, or NULL if root is NULL
 */
TreeNodePtr findRightmost(TreeNodePtr root) {
    if (!root) return NULL;
    while (root->right) root = root->right;
    return root;
}

/* ========================================================================
   Node / Subtree Modification Functions
   ======================================================================== */

/**
 * @brief Get the address of the child pointer in the parent that points to val
 * @param parent Parent node
 * @param val Value to match
 * @param compare Comparison function
 * @return Address of the child pointer, or NULL if not found
 */
static TreeNodePtr* getChildAddress(TreeNodePtr parent, TreeDataType val,
                                     TreeDataCompare compare) {
    if (parent->left && compare(parent->left->data, val) == 0)
        return &parent->left;
    if (parent->right && compare(parent->right->data, val) == 0)
        return &parent->right;
    return NULL;
}

/**
 * @brief Swap two nodes in the tree (swaps the child pointers in their parents)
 * @param tree Pointer to the tree
 * @param a First node value
 * @param b Second node value
 * @param compare Comparison function (NULL uses default)
 * @return 1 on success, 0 if either node not found or both values equal
 */
int swapNodes(Tree *tree, TreeDataType a, TreeDataType b, TreeDataCompare compare) {
    assert(tree != NULL);  /* Caller must provide a valid tree */
    if (!tree->root) return 0;

    TreeDataCompare cmp = compare ? compare : compareTreeData;
    if (cmp(a, b) == 0) return 0;

    /* Handle root specially */
    int aIsRoot = (cmp(tree->root->data, a) == 0);
    int bIsRoot = (cmp(tree->root->data, b) == 0);

    if (aIsRoot && bIsRoot) return 0;

    TreeNodePtr parA = aIsRoot ? NULL : findParent(tree->root, a, cmp);
    TreeNodePtr parB = bIsRoot ? NULL : findParent(tree->root, b, cmp);

    /* If neither is root and either parent not found, fail */
    if (!aIsRoot && !parA) return 0;
    if (!bIsRoot && !parB) return 0;

    TreeNodePtr *ptrA, *ptrB;

    if (aIsRoot) {
        ptrA = &tree->root;
    } else {
        ptrA = getChildAddress(parA, a, cmp);
        if (!ptrA) return 0;
    }

    if (bIsRoot) {
        ptrB = &tree->root;
    } else {
        ptrB = getChildAddress(parB, b, cmp);
        if (!ptrB) return 0;
    }

    /* Swap the pointers */
    TreeNodePtr tmp = *ptrA;
    *ptrA = *ptrB;
    *ptrB = tmp;

    return 1;
}

/**
 * @brief Recursively swap left and right children of every node (mirror/invert)
 * @param root Root of the subtree to invert
 */
void swapSubtrees(TreeNodePtr root) {
    if (!root) return;
    TreeNodePtr tmp = root->left;
    root->left = root->right;
    root->right = tmp;
    swapSubtrees(root->left);
    swapSubtrees(root->right);
}

/**
 * @brief Invert/mirror the entire tree
 * @param tree Pointer to the tree
 */
void invertTree(Tree *tree) {
    if (!tree) return;
    swapSubtrees(tree->root);
}

/**
 * @brief Insert a new node as the left child of a given parent
 * @param parent Parent node
 * @param data Data for the new node
 * @return Pointer to the new node, or NULL on failure
 */
TreeNodePtr insertLeftChild(TreeNodePtr parent, TreeDataType data) {
    assert(parent != NULL);  /* Must have a valid parent node */
    if (parent->left) return NULL;  /* Position already occupied */
    TreeNodePtr node = createTreeNode(data);
    if (!node) return NULL;
    parent->left = node;
    return node;
}

/**
 * @brief Insert a new node as the right child of a given parent
 * @param parent Parent node
 * @param data Data for the new node
 * @return Pointer to the new node, or NULL on failure
 */
TreeNodePtr insertRightChild(TreeNodePtr parent, TreeDataType data) {
    assert(parent != NULL);  /* Must have a valid parent node */
    if (parent->right) return NULL;  /* Position already occupied */
    TreeNodePtr node = createTreeNode(data);
    if (!node) return NULL;
    parent->right = node;
    return node;
}

/**
 * @brief Remove all nodes from the tree, resetting it to empty
 * @param tree Pointer to the tree
 */
void clearTree(Tree *tree) {
    if (!tree) return;
    destroySubtree(tree->root);
    tree->root = NULL;
    tree->count = 0;
}

/* ========================================================================
   Recursive Traversal Functions
   ======================================================================== */

/**
 * @brief Pre-order traversal of the tree
 * @param root Root of the tree/subtree
 * @param func Visit function to be called for each node
 * @param ctx Context pointer passed to the visit function
 */
void preOrder(TreeNodePtr root, VisitFunc func, void *ctx) {
    if (!root) return;
    if (func) func(root, ctx);
    preOrder(root->left, func, ctx);
    preOrder(root->right, func, ctx);
}

/**
 * @brief In-order traversal of the tree
 * @param root Root of the tree/subtree
 * @param func Visit function to be called for each node
 * @param ctx Context pointer passed to the visit function
 */
void inOrder(TreeNodePtr root, VisitFunc func, void *ctx) {
    if (!root) return;
    inOrder(root->left, func, ctx);
    if (func) func(root, ctx);
    inOrder(root->right, func, ctx);
}

/**
 * @brief Post-order traversal of the tree
 * @param root Root of the tree/subtree
 * @param func Visit function to be called for each node
 * @param ctx Context pointer passed to the visit function
 */
void postOrder(TreeNodePtr root, VisitFunc func, void *ctx) {
    if (!root) return;
    postOrder(root->left, func, ctx);
    postOrder(root->right, func, ctx);
    if (func) func(root, ctx);
}

/**
 * @brief Level-order (BFS) traversal of the tree
 * @param root Root of the tree/subtree
 * @param func Visit function to be called for each node
 * @param ctx Context pointer passed to the visit function
 */
void levelOrder(TreeNodePtr root, VisitFunc func, void *ctx) {
    if (!root) return;

    Queue *q = queue_create();
    if (!q) return;
    queue_push(q, (void*)root);

    while (!queue_empty(q)) {
        TreeNodePtr cur = (TreeNodePtr)queue_front(q); queue_pop(q);
        if (func) func(cur, ctx);

        if (cur->left) queue_push(q, (void*)cur->left);
        if (cur->right) queue_push(q, (void*)cur->right);
    }

    queue_destroy(q);
}

/* ========================================================================
   Traversal Functions with Depth Information
   ======================================================================== */

void preOrder_Depth(TreeNodePtr root, DepthVisitFunc func, int depth, void *ctx) {
    if (!root) return;
    if (func) func(root, depth, ctx);
    preOrder_Depth(root->left, func, depth + 1, ctx);
    preOrder_Depth(root->right, func, depth + 1, ctx);
}

void inOrder_Depth(TreeNodePtr root, DepthVisitFunc func, int depth, void *ctx) {
    if (!root) return;
    inOrder_Depth(root->left, func, depth + 1, ctx);
    if (func) func(root, depth, ctx);
    inOrder_Depth(root->right, func, depth + 1, ctx);
}

void postOrder_Depth(TreeNodePtr root, DepthVisitFunc func, int depth, void *ctx) {
    if (!root) return;
    postOrder_Depth(root->left, func, depth + 1, ctx);
    postOrder_Depth(root->right, func, depth + 1, ctx);
    if (func) func(root, depth, ctx);
}

/* ========================================================================
   Iterative Traversal Functions (Non-recursive)
   ======================================================================== */

/**
 * @brief Iterative pre-order traversal using a stack
 * @param root Root of the tree/subtree
 * @param func Visit function called for each node
 * @param ctx Context pointer passed to the visit function
 */
void preOrderIterative(TreeNodePtr root, VisitFunc func, void *ctx) {
    if (!root) return;

    Stack *s = stack_create();
    if (!s) return;
    stack_push(s, (void*)root);

    while (!stack_empty(s)) {
        TreeNodePtr node = (TreeNodePtr)stack_top(s); stack_pop(s);
        if (func) func(node, ctx);
        /* Push right first so left is processed first (LIFO) */
        if (node->right) stack_push(s, (void*)node->right);
        if (node->left) stack_push(s, (void*)node->left);
    }

    stack_destroy(s);
}

/**
 * @brief Iterative in-order traversal using a stack
 * @param root Root of the tree/subtree
 * @param func Visit function called for each node
 * @param ctx Context pointer passed to the visit function
 */
void inOrderIterative(TreeNodePtr root, VisitFunc func, void *ctx) {
    if (!root) return;

    Stack *s = stack_create();
    if (!s) return;
    TreeNodePtr cur = root;

    while (cur || !stack_empty(s)) {
        while (cur) {
            stack_push(s, (void*)cur);
            cur = cur->left;
        }
        cur = (TreeNodePtr)stack_top(s); stack_pop(s);
        if (func) func(cur, ctx);
        cur = cur->right;
    }

    stack_destroy(s);
}

/**
 * @brief Iterative post-order traversal using two stacks
 * @param root Root of the tree/subtree
 * @param func Visit function called for each node
 * @param ctx Context pointer passed to the visit function
 */
void postOrderIterative(TreeNodePtr root, VisitFunc func, void *ctx) {
    if (!root) return;

    Stack *s1 = stack_create();
    Stack *s2 = stack_create();
    if (!s1 || !s2) { if (s1) stack_destroy(s1); if (s2) stack_destroy(s2); return; }

    stack_push(s1, (void*)root);

    while (!stack_empty(s1)) {
        TreeNodePtr node = (TreeNodePtr)stack_top(s1); stack_pop(s1);
        stack_push(s2, (void*)node);
        if (node->left) stack_push(s1, (void*)node->left);
        if (node->right) stack_push(s1, (void*)node->right);
    }

    while (!stack_empty(s2)) {
        TreeNodePtr node = (TreeNodePtr)stack_top(s2); stack_pop(s2);
        if (func) func(node, ctx);
    }

    stack_destroy(s1);
    stack_destroy(s2);
}

/* ========================================================================
   Path-based Traversal (for graphical printing)
   ======================================================================== */

void inOrder_Path(TreeNodePtr root, PathVisitFunc func, int *path, int depth, void *ctx) {
    if (!root) return;
    path[depth] = 0;
    inOrder_Path(root->left, func, path, depth + 1, ctx);
    if (func) func(root, path, depth, ctx);
    path[depth] = 1;
    inOrder_Path(root->right, func, path, depth + 1, ctx);
}

/* ========================================================================
   Tree Construction Functions
   ======================================================================== */

/**
 * @brief Find the index of a value in an array
 * @param arr Array to search
 * @param start Start index
 * @param end End index
 * @param value Value to find
 * @return Index of the value, or -1 if not found
 */
int findIndex(TreeDataType arr[], int start, int end, TreeDataType value) {
    for (int i = start; i <= end; i++) {
        if (arr[i] == value) return i;
    }
    return -1;
}

/*
 * Hash-accelerated index lookup (O(1) vs O(n) for findIndex).
 * The hash table maps inorder[i] → i+1 (the +1 distinguishes index 0 from NULL).
 */
static inline int findIndexHash(const OATable *idxMap, TreeDataType value) {
    intptr_t raw = (intptr_t)oaSearch(idxMap, &value);
    return raw ? (int)(raw - 1) : -1;
}

/* Build a hash index mapping inorder[i] → i for O(1) root-position lookup */
static OATable* buildInorderIndex(TreeDataType inorder[], int n) {
    OATable *oa = oaCreate(n * 2, hashInt, hashCompareInt, quadraticProbe);
    if (!oa) return NULL;
    for (int i = 0; i < n; i++) {
        if (!oaInsert(oa, &inorder[i], (void*)(intptr_t)(i + 1))) {
            oaDestroy(oa);
            return NULL;
        }
    }
    return oa;
}

/**
 * @brief Build a subtree from preorder and inorder arrays
 * @param idxMap  Optional hash index (value→position in inorder). When non-NULL,
 *                findIndex is replaced by O(1) hash lookup, reducing construction
 *                from O(n²) to O(n).
 */
TreeNodePtr buildSubtreeFromPreIn(TreeDataType preorder[], TreeDataType inorder[],
                                  int preStart, int inStart, int inEnd,
                                  const OATable *idxMap) {
    if (inStart > inEnd) return NULL;

    TreeNodePtr root = createTreeNode(preorder[preStart]);
    if (!root) return NULL;

    int inIndex = idxMap ? findIndexHash(idxMap, preorder[preStart])
                         : findIndex(inorder, inStart, inEnd, preorder[preStart]);
    if (inIndex == -1 || inIndex < inStart || inIndex > inEnd) {
        fprintf(stderr, "Error: buildSubtreeFromPreIn: preorder/inorder mismatch at value "
                ELEMENT_FORMAT "\n", preorder[preStart]);
        free(root);
        return NULL;
    }

    root->left = buildSubtreeFromPreIn(preorder, inorder,
                                       preStart + 1, inStart, inIndex - 1, idxMap);
    root->right = buildSubtreeFromPreIn(preorder, inorder,
                                        preStart + (inIndex - inStart) + 1,
                                        inIndex + 1, inEnd, idxMap);
    return root;
}

/**
 * @brief Build a tree from preorder and inorder arrays (O(n) with hash index)
 * @param preorder Preorder array
 * @param inorder Inorder array
 * @param n Number of nodes
 * @return Pointer to the constructed tree, or NULL on failure
 */
Tree* createTreeFromPreIn(TreeDataType preorder[], TreeDataType inorder[], int n) {
    /* Preorder+inorder arrays and a positive size are caller preconditions */
    assert(preorder != NULL && inorder != NULL);
    assert(n > 0);

    Tree *tree = createTree();
    if (!tree) return NULL;

    /* Phase 1: build O(1) hash index (value → position in inorder) */
    OATable *idxMap = buildInorderIndex(inorder, n);

    /* Phase 2: recursive construction with O(1) root-finding per level */
    tree->root = buildSubtreeFromPreIn(preorder, inorder, 0, 0, n - 1, idxMap);

    oaDestroy(idxMap);

    if (!tree->root) {
        destroyTree(tree);
        return NULL;
    }
    tree->count = n;
    return tree;
}

/**
 * @brief Build a subtree from postorder and inorder arrays
 */
TreeNodePtr buildSubtreeFromPostIn(TreeDataType postorder[], TreeDataType inorder[],
                                   int postStart, int postEnd, int inStart, int inEnd,
                                   const OATable *idxMap) {
    if (inStart > inEnd) return NULL;

    TreeNodePtr root = createTreeNode(postorder[postEnd]);
    if (!root) return NULL;

    int inIndex = idxMap ? findIndexHash(idxMap, postorder[postEnd])
                         : findIndex(inorder, inStart, inEnd, postorder[postEnd]);
    if (inIndex == -1 || inIndex < inStart || inIndex > inEnd) {
        fprintf(stderr, "Error: buildSubtreeFromPostIn: postorder/inorder mismatch at value "
                ELEMENT_FORMAT "\n", postorder[postEnd]);
        free(root);
        return NULL;
    }

    int leftTreeSize = inIndex - inStart;
    root->left = buildSubtreeFromPostIn(postorder, inorder,
                                        postStart, postStart + leftTreeSize - 1,
                                        inStart, inIndex - 1, idxMap);
    root->right = buildSubtreeFromPostIn(postorder, inorder,
                                         postStart + leftTreeSize, postEnd - 1,
                                         inIndex + 1, inEnd, idxMap);
    return root;
}

/**
 * @brief Build a tree from postorder and inorder arrays (O(n) with hash index)
 * @param postorder Postorder array
 * @param inorder Inorder array
 * @param n Number of nodes
 * @return Pointer to the constructed tree, or NULL on failure
 */
Tree* createTreeFromPostIn(TreeDataType postorder[], TreeDataType inorder[], int n) {
    assert(postorder != NULL && inorder != NULL);
    assert(n > 0);

    Tree *tree = createTree();
    if (!tree) return NULL;

    OATable *idxMap = buildInorderIndex(inorder, n);
    tree->root = buildSubtreeFromPostIn(postorder, inorder, 0, n - 1, 0, n - 1, idxMap);
    oaDestroy(idxMap);

    if (!tree->root) {
        destroyTree(tree);
        return NULL;
    }
    tree->count = n;
    return tree;
}

/**
 * @brief Helper function for building tree from extended string representation
 */
TreeNodePtr buildTreeFromExtendedHelper(char *str, int *index, int *count) {
    if (!str || str[*index] == '\0' || str[*index] == TREE_NULL_SYMBOL) {
        if (str) (*index)++;
        return NULL;
    }

    /* Skip spaces */
    while (str[*index] == ' ') (*index)++;

    if (str[*index] == '\0' || str[*index] == TREE_NULL_SYMBOL) {
        (*index)++;
        return NULL;
    }

    /* Read data from string */
    TreeDataType data;
    if (sscanf(&str[*index], INPUT_FORMAT, &data) != 1) {
        fprintf(stderr, "Error: buildTreeFromExtendedHelper: failed to parse at position %d\n",
                *index);
        return NULL;
    }

    TreeNodePtr root = createTreeNode(data);
    if (!root) return NULL;
    (*count)++;

    /* Advance past the parsed value */
    while (!isspace((unsigned char)str[*index]) && str[*index] != '\0') (*index)++;

    root->left = buildTreeFromExtendedHelper(str, index, count);
    root->right = buildTreeFromExtendedHelper(str, index, count);

    return root;
}

/**
 * @brief Build a tree from extended string representation
 * @param str Extended string representation (using '@' for null nodes)
 * @return Pointer to the constructed tree, or NULL on failure
 */
Tree* createTreeFromExtended(char *str) {
    assert(str != NULL && str[0] != '\0');  /* Extended string must be non-empty */

    Tree *tree = createTree();
    if (!tree) return NULL;

    int index = 0, count = 0;
    tree->root = buildTreeFromExtendedHelper(str, &index, &count);
    tree->count = count;

    if (!tree->root && count == 0) {
        destroyTree(tree);
        return NULL;
    }
    return tree;
}

/**
 * @brief Build a tree from level-order array representation
 * @param arr Level-order array
 * @param n Number of elements in array
 * @return Pointer to the constructed tree, or NULL on failure
 */
Tree* createTreeFromArray(TreeDataType arr[], int n) {
    assert(arr != NULL && n > 0);  /* Array and size are caller preconditions */
    if (arr[0] == (TreeDataType)ELEMENT_NULL_MARK) {
        fprintf(stderr, "Error: createTreeFromArray: first element is null mark\n");
        return NULL;
    }

    Tree *tree = createTree();
    if (!tree) return NULL;

    Queue *q = queue_create();
    if (!q) { destroyTree(tree); return NULL; }

    tree->root = createTreeNode(arr[0]);
    if (!tree->root) { queue_destroy(q); destroyTree(tree); return NULL; }
    queue_push(q, (void*)tree->root);
    int nodeCount = 1;
    int i = 1;

    while (i < n && !queue_empty(q)) {
        TreeNodePtr cur = (TreeNodePtr)queue_front(q); queue_pop(q);

        /* Add left child */
        if (i < n && arr[i] != (TreeDataType)ELEMENT_NULL_MARK) {
            cur->left = createTreeNode(arr[i]);
            if (!cur->left) { queue_destroy(q); destroyTree(tree); return NULL; }
            queue_push(q, (void*)cur->left);
            nodeCount++;
        }
        i++;

        /* Add right child */
        if (i < n && arr[i] != (TreeDataType)ELEMENT_NULL_MARK) {
            cur->right = createTreeNode(arr[i]);
            if (!cur->right) { queue_destroy(q); destroyTree(tree); return NULL; }
            queue_push(q, (void*)cur->right);
            nodeCount++;
        }
        i++;
    }

    tree->count = nodeCount;
    queue_destroy(q);
    return tree;
}

/* ========================================================================
   Enhanced Tree Construction Functions
   ======================================================================== */

/**
 * @brief Default comparison function for TreeDataType
 * @param a First value
 * @param b Second value
 * @return negative if a<b, 0 if equal, positive if a>b
 */
int compareTreeData(TreeDataType a, TreeDataType b) {
    if (sizeof(TreeDataType) == sizeof(int)) {
        int int_a, int_b;
        memcpy(&int_a, &a, sizeof(int));
        memcpy(&int_b, &b, sizeof(int));
        return int_a - int_b;
    }
    return memcmp(&a, &b, sizeof(TreeDataType));
}

/**
 * @brief Detect cycle in parent-child relationships using DFS
 * @param lchild Left child indices
 * @param rchild Right child indices
 * @param visited Visit state array
 * @param node Current node index
 * @param n Total nodes
 * @return 1 if cycle detected, 0 otherwise
 */
static int detectCycle(int *lchild, int *rchild, int *visited, int node, int n) {
    if (visited[node] == 1) return 1;   /* Back edge: cycle */
    if (visited[node] == 2) return 0;   /* Already fully processed */

    visited[node] = 1;  /* Mark as being visited */

    if (lchild[node] != -1) {
        if (detectCycle(lchild, rchild, visited, lchild[node], n)) return 1;
    }
    if (rchild[node] != -1) {
        if (detectCycle(lchild, rchild, visited, rchild[node], n)) return 1;
    }

    visited[node] = 2;  /* Mark as fully processed */
    return 0;
}

/**
 * @brief Build a tree from parent-child relationship triplets
 * @param triplets Array of triplets, each containing (parent, left_child, right_child)
 * @param n Number of nodes (should equal number of triplets)
 * @param null_val Value representing null/empty child
 * @param compare Comparison function for TreeDataType (NULL for default)
 * @return Pointer to the constructed tree, or NULL on failure
 */
Tree* createTreeFromTriplets(TreeDataType (*triplets)[3], int n,
                             TreeDataType null_val, TreeDataCompare compare) {
    assert(triplets != NULL && n > 0);  /* Triplets and size are caller preconditions */

    TreeDataCompare comp_func = compare ? compare : compareTreeData;

    Tree *tree = createTree();
    if (!tree) {
        fprintf(stderr, "Error: createTreeFromTriplets: failed to create tree\n");
        return NULL;
    }

    int *lchild = (int*)malloc(sizeof(int) * n);
    int *rchild = (int*)malloc(sizeof(int) * n);
    TreeDataType *node_data = (TreeDataType*)malloc(sizeof(TreeDataType) * n);
    int *parent_count = (int*)calloc(n, sizeof(int));

    if (!lchild || !rchild || !node_data || !parent_count) {
        fprintf(stderr, "Error: createTreeFromTriplets: memory allocation failed\n");
        free(lchild); free(rchild); free(node_data); free(parent_count);
        destroyTree(tree);
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        lchild[i] = -1;
        rchild[i] = -1;
    }

    int unique_count = 0;

    for (int i = 0; i < n; i++) {
        TreeDataType parent = triplets[i][0];
        TreeDataType left = triplets[i][1];
        TreeDataType right = triplets[i][2];

        int parent_index = -1;
        for (int j = 0; j < unique_count; j++) {
            if (comp_func(parent, node_data[j]) == 0) { parent_index = j; break; }
        }

        if (parent_index == -1) {
            if (unique_count >= n) {
                fprintf(stderr, "Error: createTreeFromTriplets: more unique nodes than expected\n");
                free(lchild); free(rchild); free(node_data); free(parent_count);
                destroyTree(tree);
                return NULL;
            }
            parent_index = unique_count;
            node_data[unique_count++] = parent;
        }

        if (comp_func(left, null_val) != 0) {
            int left_index = -1;
            for (int j = 0; j < unique_count; j++) {
                if (comp_func(left, node_data[j]) == 0) { left_index = j; break; }
            }
            if (left_index == -1) {
                if (unique_count >= n) {
                    fprintf(stderr, "Error: createTreeFromTriplets: more unique nodes than expected\n");
                    free(lchild); free(rchild); free(node_data); free(parent_count);
                    destroyTree(tree);
                    return NULL;
                }
                left_index = unique_count;
                node_data[unique_count++] = left;
            }
            lchild[parent_index] = left_index;
            parent_count[left_index]++;
        }

        if (comp_func(right, null_val) != 0) {
            int right_index = -1;
            for (int j = 0; j < unique_count; j++) {
                if (comp_func(right, node_data[j]) == 0) { right_index = j; break; }
            }
            if (right_index == -1) {
                if (unique_count >= n) {
                    fprintf(stderr, "Error: createTreeFromTriplets: more unique nodes than expected\n");
                    free(lchild); free(rchild); free(node_data); free(parent_count);
                    destroyTree(tree);
                    return NULL;
                }
                right_index = unique_count;
                node_data[unique_count++] = right;
            }
            rchild[parent_index] = right_index;
            parent_count[right_index]++;
        }
    }

    /* Validate tree structure */
    int root_count = 0, root_index = -1;
    for (int i = 0; i < unique_count; i++) {
        if (parent_count[i] == 0) {
            root_count++;
            root_index = i;
        } else if (parent_count[i] > 1) {
            fprintf(stderr, "Error: createTreeFromTriplets: node has multiple parents\n");
            free(lchild); free(rchild); free(node_data); free(parent_count);
            destroyTree(tree);
            return NULL;
        }
    }

    if (root_count != 1) {
        fprintf(stderr, "Error: createTreeFromTriplets: expected 1 root, found %d\n",
                root_count);
        free(lchild); free(rchild); free(node_data); free(parent_count);
        destroyTree(tree);
        return NULL;
    }

    /* Detect circular references */
    int *visited = (int*)calloc(unique_count, sizeof(int));
    if (!visited) {
        fprintf(stderr, "Error: createTreeFromTriplets: memory allocation failed\n");
        free(lchild); free(rchild); free(node_data); free(parent_count);
        destroyTree(tree);
        return NULL;
    }

    if (detectCycle(lchild, rchild, visited, root_index, unique_count)) {
        fprintf(stderr, "Error: createTreeFromTriplets: circular reference detected\n");
        free(visited); free(lchild); free(rchild); free(node_data); free(parent_count);
        destroyTree(tree);
        return NULL;
    }
    free(visited);

    /* Create tree nodes */
    TreeNodePtr *node_arr = (TreeNodePtr*)malloc(sizeof(TreeNodePtr) * unique_count);
    if (!node_arr) {
        fprintf(stderr, "Error: createTreeFromTriplets: memory allocation failed\n");
        free(lchild); free(rchild); free(node_data); free(parent_count);
        destroyTree(tree);
        return NULL;
    }

    for (int i = 0; i < unique_count; i++) {
        node_arr[i] = createTreeNode(node_data[i]);
        if (!node_arr[i]) {
            for (int j = 0; j < i; j++) free(node_arr[j]);
            free(node_arr);
            free(lchild); free(rchild); free(node_data); free(parent_count);
            destroyTree(tree);
            return NULL;
        }
    }

    /* Connect nodes */
    for (int i = 0; i < unique_count; i++) {
        if (lchild[i] != -1) {
            if (lchild[i] < 0 || lchild[i] >= unique_count) {
                fprintf(stderr, "Error: createTreeFromTriplets: invalid left child index\n");
                for (int j = 0; j < unique_count; j++) free(node_arr[j]);
                free(node_arr); free(lchild); free(rchild); free(node_data); free(parent_count);
                destroyTree(tree);
                return NULL;
            }
            node_arr[i]->left = node_arr[lchild[i]];
        }
        if (rchild[i] != -1) {
            if (rchild[i] < 0 || rchild[i] >= unique_count) {
                fprintf(stderr, "Error: createTreeFromTriplets: invalid right child index\n");
                for (int j = 0; j < unique_count; j++) free(node_arr[j]);
                free(node_arr); free(lchild); free(rchild); free(node_data); free(parent_count);
                destroyTree(tree);
                return NULL;
            }
            node_arr[i]->right = node_arr[rchild[i]];
        }
    }

    tree->root = node_arr[root_index];
    tree->count = unique_count;

    free(lchild); free(rchild); free(node_data); free(parent_count);
    free(node_arr);

    return tree;
}

/**
 * @brief Simplified version for building tree from int-like data
 * @param triplets Array of triplets (parent, left, right) as integers
 * @param n Number of nodes
 * @param null_mark Integer value representing null child
 * @return Pointer to the constructed tree, or NULL on failure
 */
Tree* createTreeFromIntTriplets(int (*triplets)[3], int n, int null_mark) {
    if (n <= 0 || !triplets) {
        fprintf(stderr, "Error: createTreeFromIntTriplets: invalid parameters\n");
        return NULL;
    }

    TreeDataType (*typed_triplets)[3] =
        (TreeDataType (*)[3])malloc(sizeof(TreeDataType) * 3 * n);
    if (!typed_triplets) {
        fprintf(stderr, "Error: createTreeFromIntTriplets: memory allocation failed\n");
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        typed_triplets[i][0] = (TreeDataType)triplets[i][0];
        typed_triplets[i][1] = (triplets[i][1] == null_mark) ?
                               (TreeDataType)ELEMENT_NULL_MARK : (TreeDataType)triplets[i][1];
        typed_triplets[i][2] = (triplets[i][2] == null_mark) ?
                               (TreeDataType)ELEMENT_NULL_MARK : (TreeDataType)triplets[i][2];
    }

    TreeDataType null_val = (TreeDataType)ELEMENT_NULL_MARK;
    Tree *result = createTreeFromTriplets(typed_triplets, n, null_val, NULL);

    free(typed_triplets);
    return result;
}

/* ========================================================================
   Tree Comparison Functions
   ======================================================================== */

/**
 * @brief Check if two trees are structurally identical and have equal data
 * @param a Root of first tree
 * @param b Root of second tree
 * @param compare Comparison function (NULL uses default)
 * @return 1 if identical, 0 otherwise
 */
int areTreesIdentical(const TreeNode *a, const TreeNode *b, TreeDataCompare compare) {
    if (!a && !b) return 1;
    if (!a || !b) return 0;

    TreeDataCompare cmp = compare ? compare : compareTreeData;
    if (cmp(a->data, b->data) != 0) return 0;

    return areTreesIdentical(a->left, b->left, compare) &&
           areTreesIdentical(a->right, b->right, compare);
}

/**
 * @brief Check if two trees are isomorphic (structure can be mirrored)
 * @param a Root of first tree
 * @param b Root of second tree
 * @param compare Comparison function (NULL uses default)
 * @return 1 if isomorphic, 0 otherwise
 */
int areTreesIsomorphic(const TreeNode *a, const TreeNode *b, TreeDataCompare compare) {
    if (!a && !b) return 1;
    if (!a || !b) return 0;

    TreeDataCompare cmp = compare ? compare : compareTreeData;
    if (cmp(a->data, b->data) != 0) return 0;

    /* Case 1: not mirrored */
    if (areTreesIsomorphic(a->left, b->left, compare) &&
        areTreesIsomorphic(a->right, b->right, compare))
        return 1;

    /* Case 2: mirrored */
    if (areTreesIsomorphic(a->left, b->right, compare) &&
        areTreesIsomorphic(a->right, b->left, compare))
        return 1;

    return 0;
}

/* ========================================================================
   Serialization / Export Functions
   ======================================================================== */

/**
 * @brief Export tree to a level-order array with null marks
 * @param tree Pointer to the tree
 * @param nullMark Value to use for missing child positions
 * @param outSize Output parameter for array length
 * @return Dynamically allocated array, or NULL on failure
 * @note Caller is responsible for freeing the returned array
 */
TreeDataType* treeToArray(const Tree *tree, TreeDataType nullMark, int *outSize) {
    if (!tree || !outSize) return NULL;

    if (isEmptyTree(tree)) {
        *outSize = 0;
        return NULL;
    }

    /* Allocate enough space for a complete tree of this height */
    int h = getHeight(tree->root);
    int maxSize = 1;
    for (int i = 0; i < h; i++) maxSize *= 2;
    maxSize--;  /* 2^h - 1 */

    TreeDataType *result = (TreeDataType*)malloc(sizeof(TreeDataType) * maxSize);
    if (!result) {
        fprintf(stderr, "Error: treeToArray: malloc failed\n");
        return NULL;
    }

    Queue *q = queue_create();
    if (!q) { free(result); return NULL; }

    queue_push(q, (void*)tree->root);
    int idx = 0;

    while (!queue_empty(q) && idx < maxSize) {
        TreeNodePtr node = (TreeNodePtr)queue_front(q); queue_pop(q);

        if (node) {
            result[idx++] = node->data;
            queue_push(q, (void*)node->left);
            queue_push(q, (void*)node->right);
        } else {
            result[idx++] = nullMark;
            queue_push(q, NULL);  /* Placeholder for left */
            queue_push(q, NULL);  /* Placeholder for right */
        }
    }

    queue_destroy(q);

    /* Trim trailing null marks */
    while (idx > 0 && result[idx - 1] == nullMark) idx--;

    *outSize = idx;
    return result;
}

/**
 * @brief Serialize a tree to an extended preorder string representation
 * @param root Root of the tree
 * @param buffer Output buffer
 * @param bufSize Size of the output buffer
 * @return Number of characters written (excluding null terminator),
 *         or -1 if buffer too small
 */
static int treeToExtendedHelper(const TreeNodePtr root, char *buffer, int bufSize,
                                 int *pos) {
    if (!buffer || *pos >= bufSize - 1) return -1;

    int written;

    if (!root) {
        written = snprintf(buffer + *pos, bufSize - *pos, "%c ", TREE_NULL_SYMBOL);
        if (written < 0 || *pos + written >= bufSize) return -1;
        *pos += written;
        return 0;
    }

    written = snprintf(buffer + *pos, bufSize - *pos, ELEMENT_FORMAT " ", root->data);
    if (written < 0 || *pos + written >= bufSize) return -1;
    *pos += written;

    if (treeToExtendedHelper(root->left, buffer, bufSize, pos) < 0) return -1;
    if (treeToExtendedHelper(root->right, buffer, bufSize, pos) < 0) return -1;

    return 0;
}

/**
 * @brief Serialize a tree to an extended preorder string
 * @param root Root of the tree
 * @param buffer Output buffer
 * @param bufSize Size of the output buffer
 * @return Number of characters written (excluding null terminator),
 *         or -1 on failure
 */
int treeToExtendedString(const TreeNodePtr root, char *buffer, int bufSize) {
    if (!buffer || bufSize <= 0) return -1;

    int pos = 0;
    if (treeToExtendedHelper(root, buffer, bufSize, &pos) < 0) return -1;

    return pos;
}

/* ========================================================================
   Tree Printing Functions
   ======================================================================== */

/**
 * @brief Print connection lines based on the given code
 * @param code Line type code (0=space, 1=continuation, 2=left, 3=right)
 * @param config Printing configuration
 */
void print_lines(int code, PrintCtx *config) {
    switch (code) {
    case 0: printf("%c", ' '); break;
    case 1: printf("%c", config->wait_sign); break;
    case 2: printf("%c", config->L_sign); break;
    case 3: printf("%c", config->R_sign); break;
    default: break;
    }
    for (int i = 1; i < config->indent; i++)
        printf("%c", (code > 1) ? config->leaf_sign : ' ');
}

/**
 * @brief Visit function for printing a tree node with graphical representation
 */
void printTreeNodeGraphical(TreeNodePtr node, int *path, int depth, void *ctx) {
    PrintCtx *cfg = (PrintCtx*)ctx;
    if (!path || depth < 0) return;
    for (int i = 0; i < depth - 1; i++) {
        if (path[i + 1] == path[i]) print_lines(0, cfg);
        else print_lines(1, cfg);
    }
    if (depth > 0) print_lines(2 + path[depth - 1], cfg);
    printf(ELEMENT_FORMAT "\n", node->data);
}

/**
 * @brief Print the tree structure graphically
 * @param tree Pointer to the tree
 * @param ctx Printing configuration
 */
void printTree(Tree *tree, PrintCtx *ctx) {
    assert(tree != NULL && ctx != NULL);  /* Must provide valid tree and print config */
    if (!tree->root) return;              /* Empty tree: nothing to print */
    int depth = getHeight(tree->root);
    int *path_arr = (int*)malloc(sizeof(int) * depth);
    if (!path_arr) return;
    inOrder_Path(tree->root, printTreeNodeGraphical, path_arr, 0, (void*)ctx);
    free(path_arr);
}

/**
 * @brief Simple visit function for printing node data
 * @param node Node to be printed
 * @param ctx Context pointer (unused)
 */
void printTreeNode(TreeNodePtr node, void *ctx) {
    (void)ctx;
    printf(ELEMENT_FORMAT " ", node->data);
}
