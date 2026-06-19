#ifndef BST_H
#define BST_H

#include "BinaryTree.h"

/**
 * BST (Binary Search Tree) sub-library.
 *
 * This library extends the BinaryTree base library with search-tree-specific
 * operations. It uses tree->compare (stored in the Tree struct) for all
 * comparisons, so callers do NOT need to pass a compare function to each call.
 *
 * All functions operate on the base Tree/TreeNode types. The node->tag field
 * is available for balanced-tree variants (AVL, RB, etc.) to use.
 *
 * Usage:
 *   1. Create a Tree via the base library:      Tree *t = createTree();
 *   2. Set the comparison function:              t->compare = compareTreeData;
 *   3. Use BST operations:                      bstInsert(t, 42);
 *   4. Use base library functions for traversal: inOrder(t->root, printFunc, NULL);
 *   5. Destroy via the base library:             destroyTree(t);
 */

/* ========== BST Operations ========== */

/**
 * @brief Insert a value into a BST
 *
 * Standard BST insertion: walk down from root, comparing val against each node.
 * Insert as a leaf when a NULL child pointer is reached. Duplicates are rejected.
 * The node->tag field is initialized to 0 (available for balanced-tree variants).
 *
 * @param tree Pointer to the tree (tree->compare must be set)
 * @param val  Value to insert
 * @return 1 on success, 0 on failure (duplicate, NULL tree, NULL compare, or malloc failure)
 */
int bstInsert(Tree *tree, TreeDataType val);

/**
 * @brief Search for a value in a BST
 *
 * Iterative binary search using tree->compare. O(h) where h is tree height.
 *
 * @param tree Pointer to the tree
 * @param val  Value to search for
 * @return Pointer to the node containing val, or NULL if not found
 */
TreeNodePtr bstSearch(const Tree *tree, TreeDataType val);

/**
 * @brief Find the node with minimum value in a BST
 *
 * Walks left from root until reaching a node with no left child.
 * Equivalent to findLeftmost(root).
 *
 * @param root Root of the BST (or any subtree)
 * @return Pointer to the minimum node, or NULL if root is NULL
 */
TreeNodePtr bstFindMin(TreeNodePtr root);

/**
 * @brief Find the node with maximum value in a BST
 *
 * Walks right from root until reaching a node with no right child.
 * Equivalent to findRightmost(root).
 *
 * @param root Root of the BST (or any subtree)
 * @return Pointer to the maximum node, or NULL if root is NULL
 */
TreeNodePtr bstFindMax(TreeNodePtr root);

/**
 * @brief Delete a value from a BST
 *
 * Three cases:
 *   Case 1 (Leaf): Simply remove the node.
 *   Case 2 (One child): Bypass the node, linking parent to its single child.
 *   Case 3 (Two children): Replace with inorder successor, then delete successor.
 *
 * @param tree Pointer to the tree (tree->compare must be set)
 * @param val  Value to delete
 * @return 1 if deleted, 0 if not found or invalid parameters
 */
int bstDelete(Tree *tree, TreeDataType val);

/**
 * @brief Validate that a tree satisfies the BST property
 *
 * Uses recursive min/max bounds algorithm. Each node's value must be:
 *   - Strictly greater than all values in its left subtree
 *   - Strictly less than all values in its right subtree
 *
 * @param tree Pointer to the tree (tree->compare must be set)
 * @return 1 if valid BST, 0 otherwise (or if tree/compare is NULL)
 */
int isBST(const Tree *tree);

#endif /* BST_H */
