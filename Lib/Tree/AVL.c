#include "AVL.h"
#include "BST.h"
#include <assert.h>

/* ========================================================================
   AVL Rotation Helpers

   Rotations are the core of AVL self-balancing. Each rotation restructures
   a local subtree to reduce its height while preserving the BST property
   (all left subtree values < node < all right subtree values).

   Naming convention:
     - rightRotate: the subtree is "heavy" on the left, we rotate right
       to pull the left child up.
     - leftRotate:  the subtree is "heavy" on the right, we rotate left
       to pull the right child up.

   Balance factor convention (stored in node->tag):
     BF = height(left) - height(right)
     BF = -1: right-heavy by 1
     BF =  0: balanced
     BF = +1: left-heavy by 1
     BF = ±2: needs rebalancing (should never persist after rotation)

   After each rotation, the balance factors of the involved nodes are
   recalculated based on the new subtree heights.
   ======================================================================== */

/**
 * @brief Get the balance factor of a node
 * @return BF stored in node->tag, or 0 if node is NULL
 */
static int getBF(TreeNodePtr node) {
    return node ? node->tag : 0;
}

/**
 * @brief Recalculate and update the balance factor for a node
 *
 * Uses the actual heights of left and right subtrees. Called after
 * rotations to set correct balance factors.
 */
static void updateBF(TreeNodePtr node) {
    if (!node) return;
    int lh = getHeight(node->left);
    int rh = getHeight(node->right);
    node->tag = lh - rh;
}

/**
 * @brief Right rotation (LL case)
 *
 * Before (BF(y) >= +2, BF(x) >= +1):   After:
 *        y (BF=+2)                     x (BF=0)
 *       / \                            / \
 *      x   T3                        T1   y
 *     / \                                / \
 *    T1  T2                             T2  T3
 *
 * The BST property is preserved: T1 < x < T2 < y < T3
 *
 * @param y Root of the unbalanced subtree
 * @return x, the new root of this subtree
 */
static TreeNodePtr rightRotate(TreeNodePtr y) {
    assert(y != NULL);  /* Node to rotate must exist */
    TreeNodePtr x  = y->left;
    TreeNodePtr T2 = x->right;

    /* Perform rotation */
    x->right = y;
    y->left  = T2;

    /* Update balance factors — order matters: child first, then parent */
    updateBF(y);
    updateBF(x);

    return x;  /* New subtree root */
}

/**
 * @brief Left rotation (RR case)
 *
 * Before (BF(x) <= -2, BF(y) <= -1):   After:
 *      x (BF=-2)                          y (BF=0)
 *     / \                                / \
 *    T1  y                              x   T3
 *       / \                            / \
 *      T2  T3                        T1  T2
 *
 * @param x Root of the unbalanced subtree
 * @return y, the new root of this subtree
 */
static TreeNodePtr leftRotate(TreeNodePtr x) {
    assert(x != NULL);  /* Node to rotate must exist */
    TreeNodePtr y  = x->right;
    TreeNodePtr T2 = y->left;

    /* Perform rotation */
    y->left  = x;
    x->right = T2;

    /* Update balance factors */
    updateBF(x);
    updateBF(y);

    return y;  /* New subtree root */
}

/* ========================================================================
   AVL Insertion

   Insertion works in two phases:
     Phase 1 — Standard BST insertion (recursive descent).
     Phase 2 — Walk back up the recursion stack. At each ancestor:
       a) Update its balance factor based on children's new heights.
       b) If |BF| >= 2, apply the appropriate rotation.
       c) Return the (possibly new) subtree root to the caller, so the
          parent can update its child pointer.

   Four imbalance cases, identified by the signs of the node's BF and
   its child's BF:

     BF(node)=+2, BF(left)=+1  →  LL case  →  rightRotate(node)
     BF(node)=+2, BF(left)=-1  →  LR case  →  leftRotate(left) + rightRotate(node)
     BF(node)=-2, BF(right)=-1 →  RR case  →  leftRotate(node)
     BF(node)=-2, BF(right)=+1 →  RL case  →  rightRotate(right) + leftRotate(node)

   The rotation itself recalculates BFs for the involved nodes, so after
   the rotation returns, the BFs in that subtree are correct.
   ======================================================================== */

/**
 * @brief Recursive helper for AVL insertion
 *
 * Descends recursively to insert val, then on the way back up:
 *   1. Updates the balance factor of the current node
 *   2. Checks for imbalance (|BF| >= 2)
 *   3. Applies the correct rotation if needed
 *
 * @param root  Current subtree root
 * @param val   Value to insert
 * @param cmp   Comparison function
 * @param grew  Output: set to 1 if subtree height increased (for BF propagation)
 * @param inserted Output: set to 1 if a new node was actually inserted
 * @return The new root of this subtree (may change due to rotation)
 */
static TreeNodePtr avlInsertHelper(TreeNodePtr root, TreeDataType val,
                                   TreeDataCompare cmp,
                                   int *grew, int *inserted) {
    /* Base case: reached insertion point — create new leaf */
    if (!root) {
        TreeNodePtr node = createTreeNode(val);
        if (!node) {
            *grew = 0;
            *inserted = 0;
            return NULL;
        }
        /* node->tag is already 0 (set by createTreeNode) */
        *grew = 1;
        *inserted = 1;
        return node;
    }

    int result = cmp(val, root->data);

    if (result < 0) {
        /* Insert into left subtree */
        int leftGrew = 0;
        root->left = avlInsertHelper(root->left, val, cmp, &leftGrew, inserted);
        if (!(*inserted)) { *grew = 0; return root; }
        if (!leftGrew)    { *grew = 0; return root; }

        root->tag++;  /* Left grew → more left-heavy */
        if (root->tag >= 2) {
            if (getBF(root->left) >= 0) {
                root = rightRotate(root);
            } else {
                root->left = leftRotate(root->left);
                root = rightRotate(root);
            }
            *grew = 0;  /* Rotation restores original height */
        } else {
            *grew = (root->tag != 0);  /* Height grew if now unbalanced (±1) */
        }
    } else if (result > 0) {
        /* Insert into right subtree */
        int rightGrew = 0;
        root->right = avlInsertHelper(root->right, val, cmp, &rightGrew, inserted);
        if (!(*inserted)) { *grew = 0; return root; }
        if (!rightGrew)   { *grew = 0; return root; }

        root->tag--;  /* Right grew → more right-heavy */
        if (root->tag <= -2) {
            if (getBF(root->right) <= 0) {
                root = leftRotate(root);
            } else {
                root->right = rightRotate(root->right);
                root = leftRotate(root);
            }
            *grew = 0;
        } else {
            *grew = (root->tag != 0);
        }
    } else {
        /* Duplicate: do not insert */
        *grew = 0;
        *inserted = 0;
    }

    return root;
}

/* ========================================================================
   Public API
   ======================================================================== */

/**
 * @brief Insert a value into an AVL tree
 *
 * See the detailed algorithm explanation in avlInsertHelper() above.
 *
 * @param tree Pointer to the tree (tree->compare must be set)
 * @param val  Value to insert
 * @return 1 on success, 0 on failure
 */
int avlInsert(Tree *tree, TreeDataType val) {
    assert(tree != NULL);          /* Caller must provide a valid tree */
    assert(tree->compare != NULL);  /* compare must be set for AVL ordering */

    int grew = 0, inserted = 0;
    tree->root = avlInsertHelper(tree->root, val, tree->compare, &grew, &inserted);

    if (inserted) tree->count++;
    return inserted;
}

/**
 * @brief Search for a value in an AVL tree
 *
 * AVL is a BST, so the search algorithm is identical. We delegate
 * to bstSearch() from the BST library.
 */
TreeNodePtr avlSearch(const Tree *tree, TreeDataType val) {
    return bstSearch(tree, val);
}

/**
 * @brief Delete a value from an AVL tree
 *
 * NOT YET IMPLEMENTED. AVL deletion is more complex than insertion:
 * after deleting a node, every ancestor along the path may need
 * rebalancing (unlike insertion where only the first unbalanced
 * node needs fixing). Will be added in a future version.
 */
int avlDelete(Tree *tree, TreeDataType val) {
    (void)tree;
    (void)val;
    fprintf(stderr, "AVL deletion not yet implemented.\n");
    return 0;
}
