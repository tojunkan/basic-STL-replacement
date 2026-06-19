#include "NaryTree.h"
#include "BinaryTree.h"   /* For naryToBinaryTree — access TreeNode struct */
#include "../Queue/Queue.h"
#include "../Stack/Stack.h"
#include <assert.h>

/* ========================================================================
   Core Management
   ======================================================================== */

NaryNodePtr createNaryNode(TreeDataType data) {
    NaryNodePtr node = (NaryNodePtr)malloc(sizeof(NaryNode));
    if (!node) {
        fprintf(stderr, "Error: createNaryNode: malloc failed\n");
        return NULL;
    }
    node->data = data;
    node->child = NULL;
    node->sibling = NULL;
    return node;
}

NaryTree* createNaryTree(void) {
    NaryTree *tree = (NaryTree*)malloc(sizeof(NaryTree));
    if (!tree) {
        fprintf(stderr, "Error: createNaryTree: malloc failed\n");
        return NULL;
    }
    tree->root = NULL;
    tree->count = 0;
    return tree;
}

void destroyNarySubtree(NaryNodePtr root) {
    if (!root) return;
    /*
     * The child/sibling representation means children and siblings
     * are both reachable from root. We recursively destroy both chains.
     * This naturally handles all descendants.
     */
    destroyNarySubtree(root->child);
    destroyNarySubtree(root->sibling);
    free(root);
}

void destroyNaryTree(NaryTree *tree) {
    if (!tree) return;
    destroyNarySubtree(tree->root);
    free(tree);
}

/* ========================================================================
   Tree Properties
   ======================================================================== */

/**
 * @brief Get the logical (N-ary) height of the tree
 *
 * In a child/sibling representation, the N-ary height is the maximum
 * depth of the "child" chain, NOT following "sibling" links.
 * Siblings are at the same depth; only child links go deeper.
 *
 * Height is measured in edges: a leaf has height 0, an empty tree has height -1.
 */
int getNaryHeight(NaryNodePtr root) {
    if (!root) return -1;
    int maxH = -1;
    /* Walk all children (child chain + siblings) and take max */
    NaryNodePtr c = root->child;
    while (c) {
        int h = getNaryHeight(c);
        if (h > maxH) maxH = h;
        c = c->sibling;
    }
    return maxH + 1;
}

/**
 * @brief Get height treating the child/sibling links as a binary tree
 *
 * This measures the max path length counting BOTH child and sibling
 * traversals — treating child=left and sibling=right as in a binary tree.
 * Used for comparison with naryToBinaryTree height.
 */
int getBinaryHeight(NaryNodePtr root) {
    if (!root) return -1;
    int childH  = getBinaryHeight(root->child);
    int siblH   = getBinaryHeight(root->sibling);
    return (childH > siblH ? childH : siblH) + 1;
}

int countNaryNodes(NaryNodePtr root) {
    if (!root) return 0;
    /* Count this node + all children (via child) + all siblings */
    return 1 + countNaryNodes(root->child) + countNaryNodes(root->sibling);
}

int isNaryEmpty(const NaryTree *tree) {
    return !tree || !tree->root;
}

/* ========================================================================
   Traversals
   ======================================================================== */

/**
 * Preorder (NLR equivalent for N-ary):
 *   Visit node, then traverse each child in preorder (left-to-right).
 *   In child/sibling: visit node, preorder(child), preorder(sibling).
 *   No — sibling traversal is NOT preorder. For true N-ary preorder:
 *     Visit node. For each child (walk child then sibling chain):
 *       preOrder(child).
 */
void naryPreOrder(NaryNodePtr root, NaryVisitFunc func, void *ctx) {
    if (!root) return;
    if (func) func(root, ctx);
    NaryNodePtr c = root->child;
    while (c) {
        naryPreOrder(c, func, ctx);
        c = c->sibling;
    }
}

/**
 * Postorder for N-ary:
 *   First traverse all children in postorder, then visit the node.
 */
void naryPostOrder(NaryNodePtr root, NaryVisitFunc func, void *ctx) {
    if (!root) return;
    NaryNodePtr c = root->child;
    while (c) {
        naryPostOrder(c, func, ctx);
        c = c->sibling;
    }
    if (func) func(root, ctx);
}

/**
 * Level-order for N-ary:
 *   Standard BFS: queue_push root, then for each queue_popd node,
 *   queue_push all its children (traverse child→sibling chain).
 */
void naryLevelOrder(NaryNodePtr root, NaryVisitFunc func, void *ctx) {
    if (!root) return;
    Queue *q = queue_create();
    if (!q) return;
    queue_push(q, (void*)root);

    while (!queue_empty(q)) {
        NaryNodePtr cur = (NaryNodePtr)queue_front(q); queue_pop(q);
        if (func) func(cur, ctx);
        /* Enqueue all children */
        NaryNodePtr c = cur->child;
        while (c) {
            queue_push(q, (void*)c);
            c = c->sibling;
        }
    }
    queue_destroy(q);
}

/* ========================================================================
   Node Operations
   ======================================================================== */

NaryNodePtr naryFindNode(NaryNodePtr root, TreeDataType val) {
    if (!root) return NULL;
    if (root->data == val) return root;

    /* BFS (level-order) search — finds shallowest match */
    Queue *q = queue_create();
    if (!q) return NULL;
    queue_push(q, (void*)root);

    while (!queue_empty(q)) {
        NaryNodePtr cur = (NaryNodePtr)queue_front(q); queue_pop(q);
        if (cur->data == val) { queue_destroy(q); return cur; }
        NaryNodePtr c = cur->child;
        while (c) {
            queue_push(q, (void*)c);
            c = c->sibling;
        }
    }
    queue_destroy(q);
    return NULL;
}

NaryNodePtr naryFindMostChildChild(NaryNodePtr root) {
    if (!root) return NULL;
    while (root->child) root = root->child;
    return root;
}

/**
 * @brief Add a child to a parent node
 *
 * Appends the new node at the end of the parent's child list.
 * Returns the new node, or NULL on failure.
 */
NaryNodePtr naryAddChild(NaryNodePtr parent, TreeDataType val) {
    assert(parent != NULL);  /* Must have a valid parent */
    NaryNodePtr newNode = createNaryNode(val);
    if (!newNode) return NULL;

    if (!parent->child) {
        parent->child = newNode;
    } else {
        NaryNodePtr cur = parent->child;
        while (cur->sibling) cur = cur->sibling;
        cur->sibling = newNode;
    }
    return newNode;
}

int naryCountChildren(NaryNodePtr node) {
    if (!node || !node->child) return 0;
    int count = 0;
    NaryNodePtr c = node->child;
    while (c) { count++; c = c->sibling; }
    return count;
}

/* ========================================================================
   Construction from d/u String

   Format: a string of 'd' and 'u' characters.
     'd' = descend: create a new child under the current top-of-stack,
           and push the new node onto the stack.
     'u' = ascend: pop the stack (go back to parent).

   The root (node 0) is created automatically. Subsequent nodes are
   numbered 1, 2, 3, ... in the order they are created.
   ======================================================================== */

/**
 * @brief Build an N-ary tree from a d/u sequence string
 *
 * Algorithm (using Lib/Stack):
 *   1. Create root node (data = 0), push onto stack.
 *   2. For each char in the string:
 *        If 'd': create new node with next data value,
 *                add as child of stack top, push new node.
 *        If 'u': pop stack (return to parent).
 *   3. The depth parameter is set to the maximum depth reached.
 *
 * @param str   Input string (only 'd' and 'u' characters matter)
 * @param depth Output: maximum N-ary depth reached
 * @return Pointer to the constructed tree, or NULL on failure
 */
NaryTree* naryBuildFromDU(const char *str, int *depth) {
    assert(str != NULL && depth != NULL);

    int slen = (int)strlen(str);
    Stack *stk = stack_create();
    NaryTree *tree = createNaryTree();
    if (!stk || !tree) {
        if (stk) stack_destroy(stk);
        if (tree) destroyNaryTree(tree);
        return NULL;
    }

    NaryNodePtr root = createNaryNode(0);
    if (!root) { stack_destroy(stk); destroyNaryTree(tree); return NULL; }
    tree->root = root;
    stack_push(stk, (void*)root);

    int cnt = 1, curDepth = 0;
    *depth = 0;

    for (int i = 0; i < slen; i++) {
        if (str[i] == 'd') {
            NaryNodePtr parent = (NaryNodePtr)stack_top(stk);
            NaryNodePtr child = naryAddChild(parent, cnt++);
            if (!child) { stack_destroy(stk); destroyNaryTree(tree); return NULL; }
            stack_push(stk, (void*)child);
            curDepth++;
            if (curDepth > *depth) *depth = curDepth;
        } else if (str[i] == 'u') {
            stack_pop(stk);
            curDepth--;
        }
        /* Non-d/u characters are ignored */
    }

    tree->count = cnt - 1;
    stack_destroy(stk);
    return tree;
}

/* ========================================================================
   Conversion to BinaryTree (for interoperability with BinaryTree library)
   ======================================================================== */

/**
 * @brief Convert N-ary tree to BinaryTree TreeNode representation
 *
 * The child/sibling representation is STRUCTURALLY IDENTICAL to a
 * binary tree's left/right representation:
 *   child  ↔ left
 *   sibling ↔ right
 *
 * This function creates a deep copy as TreeNode*. The caller can then
 * use BinaryTree functions (printTree, traversals, etc.) on the result.
 *
 * @param root Root of the N-ary tree to convert
 * @return Root of the created binary tree, or NULL on failure
 */
struct TreeNode* naryToBinaryTree(NaryNodePtr root) {
    if (!root) return NULL;

    struct TreeNode *bin = createTreeNode(root->data);
    if (!bin) return NULL;
    bin->tag = 0;

    /* child → left, sibling → right */
    bin->left  = naryToBinaryTree(root->child);
    bin->right = naryToBinaryTree(root->sibling);

    return bin;
}

/* ========================================================================
   Serialization: tree → d/u string
   ======================================================================== */

/**
 * @brief Serialize to d/u string via depth-first traversal
 *
 * For each descent into a child, emit 'd'. When all children of a
 * node have been visited and we return to the parent, emit 'u'.
 *
 * Algorithm (recursive):
 *   For each child of node:
 *     emit 'd', recursively serialize the child, emit 'u'.
 */
static int narySerializeDUHelper(NaryNodePtr root, char *buffer, int bufSize, int *pos) {
    if (!root || *pos >= bufSize - 1) return 0;

    NaryNodePtr c = root->child;
    while (c) {
        if (*pos >= bufSize - 1) break;
        buffer[(*pos)++] = 'd';
        narySerializeDUHelper(c, buffer, bufSize, pos);
        if (*pos >= bufSize - 1) break;
        buffer[(*pos)++] = 'u';
        c = c->sibling;
    }
    return 0;
}

int narySerializeToDU(NaryNodePtr root, char *buffer, int bufSize) {
    assert(buffer != NULL && bufSize > 0);
    if (!root) { buffer[0] = '\0'; return 0; }
    int pos = 0;
    narySerializeDUHelper(root, buffer, bufSize, &pos);
    buffer[pos] = '\0';
    return pos;
}

/* ========================================================================
   Printing
   ======================================================================== */

void naryPrintNode(NaryNodePtr node, void *ctx) {
    (void)ctx;
    printf(ELEMENT_FORMAT " ", node->data);
}
