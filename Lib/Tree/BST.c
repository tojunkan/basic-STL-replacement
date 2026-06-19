#include "BST.h"
#include <assert.h>

/* ========================================================================
   BST Insertion
   ======================================================================== */

/**
 * @brief Insert a value into a BST
 *
 * Algorithm architecture:
 *   The standard BST insertion algorithm walks down the tree from root,
 *   comparing the new value against each node via tree->compare. It tracks
 *   a parent pointer so that when a NULL child is reached, the new node
 *   can be linked as a leaf.
 *
 * Why this approach:
 *   - O(h) time (h = tree height), does not require rebalancing
 *   - Iterative (not recursive) — avoids stack overflow on deep trees
 *   - Duplicates are rejected by design (BST property forbids equal keys)
 *
 * Edge cases handled:
 *   - NULL tree / NULL compare: immediately returns 0
 *   - Empty tree (root == NULL): new node becomes root, count = 1
 *   - Duplicate value: frees the unused node and returns 0
 *
 * @param tree Pointer to the tree (tree->compare must be set before calling)
 * @param val  Value to insert
 * @return 1 on success, 0 on failure (duplicate, NULL args, or malloc failure)
 */
int bstInsert(Tree *tree, TreeDataType val) {
    assert(tree != NULL);         /* Caller must provide a valid tree */
    assert(tree->compare != NULL); /* compare must be set before any BST operation */
    TreeDataCompare cmp = tree->compare;

    TreeNodePtr newNode = createTreeNode(val);
    if (!newNode) return 0;

    /* Empty tree: the new node becomes the root */
    if (isEmptyTree(tree)) {
        tree->root = newNode;
        tree->count = 1;
        return 1;
    }

    /*
     * Walk down the tree to find the insertion point.
     * We track `prev` (the last non-NULL node seen) because when `cur`
     * becomes NULL we need to link the new node to `prev`.
     */
    TreeNodePtr cur = tree->root, prev = NULL;
    while (cur) {
        prev = cur;
        int result = cmp(val, cur->data);
        if (result < 0) {
            cur = cur->left;
        } else if (result > 0) {
            cur = cur->right;
        } else {
            /* Duplicate: BST semantics disallow equal keys */
            free(newNode);
            return 0;
        }
    }

    /* Link new node as left or right child of prev */
    if (cmp(val, prev->data) < 0)
        prev->left = newNode;
    else
        prev->right = newNode;

    tree->count++;
    return 1;
}

/* ========================================================================
   BST Search
   ======================================================================== */

/**
 * @brief Search for a value in a BST
 *
 * Algorithm architecture:
 *   Iterative binary search. At each step, compare the target value with
 *   the current node. If equal, return the node. If less, go left (all
 *   smaller values are in the left subtree). If greater, go right.
 *
 * Why iterative (not recursive):
 *   - No risk of stack overflow on deep trees
 *   - Slightly faster (no function call overhead per level)
 *   - Trivially O(h) where h is tree height
 *
 * @param tree Pointer to the tree (tree->compare must be set)
 * @param val  Value to search for
 * @return Pointer to the node containing val, or NULL if not found
 */
TreeNodePtr bstSearch(const Tree *tree, TreeDataType val) {
    assert(tree != NULL);         /* Caller must provide a valid tree */
    assert(tree->compare != NULL); /* compare must be set before any BST search */
    TreeDataCompare cmp = tree->compare;
    TreeNodePtr root = tree->root;

    while (root) {
        int result = cmp(val, root->data);
        if (result == 0) return root;
        if (result < 0)
            root = root->left;
        else
            root = root->right;
    }
    return NULL;
}

/* ========================================================================
   BST Find Minimum / Maximum
   ======================================================================== */

/**
 * @brief Find the node with minimum value in a BST
 *
 * Algorithm: walk left from root until reaching a node with no left child.
 * In a BST, the leftmost node holds the smallest value by definition.
 * Equivalent to BinaryTree's findLeftmost() — provided as an alias for
 * semantic clarity in BST contexts.
 */
TreeNodePtr bstFindMin(TreeNodePtr root) {
    return findLeftmost(root);
}

/**
 * @brief Find the node with maximum value in a BST
 *
 * Algorithm: walk right from root until reaching a node with no right child.
 * In a BST, the rightmost node holds the largest value by definition.
 */
TreeNodePtr bstFindMax(TreeNodePtr root) {
    return findRightmost(root);
}

/* ========================================================================
   BST Deletion
   ======================================================================== */

/**
 * @brief Delete a value from a BST
 *
 * Algorithm architecture — three cases:
 *
 *   Case 1 (Leaf node, 0 children):
 *     The simplest case. Remove the node by setting its parent's
 *     corresponding child pointer to NULL, then free the node.
 *
 *   Case 2 (One child):
 *     Bypass the node: link the parent directly to the node's single
 *     child. The BST property is preserved because the child subtree
 *     already satisfies the ordering relative to the grandparent.
 *
 *   Case 3 (Two children):
 *     This is the complex case. We cannot simply remove the node because
 *     we would have two orphan subtrees. Instead:
 *     a) Find the INORDER SUCCESSOR — the leftmost node in the right subtree.
 *        (We could also use the inorder predecessor; successor is chosen by
 *         convention for simplicity.)
 *     b) Copy the successor's data into the target node (so the target's
 *        logical value stays but its data is replaced).
 *     c) Delete the successor node. The successor is guaranteed to have
 *        at most one child (it has no left child by definition of "leftmost"),
 *        so its deletion falls under Case 1 or Case 2.
 *
 *   Special case — deleting the root:
 *     The root has no parent, so instead of updating a parent's child
 *     pointer, we update tree->root directly.
 *
 * Why successor and not predecessor:
 *   - The successor is easier to find (one walk left from right child)
 *   - Symmetry: either works; successor is the standard textbook choice
 *
 * @param tree Pointer to the tree (tree->compare must be set)
 * @param val  Value to delete
 * @return 1 if deleted, 0 if not found or invalid parameters
 */
int bstDelete(Tree *tree, TreeDataType val) {
    assert(tree != NULL);         /* Caller must provide a valid tree */
    assert(tree->compare != NULL); /* compare must be set before any BST deletion */
    if (!tree->root) return 0;     /* Deleting from an empty tree is not an error */
    TreeDataCompare cmp = tree->compare;

    /*
     * Phase 1: Find the target node and its parent.
     * We need the parent to update its child pointer after deletion.
     * The `isLeftChild` flag records whether target is the left or right
     * child of its parent — needed for Case 1 & 2 to know which pointer to update.
     */
    TreeNodePtr parent = NULL;
    TreeNodePtr target = tree->root;
    int isLeftChild = 0;

    while (target) {
        int result = cmp(val, target->data);
        if (result == 0) break;   /* Found it */
        parent = target;
        if (result < 0) {
            target = target->left;
            isLeftChild = 1;
        } else {
            target = target->right;
            isLeftChild = 0;
        }
    }

    if (!target) return 0;  /* Value not found in tree */

    /*
     * Phase 2: Delete target.
     * Branch based on how many children target has.
     */
    if (!target->left || !target->right) {
        /*
         * Case 1 or Case 2: 0 or 1 child.
         * The child is whichever subtree is non-NULL (or NULL if leaf).
         * Bypass target by linking parent directly to child.
         */
        TreeNodePtr child = target->left ? target->left : target->right;

        if (!parent) {
            /* Deleting the root */
            tree->root = child;
        } else if (isLeftChild) {
            parent->left = child;
        } else {
            parent->right = child;
        }
        free(target);
    } else {
        /*
         * Case 3: Two children.
         *
         * Find the inorder successor: walk left from target's right child
         * until we reach a node with no left child. This is the smallest
         * value in the right subtree — it will replace target's value.
         *
         * Why does this preserve the BST property?
         *   - Successor > all nodes in target's left subtree (it's in the right subtree)
         *   - Successor < all other nodes in target's right subtree (it's the minimum there)
         *   So placing successor's value at target's position maintains ordering.
         */
        TreeNodePtr succParent = target;
        TreeNodePtr succ = target->right;

        while (succ->left) {
            succParent = succ;
            succ = succ->left;
        }

        /* Overwrite target's data with successor's data */
        target->data = succ->data;

        /*
         * Now delete the successor from its original position.
         * succ has no left child (by definition of "leftmost"), so it has
         * at most one child (right child may or may not exist).
         * This is effectively Case 1 or Case 2.
         *
         * Two sub-cases:
         *   a) succ is directly target's right child:
         *      link succParent->right to succ->right
         *   b) succ is deeper down the left chain:
         *      link succParent->left to succ->right
         */
        if (succParent == target) {
            succParent->right = succ->right;
        } else {
            succParent->left = succ->right;
        }
        free(succ);
    }

    tree->count--;
    return 1;
}

/* ========================================================================
   BST Validation
   ======================================================================== */

/**
 * @brief Helper: validate BST property with recursive min/max bounds
 *
 * Algorithm architecture:
 *   A binary tree is a BST iff for EVERY node:
 *     - All values in its LEFT subtree are STRICTLY LESS than the node's value
 *     - All values in its RIGHT subtree are STRICTLY GREATER than the node's value
 *
 *   This helper recursively narrows the allowed value range [min, max] as it
 *   descends. Initially min = max = NULL (no bounds, meaning -inf to +inf).
 *   For each node:
 *     - If going LEFT:  the node's value becomes the new MAX bound (all left
 *                        subtree values must be < node->data).
 *     - If going RIGHT: the node's value becomes the new MIN bound (all right
 *                        subtree values must be > node->data).
 *
 * Why this approach (not in-order):
 *   - The inorder approach requires storing a "previous value" across calls,
 *     which is awkward with recursion or requires a global/static variable.
 *   - The min/max bounds approach is purely functional: each recursive call
 *     gets its own narrowed bounds, no shared state.
 *   - It correctly handles the case of equal values (BST requires strict ordering).
 *
 * Why strict inequality (not allowing equals):
 *   - Standard BST definition: no duplicate keys allowed.
 *   - If equals were allowed on both sides, search could go either way
 *     unpredictably.
 */
static int isBSTHelper(const TreeNode *root, const TreeDataType *min,
                       const TreeDataType *max, TreeDataCompare compare) {
    if (!root) return 1;  /* Empty tree is trivially a BST */

    /* Check if node's value is within the allowed bounds */
    if (min && compare(root->data, *min) <= 0) return 0;  /* Too small (or equal) */
    if (max && compare(root->data, *max) >= 0) return 0;  /* Too large (or equal) */

    /*
     * Recurse with narrowed bounds:
     *   Left subtree:  current node's data becomes the new MAX
     *   Right subtree: current node's data becomes the new MIN
     */
    return isBSTHelper(root->left, min, &root->data, compare) &&
           isBSTHelper(root->right, &root->data, max, compare);
}

/**
 * @brief Validate that a tree satisfies the BST property
 *
 * Entry point for BST validation. Delegates to isBSTHelper with
 * unbounded initial limits (NULL = -inf / +inf).
 *
 * @param tree Pointer to the tree (tree->compare must be set)
 * @return 1 if valid BST, 0 otherwise or if tree/compare is NULL
 */
int isBST(const Tree *tree) {
    assert(tree != NULL);         /* Caller must provide a valid tree */
    assert(tree->compare != NULL); /* compare must be set to validate BST property */
    return isBSTHelper(tree->root, NULL, NULL, tree->compare);
}
