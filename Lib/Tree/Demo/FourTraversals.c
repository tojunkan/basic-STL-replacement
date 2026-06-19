/**
 * Demo C1: Four Traversals Side-by-Side
 *
 * Builds a hand-crafted binary tree and demonstrates all four traversal
 * orders (preorder, inorder, postorder, level-order) on the same tree,
 * plus graphical tree printing.
 *
 * The demo tree:
 *        1
 *       / \
 *      2   3
 *     / \   \
 *    4   5   6
 *
 * Expected output:
 *   Preorder:  1 2 4 5 3 6
 *   Inorder:   4 2 5 1 3 6
 *   Postorder: 4 5 2 6 3 1
 *   Level:     1 2 3 4 5 6
 */

#include "../BinaryTree.h"
#include "../../Queue/Queue.h"
#include "../../Stack/Stack.h"

/* ---------- Helper: build the demo tree by hand ---------- */
static Tree* buildDemoTree(void) {
    Tree *t = createTree();
    t->root = createTreeNode(1);
    t->root->left = createTreeNode(2);
    t->root->right = createTreeNode(3);
    t->root->left->left = createTreeNode(4);
    t->root->left->right = createTreeNode(5);
    t->root->right->right = createTreeNode(6);
    t->count = 6;
    return t;
}

/* ---------- Print config ---------- */
static PrintCtx cfg = {4, 'L', 'R', '|', '-'};

/* ---------- Main ---------- */
int main(void) {
    printf("=== Demo C1: Four Traversals ===\n\n");

    Tree *tree = buildDemoTree();

    /* Graphical view */
    printf("Tree structure:\n");
    printTree(tree, &cfg);
    printf("\n");

    /* Preorder: N-L-R */
    printf("Preorder  (N-L-R): ");
    preOrder(tree->root, printTreeNode, NULL);
    printf("\n");

    /* Inorder: L-N-R */
    printf("Inorder   (L-N-R): ");
    inOrder(tree->root, printTreeNode, NULL);
    printf("\n");

    /* Postorder: L-R-N */
    printf("Postorder (L-R-N): ");
    postOrder(tree->root, printTreeNode, NULL);
    printf("\n");

    /* Level-order (BFS) */
    printf("Level-order (BFS): ");
    levelOrder(tree->root, printTreeNode, NULL);
    printf("\n");

    destroyTree(tree);
    return 0;
}
