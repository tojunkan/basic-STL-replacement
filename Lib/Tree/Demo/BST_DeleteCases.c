/**
 * Demo C7: BST Deletion — Three Cases Step by Step
 *
 * Builds a BST and demonstrates the three deletion cases:
 *
 *   Case 1 (Leaf node):  Delete a node with NO children.
 *       Simply remove it — no restructuring needed.
 *       Example: delete 65 (leaf under 60).
 *
 *   Case 2 (One child):  Delete a node with ONE child.
 *       Bypass the node: link its parent directly to its single child.
 *       The BST property is preserved because the child subtree already
 *       satisfies the ordering relative to the grandparent.
 *       Example: delete 60 (has only right child 65).
 *
 *   Case 3 (Two children): Delete a node with TWO children.
 *       This is the complex case. Strategy:
 *       a) Find the INORDER SUCCESSOR — leftmost node in the right subtree.
 *          The successor is the smallest value larger than the target.
 *       b) Copy the successor's DATA into the target node.
 *       c) Delete the SUCCESSOR from its original position. The successor
 *          is guaranteed to have at most one child (it has no left child),
 *          so its deletion falls under Case 1 or Case 2.
 *       Example: delete 50 (root, with left=30, right=70).
 *                Successor is 60 (leftmost in right subtree).
 *
 * After each deletion, we print the inorder traversal to verify the BST
 * property is preserved.
 */

#include "../BinaryTree.h"
#include "../BST.h"

static int intCompare(TreeDataType a, TreeDataType b) {
    int ia, ib;
    memcpy(&ia, &a, sizeof(int));
    memcpy(&ib, &b, sizeof(int));
    return ia - ib;
}

/* Helper: build and print a demo */
static void printState(Tree *bst, const char *label) {
    printf("--- %s ---\n", label);
    printf("Inorder (sorted): ");
    inOrder(bst->root, printTreeNode, NULL);
    printf("\n");
    PrintCtx cfg = {4, 'L', 'R', '|', '-'};
    printTree(bst, &cfg);
    printf("\n");
}

int main(void) {
    printf("=== Demo C7: BST Deletion — Three Cases ===\n\n");

    /* Build the initial BST:
     *         50
     *       /    \
     *     30      70
     *    /  \    /  \
     *  20   40  60  80
     *             \
     *             65
     */
    Tree *bst = createTree();
    bst->compare = intCompare;
    int vals[] = {50, 30, 70, 20, 40, 60, 80, 65};
    for (int i = 0; i < 8; i++) bstInsert(bst, vals[i]);

    printf("Initial BST:\n");
    printState(bst, "Initial tree");

    /* ================================================================
     * Case 1: Delete a LEAF node (65)
     * ================================================================
     * 65 has no children. The only thing needed is to set its parent's
     * corresponding child pointer (60->right) to NULL, then free 65.
     */
    printf("=== Case 1: Delete leaf node 65 ===\n");
    printf("65 has no children → simply remove it\n\n");
    bstDelete(bst, 65);
    printState(bst, "After deleting leaf 65");

    /* ================================================================
     * Case 2: Delete a node with ONE CHILD (60)
     * ================================================================
     * 60 has only a right child (65, now deleted... but originally 60
     * had right=65). After deleting 65, 60 is a leaf.
     * Let's instead demonstrate by deleting 60 first, then rethinking.
     *
     * Actually let's use a fresh tree for clarity since 65 was already
     * deleted. We'll rebuild.
     * ================================================================ */
    destroyTree(bst);

    /* Rebuild: slightly different tree where 60 clearly has one child */
    bst = createTree();
    bst->compare = intCompare;
    int vals2[] = {50, 30, 70, 20, 40, 60, 80, 65};
    /* Same tree structure. 60 has one right child (65). */
    for (int i = 0; i < 8; i++) bstInsert(bst, vals2[i]);

    printf("=== Case 2: Delete node 60 (one child) ===\n");
    printf("60 has right child 65 → bypass 60, link 50->right = 65\n\n");
    bstDelete(bst, 60);
    printState(bst, "After deleting 60 (one-child case)");

    /* ================================================================
     * Case 3: Delete a node with TWO CHILDREN (50, the root)
     * ================================================================
     * 50 is the root with left=30 and right=70.
     * - Find inorder successor: leftmost in right subtree = 65
     *   (walk right from 50→70, then left from 70→65; 65 has no left child)
     * - Copy 65's data into 50's node: root->data = 65
     * - Delete 65 from its original position (Case 1: 65 is a leaf)
     *
     * After: root has data 65, structure preserved, BST valid.
     */
    printf("=== Case 3: Delete node 50 (root, two children) ===\n");
    printf("50 has left=30, right=70\n");
    printf("→ Inorder successor is 65 (leftmost in right subtree)\n");
    printf("→ Copy 65 into 50's position, delete original 65\n\n");
    bstDelete(bst, 50);
    printState(bst, "After deleting 50 (two-child case)");

    /* Verify the BST property is still intact */
    printf("isBST check: %s\n", isBST(bst) ? "PASSED" : "FAILED");

    destroyTree(bst);
    return 0;
}
