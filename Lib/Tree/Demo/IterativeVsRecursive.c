/**
 * Demo C10: Iterative vs Recursive Traversal
 *
 * Compares output of recursive and iterative (stack-based) traversal
 * implementations on the same tree. Both should produce identical output.
 *
 * Why iterative traversal matters:
 *   - Recursive traversals use the SYSTEM CALL STACK — for very deep trees
 *     (e.g., a skewed tree of 100,000 nodes), this can cause stack overflow.
 *   - Iterative traversals use an EXPLICIT stack allocated on the HEAP,
 *     which can grow as large as available memory allows.
 *   - Both produce the same traversal order — the difference is purely
 *     in the implementation mechanism.
 *
 * The three iterative functions demonstrated:
 *   preOrderIterative  — uses one stack (push right first, then left)
 *   inOrderIterative   — uses one stack (walk left, then visit, then go right)
 *   postOrderIterative — uses two stacks (reverse of modified preorder)
 */

#include "../BinaryTree.h"
#include "../../Stack/Stack.h"
#include "../../Queue/Queue.h"

static PrintCtx cfg = {4, 'L', 'R', '|', '-'};

int main(void) {
    printf("=== Demo C10: Iterative vs Recursive Traversal ===\n\n");

    /* Build a test tree:
     *        1
     *       / \
     *      2   3
     *     / \   \
     *    4   5   6
     */
    Tree *t = createTree();
    t->root = createTreeNode(1);
    t->root->left = createTreeNode(2);
    t->root->right = createTreeNode(3);
    t->root->left->left = createTreeNode(4);
    t->root->left->right = createTreeNode(5);
    t->root->right->right = createTreeNode(6);
    t->count = 6;

    printf("Test tree:\n");
    printTree(t, &cfg);
    printf("\n");

    /* Preorder comparison */
    printf("Preorder:\n");
    printf("  Recursive: "); preOrder(t->root, printTreeNode, NULL); printf("\n");
    printf("  Iterative: "); preOrderIterative(t->root, printTreeNode, NULL); printf("\n\n");

    /* Inorder comparison */
    printf("Inorder:\n");
    printf("  Recursive: "); inOrder(t->root, printTreeNode, NULL); printf("\n");
    printf("  Iterative: "); inOrderIterative(t->root, printTreeNode, NULL); printf("\n\n");

    /* Postorder comparison */
    printf("Postorder:\n");
    printf("  Recursive: "); postOrder(t->root, printTreeNode, NULL); printf("\n");
    printf("  Iterative: "); postOrderIterative(t->root, printTreeNode, NULL); printf("\n\n");

    printf("If recursive and iterative outputs match, the implementations\n");
    printf("are consistent. For deep/skewed trees, prefer iterative to\n");
    printf("avoid stack overflow.\n");

    destroyTree(t);
    return 0;
}
