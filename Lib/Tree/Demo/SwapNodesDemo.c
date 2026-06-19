/**
 * Demo C9: Swap Nodes + Insert Child
 *
 * Demonstrates structural modification operations:
 *
 *   swapNodes(tree, a, b, compare):
 *     Finds two nodes by value and swaps their POSITIONS in the tree
 *     (not just their data — the actual child pointers in their
 *     parents are swapped). This changes the tree's structure.
 *
 *   insertLeftChild / insertRightChild:
 *     Insert a new node as a child of an existing node, but ONLY if
 *     that child position is currently empty (NULL).
 *
 *   findParent / findLeftmost:
 *     BFS-based node lookup functions.
 */

#include "../BinaryTree.h"

static int intCompare(TreeDataType a, TreeDataType b) {
    int ia, ib;
    memcpy(&ia, &a, sizeof(int));
    memcpy(&ib, &b, sizeof(int));
    return ia - ib;
}

static PrintCtx cfg = {4, 'L', 'R', '|', '-'};

static void show(Tree *t, const char *label) {
    printf("--- %s ---\n", label);
    printTree(t, &cfg);
    printf("Inorder: "); inOrder(t->root, printTreeNode, NULL); printf("\n\n");
}

int main(void) {
    printf("=== Demo C9: Swap Nodes + Insert Child ===\n\n");

    /* Build initial tree:
     *       10
     *      /  \
     *     5    15
     *    / \     \
     *   2   7    20
     */
    Tree *t = createTree();
    t->root = createTreeNode(10);
    t->root->left = createTreeNode(5);
    t->root->right = createTreeNode(15);
    t->root->left->left = createTreeNode(2);
    t->root->left->right = createTreeNode(7);
    t->root->right->right = createTreeNode(20);
    t->count = 6;

    show(t, "Initial tree");

    /* Swap nodes 5 and 15.
     * Node 5 (left child of 10, with children 2 and 7)
     * and node 15 (right child of 10, with child 20)
     * swap positions. After: 15 is left child, 5 is right child.
     */
    printf("Swapping nodes 5 and 15...\n\n");
    int ok = swapNodes(t, 5, 15, intCompare);
    printf("swapNodes result: %s\n\n", ok ? "SUCCESS" : "FAILED");

    show(t, "After swapNodes(5, 15)");

    /* Insert a left child under node 7 (currently a leaf) */
    printf("Inserting left child 6 under node 7...\n\n");
    TreeNodePtr node7 = findNode(t->root, 7, intCompare);
    if (node7) {
        TreeNodePtr newChild = insertLeftChild(node7, 6);
        if (newChild) t->count++;
        printf("insertLeftChild result: %s\n\n",
               newChild ? "SUCCESS" : "FAILED (already has left child?)");
    }

    show(t, "After insertLeftChild(7, 6)");

    /* Find leftmost descendant of root (should be 2) */
    TreeNodePtr leftmost = findLeftmost(t->root);
    printf("Leftmost node from root: " ELEMENT_FORMAT "\n",
           leftmost ? leftmost->data : -1);

    destroyTree(t);
    return 0;
}
