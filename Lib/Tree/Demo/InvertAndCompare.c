/**
 * Demo C5: Invert Tree + Compare (Identical vs Isomorphic)
 *
 * Demonstrates three related operations:
 *
 *   invertTree(t):
 *     Recursively swaps every node's left and right children, producing
 *     the MIRROR IMAGE of the original tree.
 *
 *   areTreesIdentical(a, b):
 *     Two trees are identical if they have the EXACT same structure AND
 *     equal data at every corresponding node.
 *
 *   areTreesIsomorphic(a, b):
 *     Two trees are isomorphic if they have the same structure UP TO
 *     MIRRORING. That is, either they match directly, OR they match
 *     after swapping left and right subtrees at any nodes.
 *
 * Key insight demonstrated:
 *   - A tree and its mirror are NOT identical (unless symmetric)
 *   - A tree and its mirror ARE isomorphic
 *   - Two completely different trees are NEITHER identical NOR isomorphic
 */

#include "../BinaryTree.h"

static int intCompare(TreeDataType a, TreeDataType b) {
    int ia, ib;
    memcpy(&ia, &a, sizeof(int));
    memcpy(&ib, &b, sizeof(int));
    return ia - ib;
}

static PrintCtx cfg = {4, 'L', 'R', '|', '-'};

int main(void) {
    printf("=== Demo C5: Invert + Identical + Isomorphic ===\n\n");

    /* Build tree A:
     *      1
     *     / \
     *    2   3
     *   /
     *  4
     */
    Tree *treeA = createTree();
    treeA->root = createTreeNode(1);
    treeA->root->left = createTreeNode(2);
    treeA->root->right = createTreeNode(3);
    treeA->root->left->left = createTreeNode(4);
    treeA->count = 4;

    printf("Tree A:\n");
    printTree(treeA, &cfg);
    printf("\n");

    invertTree(treeA);
    printf("Tree A after invertTree (mirror):\n");
    printTree(treeA, &cfg);
    printf("\n");

    /* Build tree B: identical structure to treeA (post-invert)
     *      1
     *     / \
     *    3   2
     *         \
     *          4
     */
    Tree *treeB = createTree();
    treeB->root = createTreeNode(1);
    treeB->root->left = createTreeNode(3);
    treeB->root->right = createTreeNode(2);
    treeB->root->right->right = createTreeNode(4);
    treeB->count = 4;

    printf("Tree B (built to match inverted A):\n");
    printTree(treeB, &cfg);
    printf("\n");

    /* Invert A again → back to original */
    invertTree(treeA);

    printf("Tree A inverted back to original:\n");
    printTree(treeA, &cfg);
    printf("\n");

    /* Comparisons */
    printf("=== Comparison Results ===\n");
    printf("A vs B identical?   %s (expect No  — structures differ)\n",
           areTreesIdentical((const TreeNode *)treeA->root,
                             (const TreeNode *)treeB->root, intCompare) ? "Yes" : "No");
    printf("A vs B isomorphic?  %s (expect Yes — B is mirror of A)\n",
           areTreesIsomorphic((const TreeNode *)treeA->root,
                              (const TreeNode *)treeB->root, intCompare) ? "Yes" : "No");

    /* Invert A and compare again */
    invertTree(treeA);
    printf("\nAfter inverting A again:\n");
    printf("A (inverted) vs B identical?  %s (expect Yes — now same structure)\n",
           areTreesIdentical((const TreeNode *)treeA->root,
                             (const TreeNode *)treeB->root, intCompare) ? "Yes" : "No");

    destroyTree(treeA);
    destroyTree(treeB);
    return 0;
}
