/**
 * Demo C2: Tree Properties Report
 *
 * Builds three different binary trees and prints a property matrix:
 *   - A perfect complete tree (7 nodes, full and balanced)
 *   - A left-skewed tree (5 nodes, all left children)
 *   - An arbitrary tree (5 nodes, mixed structure)
 *
 * For each tree we report: height, node count, leaf count, and whether
 * it is complete, full, or perfect.
 *
 * This demonstrates the six query/predicate functions:
 *   getHeight, countNodes, countLeaves, isCompleteTree, isFullTree, isPerfectTree
 */

#include "../BinaryTree.h"

/* Build a perfect 7-node tree:
 *        1
 *       / \
 *      2   3
 *     / \ / \
 *    4  5 6  7
 */
static Tree* buildPerfectTree(void) {
    Tree *t = createTree();
    t->root = createTreeNode(1);
    t->root->left = createTreeNode(2);
    t->root->right = createTreeNode(3);
    t->root->left->left = createTreeNode(4);
    t->root->left->right = createTreeNode(5);
    t->root->right->left = createTreeNode(6);
    t->root->right->right = createTreeNode(7);
    t->count = 7;
    return t;
}

/* Build a left-skewed tree:
 *     1
 *    /
 *   2
 *  /
 * 3
 *  \
 *   4
 *  /
 * 5
 */
static Tree* buildSkewedTree(void) {
    Tree *t = createTree();
    t->root = createTreeNode(1);
    t->root->left = createTreeNode(2);
    t->root->left->left = createTreeNode(3);
    t->root->left->left->right = createTreeNode(4);
    t->root->left->left->right->left = createTreeNode(5);
    t->count = 5;
    return t;
}

/* Build an arbitrary 5-node tree:
 *        10
 *       /  \
 *     20   30
 *    /
 *   40
 *    \
 *    50
 */
static Tree* buildArbitraryTree(void) {
    Tree *t = createTree();
    t->root = createTreeNode(10);
    t->root->left = createTreeNode(20);
    t->root->right = createTreeNode(30);
    t->root->left->left = createTreeNode(40);
    t->root->left->left->right = createTreeNode(50);
    t->count = 5;
    return t;
}

static void report(const char *name, Tree *t) {
    printf("  %s:\n", name);
    printf("    Height:        %d\n", getHeight(t->root));
    printf("    Nodes:         %d\n", countNodes(t->root));
    printf("    Leaves:        %d\n", countLeaves(t->root));
    printf("    Complete?      %s\n", isCompleteTree(t->root) ? "Yes" : "No");
    printf("    Full?          %s\n", isFullTree(t->root) ? "Yes" : "No");
    printf("    Perfect?       %s\n", isPerfectTree(t->root) ? "Yes" : "No");
    /* Verify count field */
    printf("    tree->count:   %d\n", t->count);
    printf("\n");
}

int main(void) {
    printf("=== Demo C2: Tree Properties Report ===\n\n");

    Tree *perfect     = buildPerfectTree();
    Tree *skewed      = buildSkewedTree();
    Tree *arbitrary   = buildArbitraryTree();

    /*
     * Property matrix explanation:
     *
     * Perfect tree:   height 3, 7 nodes, 4 leaves.
     *   Complete: Yes (all levels filled left to right)
     *   Full:     Yes (every node has 0 or 2 children)
     *   Perfect:  Yes (full + all leaves at same depth)
     *
     * Skewed tree:    height 5, 5 nodes, 1 leaf.
     *   Complete: No  (level 2 has a gap on the right)
     *   Full:     No  (nodes 1,2,4 have only one child)
     *   Perfect:  No  (not full, not all leaves at same depth)
     *
     * Arbitrary tree: height 4, 5 nodes, 2 leaves.
     *   Complete: No  (right side of level 2 is missing)
     *   Full:     No  (node 20 has only one child)
     *   Perfect:  No
     */
    report("Perfect complete tree", perfect);
    report("Left-skewed tree", skewed);
    report("Arbitrary tree", arbitrary);

    destroyTree(perfect);
    destroyTree(skewed);
    destroyTree(arbitrary);
    return 0;
}
