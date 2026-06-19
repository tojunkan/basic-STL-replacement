#ifndef RB_H
#define RB_H

#include "BinaryTree.h"

/**
 * Red-Black Tree — self-balancing BST sub-library.
 *
 * A Red-Black tree is a BST where each node is colored RED or BLACK
 * according to five rules that guarantee O(log n) height:
 *
 *   Rule 1: Every node is either RED or BLACK.
 *   Rule 2: The root is always BLACK.
 *   Rule 3: All NULL leaves are considered BLACK.
 *   Rule 4: A RED node may NOT have a RED parent or RED child
 *           (no two consecutive REDs on any path).
 *   Rule 5: Every path from root to any NULL leaf has the SAME
 *           number of BLACK nodes (the "black height").
 *
 * Color is stored in node->tag: 0 = BLACK, 1 = RED.
 *
 * Compared to AVL: AVL is more strictly balanced (height ≤ 1.44 log₂ n
 * vs RB's 2 log₂ n), so AVL may be faster for search-heavy workloads.
 * RB typically does fewer rotations on insertion, so it may be faster
 * for insert-heavy workloads.
 *
 * The tree->compare field MUST be set before calling any RB function.
 */

/* Color constants stored in node->tag */
#define RB_BLACK 0
#define RB_RED   1

/* ========== RB Operations ========== */

/**
 * @brief Insert a value into a Red-Black tree
 *
 * Inserts as a RED node (standard BST), then fixes any violations
 * of the Red-Black properties via recoloring and rotations.
 *
 * @param tree Pointer to the tree (tree->compare must be set)
 * @param val  Value to insert
 * @return 1 on success, 0 on failure
 */
int rbInsert(Tree *tree, TreeDataType val);

/**
 * @brief Search for a value in a Red-Black tree
 *
 * Identical to BST search (color does not affect search).
 *
 * @param tree Pointer to the tree
 * @param val  Value to search for
 * @return Pointer to the node, or NULL if not found
 */
TreeNodePtr rbSearch(const Tree *tree, TreeDataType val);

/**
 * @brief Verify that the Red-Black properties hold
 *
 * Checks all five RB rules. Useful for debugging and testing.
 *
 * @param tree Pointer to the tree
 * @return 1 if valid RB tree, 0 otherwise
 */
int rbIsValid(const Tree *tree);

#endif /* RB_H */
