#include "RB.h"
#include "BST.h"
#include <assert.h>

/* ========================================================================
   Internal Helpers

   In a Red-Black tree, every node's parent and grandparent context is
   needed to fix violations. Since TreeNode does NOT store a parent
   pointer, we build the ancestor chain using a recursive insert-and-fix
   approach. The recursion naturally gives us access to parent and
   grandparent on the way back up.

   Alternatively, we use an iterative BST insert followed by a fix-up
   loop that uses an explicit stack of ancestors. For clarity, this
   implementation uses recursion.

   NULL leaves are considered BLACK (Rule 3). We treat a NULL child
   pointer as a BLACK node.
   ======================================================================== */

/* Accessor macros for color stored in node->tag */
static int nodeColor(TreeNodePtr node) {
    return node ? node->tag : RB_BLACK;  /* NULL = BLACK (Rule 3) */
}

static void setColor(TreeNodePtr node, int color) {
    if (node) node->tag = color;
}

/**
 * @brief Check if a node is RED
 */
static int isRed(TreeNodePtr node) {
    return node && node->tag == RB_RED;
}

/* ========================================================================
   Rotations (same structure as AVL, but also manage color)
   ======================================================================== */

/**
 * @brief Left rotation (same structure as AVL leftRotate)
 *
 * Before:                     After:
 *      x                          y
 *     / \                        / \
 *    T1  y          →           x   T3
 *       / \                    / \
 *      T2  T3                T1  T2
 *
 * Colors are preserved by the rotation itself; the caller handles
 * any required recoloring for RB fix-up.
 */
static TreeNodePtr leftRotate(TreeNodePtr x) {
    TreeNodePtr y  = x->right;
    TreeNodePtr T2 = y->left;
    y->left  = x;
    x->right = T2;
    return y;  /* New subtree root */
}

/**
 * @brief Right rotation
 */
static TreeNodePtr rightRotate(TreeNodePtr y) {
    TreeNodePtr x  = y->left;
    TreeNodePtr T2 = x->right;
    x->right = y;
    y->left  = T2;
    return x;  /* New subtree root */
}

/* ========================================================================
   Insertion Fix-Up

   After a standard BST insertion colors the new node RED, Rule 4
   ("no two consecutive REDs") may be violated. The fix-up resolves
   this by repeatedly handling the case where BOTH a node and its
   parent are RED.

   Three cases, distinguished by the color of the UNCLE (parent's sibling):

   CASE 1: Uncle is RED
     Recolor: parent → BLACK, uncle → BLACK, grandparent → RED.
     This fixes the local violation but may create a new one at the
     grandparent level. Move the problem pointer up to grandparent
     and repeat.

   CASE 2: Uncle is BLACK, node is an INNER grandchild (LR or RL)
     Rotate the parent away from the node so the node becomes the
     parent's parent. After this, the node becomes an OUTER grandchild,
     falling into Case 3.

   CASE 3: Uncle is BLACK, node is an OUTER grandchild (LL or RR)
     Rotate the grandparent toward the parent, then swap colors of
     parent and grandparent. This restores Rule 4 globally; the loop
     terminates.

   The algorithm is iterative: after inserting the node, we climb up
   fixing violations until we reach the root or a node whose parent
   is BLACK.
   ======================================================================== */

/* ========================================================================
   Recursive Insert + Fix-Up

   The recursive approach naturally tracks ancestors. On returning
   from each recursive call, we check and fix RB violations at the
   current level. This avoids needing explicit parent pointers.
   ======================================================================== */

/**
 * @brief Recursive RB insertion helper
 *
 * Inserts val into the subtree rooted at `root`, then fixes any
 * RB violations on the way back up the recursion.
 *
 * The function maintains the invariant that after it returns,
 * the subtree it modified satisfies RB rules EXCEPT possibly the
 * root of this subtree being RED when its parent is also RED.
 * This "possible violation" propagates upward and is fixed by the caller.
 *
 * Returns the new subtree root (may change due to rotations at higher levels).
 *
 * @param root     Current subtree root
 * @param val      Value to insert
 * @param cmp      Comparison function
 * @param inserted Output: set to 1 if a new node was created
 * @return The new root of this subtree
 */
static TreeNodePtr rbInsertHelper(TreeNodePtr root, TreeDataType val,
                                  TreeDataCompare cmp, int *inserted) {
    /* Base case: insert new RED node */
    if (!root) {
        TreeNodePtr node = createTreeNode(val);
        if (!node) { *inserted = 0; return NULL; }
        node->tag = RB_RED;  /* New nodes are always RED */
        *inserted = 1;
        return node;
    }

    int result = cmp(val, root->data);

    if (result < 0) {
        root->left = rbInsertHelper(root->left, val, cmp, inserted);
        if (!(*inserted)) return root;
    } else if (result > 0) {
        root->right = rbInsertHelper(root->right, val, cmp, inserted);
        if (!(*inserted)) return root;
    } else {
        *inserted = 0;  /* Duplicate */
        return root;
    }

    /*
     * Fix RB violations at the current level.
     *
     * Three cases (from the perspective of the grandparent, i.e., root):
     *
     * CASE 1: Both children are RED (uncle is RED).
     *   Fix: recolor both children BLACK, recolor self RED.
     *   The problem propagates upward — the caller will handle it.
     *
     * CASE 2+3: One child is RED AND that child has a RED child
     *   (uncle is BLACK).  Fix: rotate + recolor.  Problem does NOT
     *   propagate — the black-height and no-RED-RED rules are both
     *   restored locally.
     */

    /* Case 1: Both children RED → recolor (may propagate upward) */
    if (isRed(root->left) && isRed(root->right)) {
        setColor(root->left, RB_BLACK);
        setColor(root->right, RB_BLACK);
        setColor(root, RB_RED);
        return root;
    }

    /* Left side violations (uncle = root->right is BLACK or NULL) */
    if (isRed(root->left)) {
        /* Case 3 (LL): left child RED, left-left grandchild RED */
        if (isRed(root->left->left)) {
            root = rightRotate(root);
            setColor(root, RB_BLACK);
            setColor(root->right, RB_RED);
        }
        /* Case 2+3 (LR): left child RED, left-right grandchild RED */
        else if (isRed(root->left->right)) {
            root->left = leftRotate(root->left);
            root = rightRotate(root);
            setColor(root, RB_BLACK);
            setColor(root->right, RB_RED);
        }
    }

    /* Right side violations (uncle = root->left is BLACK or NULL) */
    if (isRed(root->right)) {
        /* Case 3 (RR): right child RED, right-right grandchild RED */
        if (isRed(root->right->right)) {
            root = leftRotate(root);
            setColor(root, RB_BLACK);
            setColor(root->left, RB_RED);
        }
        /* Case 2+3 (RL): right child RED, right-left grandchild RED */
        else if (isRed(root->right->left)) {
            root->right = rightRotate(root->right);
            root = leftRotate(root);
            setColor(root, RB_BLACK);
            setColor(root->left, RB_RED);
        }
    }

    return root;
}

/* ========================================================================
   Public API
   ======================================================================== */

/**
 * @brief Insert a value into a Red-Black tree
 *
 * 1. Standard BST insert, coloring the new node RED.
 * 2. Fix RB violations recursively on the way back up.
 * 3. After insertion, ensure root is BLACK (Rule 2).
 *
 * @param tree Pointer to the tree (tree->compare must be set)
 * @param val  Value to insert
 * @return 1 on success, 0 on failure
 */
int rbInsert(Tree *tree, TreeDataType val) {
    assert(tree != NULL);          /* Caller must provide a valid tree */
    assert(tree->compare != NULL);  /* compare must be set for RB ordering */

    int inserted = 0;
    tree->root = rbInsertHelper(tree->root, val, tree->compare, &inserted);

    if (inserted) {
        /*
         * Rule 2: The root must always be BLACK.
         * The root might have turned RED during fix-up propagation.
         * Setting it to BLACK also increases the black-height of all
         * paths by 1, which preserves Rule 5.
         */
        tree->root->tag = RB_BLACK;
        tree->count++;
    }
    return inserted;
}

/**
 * @brief Search for a value in a Red-Black tree
 *
 * Identical to BST search. Color does not affect the BST ordering.
 */
TreeNodePtr rbSearch(const Tree *tree, TreeDataType val) {
    return bstSearch(tree, val);
}

/* ========================================================================
   RB Validation

   Verifies all five RB rules by traversing the tree:
     Rule 1: Every node is RED or BLACK → checked implicitly by tag values
     Rule 2: Root is BLACK
     Rule 3: NULL leaves are BLACK → assumed by nodeColor(NULL) = BLACK
     Rule 4: No RED node has a RED child
     Rule 5: All root-to-leaf paths have the same black-height
   ======================================================================== */

/**
 * @brief Recursive helper for RB validation
 *
 * Returns the black-height of the subtree if valid, or -1 if a
 * violation is found. The black-height is the number of BLACK nodes
 * on any path from this node to a leaf (not counting NULL leaves).
 */
static int rbValidateHelper(const TreeNode *root) {
    if (!root) return 1;  /* NULL leaf: count as 1 black (Rule 3) */

    /* Rule 4: If node is RED, both children must be BLACK */
    if (isRed((TreeNodePtr)root)) {
        if (isRed(root->left) || isRed(root->right)) return -1;
    }

    /* Recursively check subtrees and get their black-heights */
    int leftBH = rbValidateHelper(root->left);
    int rightBH = rbValidateHelper(root->right);

    /* If either subtree has a violation, propagate the error */
    if (leftBH == -1 || rightBH == -1) return -1;

    /* Rule 5: Both subtrees must have the same black-height */
    if (leftBH != rightBH) return -1;

    /* Return this subtree's black-height */
    return leftBH + (nodeColor((TreeNodePtr)root) == RB_BLACK ? 1 : 0);
}

/**
 * @brief Verify that the Red-Black properties hold
 *
 * Checks all five RB rules by calling rbValidateHelper and also
 * verifying Rule 2 (root must be BLACK).
 *
 * @param tree Pointer to the tree
 * @return 1 if valid, 0 otherwise
 */
int rbIsValid(const Tree *tree) {
    assert(tree != NULL);  /* Caller must provide a valid tree */

    /* Rule 2: Root must be BLACK */
    if (tree->root && tree->root->tag != RB_BLACK) return 0;

    /* Rule 1,4,5 checked recursively */
    return rbValidateHelper(tree->root) != -1;
}
