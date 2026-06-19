# AVL Tree — Self-Balancing Binary Search Tree

> **File:** `Lib/Tree/AVL.h` / `Lib/Tree/AVL.c`  
> **Depends on:** `BinaryTree.h`, `BST.h`  
> **Key insight:** uses `TreeNode.tag` as balance factor (BF = height(left) - height(right))

---

## 0. Overview — Mind Map

```mermaid
mindmap
  root[AVL Tree]
    Data Structures
      TreeNode.tag = BF
      Tree.compare
      Valid BF :: -1 0 +1
    Rotations
      LL :: rightRotate
      RR :: leftRotate
      LR :: double rotation
      RL :: double rotation
    Public API
      avlInsert
      avlSearch
      avlDelete
    Internal Helpers
      getBF
      updateBF
      rightRotate
      leftRotate
      avlInsertHelper
    Dependencies
      BinaryTree.h
      BST.h
    Complexity
      Search :: O(log n)
      Insert :: O(log n)
      Height :: ≤ 1.44 log n
```

---

## 1. Class Diagram

```mermaid
classDiagram
    class TreeNode {
        +TreeDataType data
        +TreeNode* left
        +TreeNode* right
        +int tag
        ---
        AVL: tag = balance factor
        BF = height(L) - height(R)
        range: -1, 0, +1
    }
    
    class Tree {
        +TreeNode* root
        +int count
        +TreeDataCompare compare
        ---
        compare MUST be set
        before any AVL operation
    }
    
    class AVL_Internal {
        <<static, in AVL.c>>
        -getBF(TreeNode*) int
        -updateBF(TreeNode*) void
        -rightRotate(TreeNode*) TreeNode*
        -leftRotate(TreeNode*) TreeNode*
        -avlInsertHelper(...) TreeNode*
    }
    
    class AVL_Public {
        <<AVL.h>>
        +avlInsert(Tree*, val) int
        +avlSearch(Tree*, val) TreeNode*
        +avlDelete(Tree*, val) int (NYI)
    }
    
    class BST {
        <<BST.h>>
        +bstSearch(Tree*, val) TreeNode*
        +bstFindMin(root) TreeNode*
        +bstFindMax(root) TreeNode*
        +isBST(Tree*) int
    }
    
    Tree *-- TreeNode : root
    AVL_Public --> Tree : operates on
    AVL_Public ..> AVL_Internal : calls
    AVL_Public --> BST : delegates search
    AVL_Internal --> TreeNode : reads/writes tag
```

---

## 2. Insertion Algorithm — Flowchart

```mermaid
flowchart TD
    A([avlInsert tree, val]) --> B{tree->root == NULL?}
    B -->|yes| C[Create root node<br/>tree->count = 1]
    C --> Z([done])
    
    B -->|no| D[avlInsertHelper<br/>recursive descent]
    
    D --> E{Compare val<br/>vs node->data}
    E -->|val &lt;| F[Recurse LEFT]
    E -->|val &gt;| G[Recurse RIGHT]
    E -->|val =| H[DUPLICATE<br/>return 0]
    H --> Z
    
    F --> I{Child grew?}
    G --> I
    
    I -->|no| J[Return unchanged]
    J --> Z
    
    I -->|yes| K[Update BF<br/>tag++ for left<br/>tag-- for right]
    
    K --> L{"BF out of range?"}
    L -->|no| M[grew = BF != 0<br/>return]
    M --> Z
    
    L -->|yes| N{Which case?}
    N -->|"BF=+2, L>=0"| O["LL: rightRotate(y)"]
    N -->|"BF=+2, L<0"| P["LR: leftRotate(L)+rightRotate(y)"]
    N -->|"BF=-2, R<=0"| Q["RR: leftRotate(x)"]
    N -->|"BF=-2, R>0"| R["RL: rightRotate(R)+leftRotate(x)"]
    
    O --> S[grew = 0<br/>rotation restores height]
    P --> S
    Q --> S
    R --> S
    S --> Z
    
    style O fill:#c8e6c9
    style P fill:#fff9c4
    style Q fill:#c8e6c9
    style R fill:#fff9c4
```

---

## 3. Real Benchmark Data

*Measured on N=20,000 random insertions, 50,000 random searches. (BST_AVL_RB_Benchmark.c)*

### Random Data

| Metric | BST | AVL | Red-Black |
|--------|:---:|:---:|:---:|
| Insert time | 0.010s | 0.012s | 0.014s |
| Tree height | 31 | **17** | **17** |
| Search time (50k queries) | 0.025s | 0.021s | **0.020s** |

### Sequential Data (worst case)

| Metric | BST | AVL | Red-Black |
|--------|:---:|:---:|:---:|
| Insert time | 0.129s | **0.003s** | 0.004s |
| Tree height | **5000 (linked list!)** | **13** | **18** |

### Mixed Workload

| Scenario | BST | AVL | Red-Black |
|----------|:---:|:---:|:---:|
| 70% search + 30% insert | 0.008s | **0.008s** | 0.011s |
| 30% search + 70% insert | 0.010s | 0.009s | **0.009s** |

### Key Takeaways

| Rule | Why |
|------|-----|
| **Random data → BST is fine** | 0 rotations, naturally ~log n height |
| **Search-heavy → AVL** | Lowest height (17 vs 31 vs 68) = fewest comparisons |
| **Insert-heavy → BST or Red-Black** | BST: 0 rotations. RB: fewer rotations than AVL |
| **Sequential data → must use balanced tree** | BST degenerates to O(n) linked list |

---

## 4. Function Dependency Graph

```mermaid
graph TD
    subgraph AVL_Public["AVL Public"]
        insert[avlInsert]
        search[avlSearch]
    end
    
    subgraph AVL_Internal["AVL Internal (static)"]
        helper[avlInsertHelper]
        getbf[getBF]
        updatebf[updateBF]
        rr[rightRotate]
        lr[leftRotate]
    end
    
    subgraph BinaryTree["BinaryTree (base)"]
        cnode[createTreeNode]
        height[getHeight]
        destroy[destroyTree]
    end
    
    subgraph BST_Lib["BST (base)"]
        bsearch[bstSearch]
    end
    
    insert --> helper
    helper --> getbf
    helper --> updatebf
    helper -->|LL/LR| rr
    helper -->|RR/RL| lr
    rr --> updatebf
    lr --> updatebf
    updatebf --> height
    helper --> cnode
    search --> bsearch
    insert --> cnode
    destroy --> cnode
```

---

## 5. API Reference

| Function | Signature | Return | Complexity | Precondition (assert) |
|----------|-----------|--------|:---:|------|
| `avlInsert` | `int avlInsert(Tree *, TreeDataType)` | 1=ok, 0=dup/fail | O(log n) | tree≠NULL, compare≠NULL |
| `avlSearch` | `TreeNodePtr avlSearch(const Tree *, TreeDataType)` | node / NULL | O(log n) | tree≠NULL, compare≠NULL |
| `avlDelete` | `int avlDelete(Tree *, TreeDataType)` | 0 (NYI) | — | — |

**Also usable (inherited from BinaryTree):** `inOrder`, `preOrder`, `postOrder`, `levelOrder`, `printTree`, `getHeight`, `countNodes`, `treeToExtendedString`, `isFullTree`, etc.

---

## 6. Rotations — Two Defining Cases

*T1–T4 are subtrees of **equal height h**. BF values are concrete because heights are assigned. Arrows flow left-to-right for readability.*

### 6.1 LR Case → LL → Balanced (BF(y)=+2, BF(x)=-1, z.BF=0)

```
  LR:  y(+2)        →        LL:  y(+2)       →     Balanced:  z(0)
      /    \                     /    \                       /      \
   x(-1)  T4                  z(+1)  T4                   x(0)      y(0)
   /   \         leftRotate   /   \        rightRotate   /   \     /   \
 T1    z(0)      ──→ (x)    x(0)  T3       ──→ (y)    T1     T2  T3   T4
      /   \                 /   \
    T2    T3              T1    T2

  Step 1: leftRotate(x) converts LR → LL  (now BF(y)=+2, BF(z)=+1)
  Step 2: rightRotate(y) converts LL → balanced (all BF=0)
```

### 6.2 RL Case → RR → Balanced (BF(x)=-2, BF(y)=+1, z.BF=0)

```
  RL:  x(-2)        →        RR:  x(-2)       →     Balanced:  z(0)
      /    \                     /    \                       /      \
    T1    y(+1)                T1    z(-1)                 x(0)      y(0)
         /   \     rightRotate      /   \    leftRotate   /   \     /   \
       z(0)  T4    ──→ (y)        T2   y(0)  ──→ (x)   T1    T2  T3   T4
       /   \                           /   \
     T2   T3                         T3    T4

  Step 1: rightRotate(y) converts RL → RR  (now BF(x)=-2, BF(z)=-1)
  Step 2: leftRotate(x) converts RR → balanced (all BF=0)
```

### 6.3 Why Only Two Cases?

```
  LL = LR with the first step already done (i.e., LR already in LL form).
  RR = RL with the first step already done (i.e., RL already in RR form).
  
  So LL and RR are not independent cases — they are INTERMEDIATE STATES
  within the double-rotation cases. Once you understand LR and RL,
  you understand all four.
```

### 6.4 Rotation Summary Table

| Imbalance | Child BF | Case | Path to Balanced |
|-----------|----------|:---:|------|
| BF=+2 (left heavy) | BF≥0 | **LL** | rightRotate(y) → done |
| BF=+2 (left heavy) | BF<0 | **LR** | leftRotate(x) → **LL** → rightRotate(y) → done |
| BF=-2 (right heavy) | BF≤0 | **RR** | leftRotate(x) → done |
| BF=-2 (right heavy) | BF>0 | **RL** | rightRotate(y) → **RR** → leftRotate(x) → done |

---

## 7. Complexity Comparison

| Operation | BST (avg) | BST (worst) | AVL | Red-Black |
|-----------|:---:|:---:|:---:|:---:|
| Insert | O(log n) | O(n) | **O(log n)** | O(log n) |
| Search | O(log n) | O(n) | **O(log n)** | O(log n) |
| Delete | O(log n) | O(n) | O(log n) | O(log n) |
| Max height | log₂ n | n | **1.44 log₂ n** | 2 log₂ n |
| Rotations/insert | 0 | 0 | ≤ 2 | ≤ 2 |
| Typical use | Random data | — | Search-heavy | **Insert-heavy** |

---

## 8. Usage Example

```c
#include "AVL.h"
#include "BinaryTree.h"

static int intCmp(TreeDataType a, TreeDataType b) {
    int ia, ib;
    memcpy(&ia, &a, sizeof(int));
    memcpy(&ib, &b, sizeof(int));
    return ia - ib;
}

int main() {
    Tree *avl = createTree();
    avl->compare = intCmp;          // MUST be set

    avlInsert(avl, 50);
    avlInsert(avl, 30);
    avlInsert(avl, 70);
    // Tree stays balanced:    30
    //                        /  \
    //                      50    70  (after rotation)

    TreeNodePtr found = avlSearch(avl, 30);
    inOrder(avl->root, printTreeNode, NULL);  // → 30 50 70

    destroyTree(avl);
    return 0;
}
```

---

## 9. Invariants & Edge Cases

| Condition | Handling |
|-----------|----------|
| Empty tree (root=NULL) | Insert creates root directly |
| Single node | BF=0, no rotation possible |
| Duplicate key | Returns 0, no insertion, no allocation |
| Left-skewed after insert | `root->tag` becomes +2 → LL or LR rotation |
| Right-skewed after insert | `root->tag` becomes -2 → RR or RL rotation |
| Rotation restores height | `*grew=0` stops propagation to ancestors |
| `tree->compare` not set | `assert` fires in debug, silent failure in release |
