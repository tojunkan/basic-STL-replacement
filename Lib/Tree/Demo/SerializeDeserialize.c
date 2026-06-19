/**
 * Demo C8: Serialize and Deserialize — Full Round-Trip
 *
 * Demonstrates the serialize → deserialize pipeline:
 *   1. Build a tree
 *   2. Serialize it to an extended string via treeToExtendedString()
 *   3. Print the serialized string
 *   4. Deserialize it back via createTreeFromExtended()
 *   5. Verify the round-trip with areTreesIdentical()
 *
 * The extended string format uses '@' to mark null nodes, enabling
 * unambiguous reconstruction from preorder alone.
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
    printf("=== Demo C8: Serialize / Deserialize Round-Trip ===\n\n");

    /* Step 1: Build original tree
     *       5
     *      / \
     *     3   8
     *    /   / \
     *   2   7   9
     */
    Tree *original = createTree();
    original->root = createTreeNode(5);
    original->root->left = createTreeNode(3);
    original->root->right = createTreeNode(8);
    original->root->left->left = createTreeNode(2);
    original->root->right->left = createTreeNode(7);
    original->root->right->right = createTreeNode(9);
    original->count = 6;

    printf("Original tree:\n");
    printTree(original, &cfg);
    printf("\n");

    /* Step 2: Serialize to string */
    char buffer[512];
    int len = treeToExtendedString(original->root, buffer, sizeof(buffer));
    printf("Serialized (%d chars): \"%s\"\n\n", len, buffer);

    /* Step 3: Deserialize from string */
    Tree *reconstructed = createTreeFromExtended(buffer);
    if (!reconstructed) {
        printf("Deserialization failed!\n");
        destroyTree(original);
        return 1;
    }

    printf("Reconstructed tree:\n");
    printTree(reconstructed, &cfg);
    printf("\n");

    /* Step 4: Verify round-trip */
    int identical = areTreesIdentical(
        (const TreeNode *)original->root,
        (const TreeNode *)reconstructed->root, intCompare);

    printf("Round-trip verification (areTreesIdentical): %s\n",
           identical ? "PASSED" : "FAILED");

    if (identical) {
        printf("Original and reconstructed trees are identical.\n");
    }

    destroyTree(original);
    destroyTree(reconstructed);
    return identical ? 0 : 1;
}
