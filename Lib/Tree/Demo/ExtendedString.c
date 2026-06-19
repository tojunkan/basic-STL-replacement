/**
 * Demo C4: Extended String Deserialization
 *
 * Demonstrates createTreeFromExtended(), which builds a binary tree from
 * a compact preorder string where '@' marks a NULL (absent) node.
 *
 * Format: each node's value followed by its left subtree then right subtree.
 * '@' means "no node here" — the recursive descent stops.
 *
 * Example: "1 2 4 @ @ 5 @ @ 3 @ 6 @ @"
 *
 * This encodes the tree:
 *        1
 *       / \
 *      2   3
 *     / \   \
 *    4   5   6
 *
 * Useful for quickly defining tree structures in text form for testing.
 */

#include "../BinaryTree.h"

static PrintCtx cfg = {4, 'L', 'R', '|', '-'};

int main(void) {
    printf("=== Demo C4: Extended String Deserialization ===\n\n");

    /* The '@' is the TREE_NULL_SYMBOL — each marks an absent child */
    const char *str = "1 2 4 @ @ 5 @ @ 3 @ 6 @ @";
    printf("Input string: \"%s\"\n\n", str);

    /* Cast away const — createTreeFromExtended needs non-const for sscanf */
    Tree *tree = createTreeFromExtended((char *)str);

    if (!tree) {
        printf("Deserialization failed!\n");
        return 1;
    }

    printf("Reconstructed tree:\n");
    printTree(tree, &cfg);
    printf("\n");

    /* Verify with traversals */
    printf("Preorder:  "); preOrder(tree->root, printTreeNode, NULL); printf("\n");
    printf("Inorder:   "); inOrder(tree->root, printTreeNode, NULL); printf("\n");
    printf("Postorder: "); postOrder(tree->root, printTreeNode, NULL); printf("\n");

    printf("\nNode count: %d (tree->count = %d)\n",
           countNodes(tree->root), tree->count);

    destroyTree(tree);
    return 0;
}
