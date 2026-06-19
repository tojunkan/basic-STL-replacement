/**
 * Demo C3: Reconstruct Tree from Preorder + Inorder Traversals
 *
 * Classic interview problem: given the preorder and inorder traversal
 * sequences of a binary tree, reconstruct the original tree.
 *
 * Algorithm insight:
 *   - Preorder's FIRST element is always the ROOT.
 *   - Find that root in the inorder array. Everything to its LEFT in
 *     inorder belongs to the LEFT subtree; everything to its RIGHT
 *     belongs to the RIGHT subtree.
 *   - Recursively apply this logic to each subarray.
 *
 * Example:
 *   Preorder: 3 9 20 15 7
 *   Inorder:  9 3 15 20 7
 *
 *   Step 1: root = 3 (first in preorder)
 *           In inorder, [9] is left subtree, [15,20,7] is right subtree
 *   Step 2: left subtree: pre=[9], in=[9] → leaf 9
 *   Step 3: right subtree: pre=[20,15,7], in=[15,20,7] → root=20
 *           left=[15], right=[7]
 *
 * Result:
 *      3
 *     / \
 *    9  20
 *       / \
 *      15  7
 */

#include "../BinaryTree.h"

static PrintCtx cfg = {4, 'L', 'R', '|', '-'};

int main(void) {
    printf("=== Demo C3: Reconstruct from Preorder + Inorder ===\n\n");

    int preorder[] = {3, 9, 20, 15, 7};
    int inorder[]  = {9, 3, 15, 20, 7};
    int n = 5;

    printf("Input:\n");
    printf("  Preorder: "); for (int i = 0; i < n; i++) printf("%d ", preorder[i]); printf("\n");
    printf("  Inorder:  "); for (int i = 0; i < n; i++) printf("%d ", inorder[i]); printf("\n\n");

    Tree *tree = createTreeFromPreIn(preorder, inorder, n);

    if (!tree) {
        printf("Reconstruction failed!\n");
        return 1;
    }

    printf("Reconstructed tree:\n");
    printTree(tree, &cfg);
    printf("\n");

    /* Verify: preorder of reconstructed tree should match input */
    printf("Preorder verification:  ");
    preOrder(tree->root, printTreeNode, NULL);
    printf("(should match input)\n");

    printf("Inorder verification:   ");
    inOrder(tree->root, printTreeNode, NULL);
    printf("(should match input)\n");

    printf("Postorder verification: ");
    postOrder(tree->root, printTreeNode, NULL);
    printf("\n");

    destroyTree(tree);
    return 0;
}
