# BinaryTree — Generic Binary Tree Base Library

> **File:** `Lib/Tree/BinaryTree.h` / `Lib/Tree/BinaryTree.c`  
> **Depends on:** `Lib/Stack.h`, `Lib/Queue.h`  
> **Generic type:** macro `ELEMENT_TYPE` (default `int`) + `ELEMENT_FORMAT` for printf/scanf  
> **Extensible:** `TreeNode.tag` for sub-library metadata, `Tree.compare` for ordering

---

## 0. Mind Map

```mermaid
mindmap
  root[BinaryTree Base Library]
    Core
      createTreeNode / createTree
      destroySubtree / destroyTree
      getHeight / countNodes
    Traversals
      preOrder / inOrder / postOrder
      levelOrder (BFS)
      Depth variants :: pre/in/post_Depth
      Path variant :: inOrder_Path
      Iterative :: pre/in/postOrderIterative
    Construction
      from Preorder + Inorder
      from Postorder + Inorder
      from Extended String
      from Level-Order Array
      from Triplets
    Query
      isEmptyTree / isLeaf
      countLeaves
      isComplete / isFull / isPerfect
    Search
      findNode :: BFS
      findParent :: BFS
      findLeftmost / findRightmost
    Modify
      swapNodes / swapSubtrees
      invertTree
      insertLeftChild / insertRightChild
      clearTree
    Compare
      areTreesIdentical
      areTreesIsomorphic
    Serialize
      treeToArray
      treeToExtendedString
    Print
      printTree (graphical)
      printTreeNode (simple)
```

---

## 1. Data Structures

```mermaid
classDiagram
    class TreeNode {
        +TreeDataType data
        +TreeNode* left
        +TreeNode* right
        +int tag
        ---
        tag = 0 by default
        Sub-libraries: AVL=BF, RB=color
    }
    
    class Tree {
        +TreeNode* root
        +int count
        +TreeDataCompare compare
        ---
        compare = NULL for plain trees
        Sub-libraries: BST/AVL/RB set this
    }
    
    class Callbacks {
        <<function pointers>>
        VisitFunc: void (*)(TreeNode*, void*)
        DepthVisitFunc: void (*)(TreeNode*, int, void*)
        PathVisitFunc: void (*)(TreeNode*, int*, int, void*)
        TreeDataCompare: int (*)(TreeDataType, TreeDataType)
    }
    
    Tree *-- TreeNode
    note for Callbacks "void* ctx enables caller context<br/>without global variables"
```

---

## 2. Traversal Architecture

```mermaid
flowchart TD
    subgraph Recursive["Recursive Traversals"]
        pre[preOrder N-L-R]
        in[inOrder L-N-R]
        post[postOrder L-R-N]
        level[levelOrder BFS]
        depth_p[preOrder_Depth]
        depth_i[inOrder_Depth]
        depth_po[postOrder_Depth]
        path[inOrder_Path]
    end
    
    subgraph Iterative["Iterative Traversals (Stack-based)"]
        iter_pre[preOrderIterative<br/>push root, pop+visit, push R then L]
        iter_in[inOrderIterative<br/>push left chain, pop+visit, go right]
        iter_post[postOrderIterative<br/>two stacks: s1 for traversal, s2 for output]
    end
    
    subgraph External["External Dependencies"]
        stack[Lib/Stack]
        queue[Lib/Queue]
    end
    
    level --> queue
    iter_pre --> stack
    iter_in --> stack
    iter_post --> stack
    depth_p --> pre
    depth_i --> in
    depth_po --> post
    path --> in
```

---

## 3. Construction Methods — 5 Ways to Build a Tree

| Method | Function | Input | Algorithm |
|--------|----------|-------|-----------|
| Pre+In | `createTreeFromPreIn` | Two int arrays | Root = pre[0]; find in inorder; recurse left/right |
| Post+In | `createTreeFromPostIn` | Two int arrays | Root = post[last]; find in inorder; recurse left/right |
| Extended String | `createTreeFromExtended` | `"1 2 @ @ 3 @ @"` | Recursive preorder; `@` = NULL |
| Level-Order Array | `createTreeFromArray` | `[1,2,3,-1,4]` | BFS with queue; -1 = NULL child |
| Triplets | `createTreeFromTriplets` | `[[parent,L,R], ...]` | Collect unique nodes; validate tree; connect pointers |

**All construction functions assert non-NULL arrays and n > 0.** Mismatched traversal arrays produce a `findIndex` error and return NULL.

---

## 4. Function Dependency

```mermaid
graph TD
    subgraph Core
        cnode[createTreeNode]
        ctree[createTree]
        destroy[destroyTree]
        height[getHeight]
        count[countNodes]
    end
    
    subgraph Traversal
        pre[preOrder]
        in[inOrder]
        post[postOrder]
        level[levelOrder]
        depth[Depth variants]
        path[inOrder_Path]
        iter[Iterative variants]
    end
    
    subgraph Construction["Construction (validated)"]
        prein[createTreeFromPreIn]
        postin[createTreeFromPostIn]
        ext[createTreeFromExtended]
        arr[createTreeFromArray]
        trip[createTreeFromTriplets]
    end
    
    subgraph Query
        find[findNode/findParent]
        pred[isComplete/isFull/isPerfect]
        comp[areTreesIdentical/Isomorphic]
    end
    
    level --> queue[Lib/Queue]
    iter --> stack[Lib/Stack]
    prein --> cnode
    postin --> cnode
    ext --> cnode
    arr --> cnode
    trip --> cnode
    find --> queue
    pred --> queue
```

---

## 5. API Reference — Core

| Function | Summary | Complexity |
|----------|---------|:---:|
| `createTreeNode(data)` | Allocates and initializes node (tag=0) | O(1) |
| `createTree()` | Allocates empty tree (root=NULL, count=0, compare=NULL) | O(1) |
| `destroySubtree(root)` | Recursively frees all nodes in subtree | O(n) |
| `destroyTree(tree)` | Calls destroySubtree + frees Tree struct | O(n) |
| `getHeight(root)` | Max depth (leaf=1, empty=0) | O(n) |
| `countNodes(root)` | Recursively counts nodes | O(n) |

## API Reference — Query

| Function | Return | Algorithm |
|----------|--------|-----------|
| `isEmptyTree(tree)` | 1=empty | tree==NULL or root==NULL |
| `isLeaf(node)` | 1/0 | No children |
| `countLeaves(root)` | int | Recursive sum |
| `isCompleteTree(root)` | 1/0 | BFS + mustBeLeaf flag |
| `isFullTree(root)` | 1/0 | Recursive: 0 or 2 children |
| `isPerfectTree(root)` | 1/0 | Full + all leaves same depth |

## API Reference — Search & Modify

| Function | Return | Algorithm |
|----------|--------|-----------|
| `findNode(root, val, cmp)` | node/NULL | BFS, equality via cmp |
| `findParent(root, val, cmp)` | parent/NULL | BFS, checks children |
| `findLeftmost(root)` | node | Walk left to leaf |
| `findRightmost(root)` | node | Walk right to leaf |
| `swapNodes(tree, a, b, cmp)` | 1/0 | Find parents + swap child pointers |
| `swapSubtrees(root)` | void | Recursively swap L/R |
| `invertTree(tree)` | void | = swapSubtrees(tree->root) |
| `insertLeftChild(parent, data)` | node/NULL | Only if left==NULL |
| `insertRightChild(parent, data)` | node/NULL | Only if right==NULL |
| `clearTree(tree)` | void | Destroy subtree, reset root/count |

---

## 6. Printing System

```c
// Customize tree rendering via PrintCtx
typedef struct {
    int indent;      // Spaces per level (default: 4)
    char L_sign;     // Left child marker  (default: 'L')
    char R_sign;     // Right child marker (default: 'R')
    char wait_sign;  // Continuation line  (default: '|')
    char leaf_sign;  // Leaf connection    (default: '-')
} PrintCtx;

// Example output with default config:
//     L---4
// L---2
// |   R---5
// 1
// R---3
//     R---6
```

---

## 7. Usage Example

```c
#include "BinaryTree.h"

int main() {
    // Build tree from level-order array
    int arr[] = {1, 2, 3, 4, 5, -1, 7};
    Tree *t = createTreeFromArray(arr, 7);
    
    // Traverse
    preOrder(t->root, printTreeNode, NULL);   // → 1 2 4 5 3 7
    inOrder(t->root, printTreeNode, NULL);    // → 4 2 5 1 3 7
    
    // Query
    int h = getHeight(t->root);               // → 3
    int perfect = isPerfectTree(t->root);     // → 0 (gap at 3's left)
    
    // Modify
    invertTree(t);                             // Mirror the tree
    TreeNodePtr node = findNode(t->root, 7, NULL);  // BFS search
    
    // Print graphically
    PrintCtx cfg = {4, 'L', 'R', '|', '-'};
    printTree(t, &cfg);
    
    // Serialize round-trip
    char buf[256];
    treeToExtendedString(t->root, buf, 256);
    Tree *copy = createTreeFromExtended(buf);
    
    destroyTree(t);
    destroyTree(copy);
    return 0;
}
```

---

## 8. Edge Cases

| Condition | Handling |
|-----------|----------|
| Empty tree (root=NULL) | All traversals return immediately; getHeight returns 0 |
| Single node | isLeaf=true, isFull=true, isPerfect=true |
| Inconsistent traversal arrays | `findIndex` returns -1 → stderr + return NULL |
| Extended string with only `@` | Returns NULL |
| Array with first element = NULL_MARK | stderr + return NULL |
| Duplicate/redundant triplets | Triplets validator rejects multiple parents |
| Circular reference in triplets | DFS cycle detection rejects |
