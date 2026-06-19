/**
 * Demo C6: BST Basic Operations
 *
 * Demonstrates building a Binary Search Tree from scratch:
 *   1. Insert a sequence of numbers (duplicates are automatically rejected)
 *   2. Search for specific values
 *   3. Find the minimum and maximum values
 *   4. Verify BST property with isBST()
 *   5. Visualize the resulting tree structure
 *
 * Input sequence: 50, 30, 70, 20, 40, 60, 80, 35, 45, 65, 75
 *
 * Expected tree structure (balanced-ish):
 *           50
 *        /      \
 *      30        70
 *     /  \      /  \
 *   20   40   60   80
 *       /  \    \  /
 *      35  45   65 75
 *
 * Expected inorder (sorted): 20 30 35 40 45 50 60 65 70 75 80
 */

#include "../BinaryTree.h"
#include "../BST.h"

/**
 * @brief Default comparison for integers (ascending order)
 *
 * BST uses this to determine where each new value belongs:
 *   return < 0  →  val goes to LEFT subtree
 *   return = 0  →  duplicate, rejected
 *   return > 0  →  val goes to RIGHT subtree
 */
static int intCompare(TreeDataType a, TreeDataType b) {
    /* memcpy-based comparison, safe for any TreeDataType */
    int ia, ib;
    memcpy(&ia, &a, sizeof(int));
    memcpy(&ib, &b, sizeof(int));
    return ia - ib;
}

int main(void) {
    printf("=== Demo C6: BST Basic Operations ===\n\n");

    /* Step 1: Create the tree and set the comparison function */
    Tree *bst = createTree();
    bst->compare = intCompare;  /* MUST be set before any BST operation */

    /* Step 2: Insert values one by one */
    int values[] = {50, 30, 70, 20, 40, 60, 80, 35, 45, 65, 75};
    int n = sizeof(values) / sizeof(values[0]);

    printf("Inserting: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", values[i]);
    }
    printf("\n\n");

    for (int i = 0; i < n; i++) {
        int ok = bstInsert(bst, values[i]);
        if (!ok) printf("  (duplicate rejected: %d)\n", values[i]);
    }
    printf("After insertion: count = %d\n\n", bst->count);

    /* Step 3: Inorder traversal — should print sorted order */
    printf("Inorder traversal (should be sorted):\n  ");
    inOrder(bst->root, printTreeNode, NULL);
    printf("\n\n");

    /* Step 4: Search for existing and non-existing values */
    printf("Search tests:\n");
    int searchVals[] = {40, 100, 70, 15};
    for (int i = 0; i < 4; i++) {
        TreeNodePtr found = bstSearch(bst, searchVals[i]);
        printf("  Search %d → %s\n", searchVals[i],
               found ? "FOUND" : "not found");
    }
    printf("\n");

    /* Step 5: Find minimum and maximum */
    TreeNodePtr minNode = bstFindMin(bst->root);
    TreeNodePtr maxNode = bstFindMax(bst->root);
    printf("Minimum value: " ELEMENT_FORMAT "\n", minNode ? minNode->data : -1);
    printf("Maximum value: " ELEMENT_FORMAT "\n\n", maxNode ? maxNode->data : -1);

    /* Step 6: Verify BST property */
    printf("isBST check: %s\n\n", isBST(bst) ? "PASSED" : "FAILED");

    /* Step 7: Visual structure */
    PrintCtx cfg = {4, 'L', 'R', '|', '-'};
    printf("Tree structure:\n");
    printTree(bst, &cfg);

    destroyTree(bst);
    return 0;
}
