# BST — Binary Search Tree

> **File:** `Lib/Tree/BST.h` / `Lib/Tree/BST.c`  
> **Depends on:** `BinaryTree.h`  
> **Key insight:** stores `TreeDataCompare` in `Tree.compare` — no per-call compare parameter needed

---

## 0. Mind Map

```mermaid
mindmap
  root[Binary Search Tree]
    Property
      Left < Node < Right
      No duplicate keys
    Operations
      bstInsert -> O(h)
      bstSearch -> O(h)
      bstDelete -> O(h)
      bstFindMin -> walk left
      bstFindMax -> walk right
      isBST -> recursive bounds
    Delete Cases
      Case 1 :: Leaf
      Case 2 :: One child
      Case 3 :: Two children
    Dependencies
      BinaryTree.h
      Tree.compare
    Complexity
      Average -> O(log n)
      Worst -> O(n) skewed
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
    }
    
    class Tree {
        +TreeNode* root
        +int count
        +TreeDataCompare compare
        ---
        compare is MANDATORY
        for all BST operations
    }
    
    class BST_Public {
        +bstInsert(Tree*, val) int
        +bstSearch(Tree*, val) TreeNode*
        +bstDelete(Tree*, val) int
        +bstFindMin(TreeNode*) TreeNode*
        +bstFindMax(TreeNode*) TreeNode*
        +isBST(Tree*) int
    }
    
    class BST_Internal {
        -isBSTHelper(root, min, max, cmp) int
    }
    
    Tree *-- TreeNode
    BST_Public --> Tree
    BST_Public ..> BST_Internal
```

---

## 2. Insertion & Search Algorithm

```mermaid
flowchart TD
    subgraph Insert["bstInsert(tree, val)"]
        A1[assert tree != NULL<br/>assert tree->compare != NULL] --> B1[createTreeNode val]
        B1 --> C1{tree->root == NULL?}
        C1 -->|yes| D1[root = new node<br/>count = 1, return 1]
        C1 -->|no| E1[cur = root, prev = NULL]
        E1 --> F1{"compare(val, cur->data)"}
        F1 -->|"val smaller"| G1[cur = cur->left]
        F1 -->|"val larger"| H1[cur = cur->right]
        F1 -->|"val equal"| I1[free new node<br/>DUPLICATE, return 0]
        G1 --> J1{cur == NULL?}
        H1 --> J1
        J1 -->|no| E1
        J1 -->|yes| K1[link new node as<br/>prev->left or prev->right<br/>count++, return 1]
    end
    
    subgraph Search["bstSearch(tree, val)"]
        A2[root = tree->root] --> B2{root != NULL?}
        B2 -->|no| Z2[return NULL]
        B2 -->|yes| C2{"compare(val, root->data)"}
        C2 -->|"equal"| D2[return root]
        C2 -->|"smaller"| E2[root = root->left]
        C2 -->|"larger"| F2[root = root->right]
        E2 --> B2
        F2 --> B2
    end
```

---

## 3. Delete — Three Cases

```
  Case 1 (Leaf):          Case 2 (One child):       Case 3 (Two children):
     parent                    parent                    target(50)
       |                         |                      /        \
    target(65)               target(60)              left(30)  right(70)
                             /                             \
                          child(65)                    succ(60) ← inorder successor
                                                          \
    → just free it        → bypass: link parent          copy succ->data to target
                            directly to child           delete succ (Case 1 or 2)
```

```mermaid
flowchart TD
    A[bstDelete tree val] --> B[Find target node<br/>and its parent]
    B --> C{Found?}
    C -->|no| Z[return 0]
    C -->|yes| D{How many children?}
    
    D -->|0 children<br/>Leaf| E[Set parent's child = NULL<br/>free target]
    D -->|1 child| F[Link parent → child<br/>bypass target<br/>free target]
    D -->|2 children| G[Find inorder successor<br/>= leftmost of right subtree]
    
    G --> H[Copy successor data to target]
    H --> I[Delete successor<br/>successor has ≤ 1 child<br/>→ Case 1 or Case 2]
    
    E --> J[tree->count--]
    F --> J
    I --> J
    J --> K[return 1]
```

---

## 4. API Reference

| Function | Signature | Return | Complexity | Precondition |
|----------|-----------|--------|:---:|------|
| `bstInsert` | `int bstInsert(Tree *, TreeDataType)` | 1/0 | O(h) | tree≠NULL, compare≠NULL |
| `bstSearch` | `TreeNodePtr bstSearch(const Tree *, TreeDataType)` | node/NULL | O(h) | tree≠NULL, compare≠NULL |
| `bstDelete` | `int bstDelete(Tree *, TreeDataType)` | 1/0 | O(h) | tree≠NULL, compare≠NULL |
| `bstFindMin` | `TreeNodePtr bstFindMin(TreeNodePtr)` | node/NULL | O(h) | — |
| `bstFindMax` | `TreeNodePtr bstFindMax(TreeNodePtr)` | node/NULL | O(h) | — |
| `isBST` | `int isBST(const Tree *)` | 1/0 | O(n) | tree≠NULL, compare≠NULL |

---

## 5. Performance (from Benchmark)

| Scenario | BST | AVL | Notes |
|----------|:---:|:---:|------|
| Insert (random 20k) | **0.005s** | 0.005s | BST tied (no rotation overhead with random data) |
| Insert (sequential 5k) | 0.058s | **0.001s** | BST degenerates to linked list (height=5000) |
| Search (50k queries) | 0.011s | **0.010s** | AVL slightly faster (height 17 vs 31) |
| Height (random) | 31 | **17** | AVL is 1.8× flatter |
| Height (sequential) | **5000** | **13** | BST is O(n) without balancing |

---

## 6. IsBST — Recursive Bounds Algorithm

```mermaid
flowchart TD
    A["isBST(tree)"] --> B["isBSTHelper(root, min=NULL, max=NULL)"]
    B --> C{root == NULL?}
    C -->|yes| D[return 1<br/>empty tree is valid BST]
    C -->|no| E{"min != NULL AND<br/>root->data <= min?"}
    E -->|yes| F[return 0<br/>violation: too small]
    E -->|no| G{"max != NULL AND<br/>root->data >= max?"}
    G -->|yes| H[return 0<br/>violation: too large]
    G -->|no| I["Check left: isBSTHelper(left, min, &root->data)"]
    I --> J["Check right: isBSTHelper(right, &root->data, max)"]
    J --> K["return left_OK AND right_OK"]
```

---

## 7. Usage Example

```c
#include "BST.h"

static int intCmp(TreeDataType a, TreeDataType b) {
    int ia, ib;
    memcpy(&ia, &a, sizeof(int)); memcpy(&ib, &b, sizeof(int));
    return ia - ib;
}

int main() {
    Tree *bst = createTree();
    bst->compare = intCmp;          // MUST be set

    bstInsert(bst, 50);             // root
    bstInsert(bst, 30);             // left child
    bstInsert(bst, 70);             // right child

    TreeNodePtr found = bstSearch(bst, 30);  // → node with 30
    bstDelete(bst, 30);                       // Case 1: leaf deletion

    int valid = isBST(bst);          // → 1
    inOrder(bst->root, printTreeNode, NULL);  // → 50 70

    destroyTree(bst);
    return 0;
}
```

---

## 8. Edge Cases

| Condition | Handling |
|-----------|----------|
| Empty tree | Insert creates root; search/delete return NULL/0 |
| Duplicate key | `bstInsert` returns 0, frees unused node |
| Delete root (0 children) | `tree->root = NULL` |
| Delete root (1 child) | `tree->root = child` |
| Delete root (2 children) | Replace with successor, delete successor |
| `tree->compare` not set | `assert` fires in debug build |
| Skewed data (1,2,3,…) | Tree becomes linked list — use AVL or RB instead |
