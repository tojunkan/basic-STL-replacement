#ifndef AVL_H
#define AVL_H

#include "BinaryTree.h"

/**
 * AVL (Adelson-Velsky and Landis) self-balancing BST sub-library.
 *
 * An AVL tree is a BST where the heights of the left and right subtrees
 * of every node differ by at most 1. This guarantees O(log n) search,
 * insert, and delete operations even in the worst case.
 *
 * Key idea:
 *   Each node stores a BALANCE FACTOR in node->tag:
 *     tag = height(left subtree) - height(right subtree)
 *     Valid range: -1, 0, +1
 *     If |tag| >= 2 after an insertion, the tree is rebalanced via rotations.
 *
 * Rotations (4 cases, named by insertion pattern):
 *   LL (Left-Left):   rightRotate        — single rotation
 *   RR (Right-Right):  leftRotate        — single rotation
 *   LR (Left-Right):  leftRotate + rightRotate — double rotation
 *   RL (Right-Left):  rightRotate + leftRotate — double rotation
 *
 * The tree->compare field MUST be set before calling any AVL function.
 *
 * Usage:
 *   Tree *t = createTree();
 *   t->compare = compareTreeData;
 *   avlInsert(t, 42);
 *   inOrder(t->root, printTreeNode, NULL);  // uses base library traversal
 *   destroyTree(t);                         // base library cleanup works
 */

/* ========== AVL Operations ========== */

/**
 * @brief Insert a value into an AVL tree
 *
 * First performs standard BST insertion, then walks back up the
 * insertion path updating balance factors. If any node becomes
 * unbalanced (|balance| >= 2), the appropriate rotation is applied
 * to restore the AVL property.
 *
 * @param tree Pointer to the tree (tree->compare must be set)
 * @param val  Value to insert
 * @return 1 on success, 0 on failure (duplicate, NULL tree, or malloc failure)
 */
int avlInsert(Tree *tree, TreeDataType val);

/**
 * @brief Search for a value in an AVL tree
 *
 * Identical to BST search — the AVL property does not change the
 * search algorithm. Delegates to bstSearch().
 *
 * @param tree Pointer to the tree
 * @param val  Value to search for
 * @return Pointer to the node, or NULL if not found
 */
TreeNodePtr avlSearch(const Tree *tree, TreeDataType val);

/**
 * @brief Delete a value from an AVL tree and rebalance
 *
 * WARNING: Not yet implemented. Returns 0.
 * AVL deletion is more complex than insertion — each deletion along
 * the path may require rebalancing.
 *
 * @param tree Pointer to the tree
 * @param val  Value to delete
 * @return 1 if deleted, 0 if not found or not implemented
 */
int avlDelete(Tree *tree, TreeDataType val);

#endif /* AVL_H */
