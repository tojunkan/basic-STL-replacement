# B-Tree — Multi-Way Balanced Search Tree

> **File:** `Lib/Tree/BTree.h` / `Lib/Tree/BTree.c`  
> **Depends on:** `BinaryTree.h` (for TreeDataType, TreeDataCompare only)  
> **Key insight:** each node stores multiple keys in sorted order, optimized for block-based storage (disk pages)

---

## 0. Mind Map

```mermaid
mindmap
  root[B-Tree]
    Structure
      Order m -> max m-1 keys
      keys sorted within node
      children -> m pointers
      All leaves same depth
    Insert Pre-Split
      Search to leaf
      Split full nodes on descent
      Insert into leaf
    Search
      Binary search in node
      Recurse to child
    Properties
      Root 1 to m-1 keys
      Non-root >= ceil m/2 -1
      Height O of log_m n
    Use Case
      Databases, File Systems
      Minimizes disk I/O
      nodeAccesses counter
```

---

## 1. Data Structure

```mermaid
classDiagram
    class BTreeNode {
        +TreeDataType keys[MAX_KEYS]
        +BTreeNode* children[B_TREE_ORDER]
        +int n
        +int isLeaf
        ---
        MAX_KEYS = B_TREE_ORDER - 1
        keys[] always sorted
        children[i] is left of keys[i]
    }
    
    class BTree {
        +BTreeNode* root
        +int count
        +int order
        +TreeDataCompare compare
        +int nodeAccesses
        ---
        nodeAccesses = proxy for disk I/O
    }
    
    class BTree_API {
        +btreeCreate(order, cmp) BTree*
        +btreeDestroy(tree) void
        +btreeInsert(tree, val) int
        +btreeSearch(tree, val) int
        +btreeTraverse(root, func, ctx) void
        +btreeGetHeight(root) int
        +btreePrint(tree) void
        +btreeResetCounter(tree) void
    }
    
    BTree *-- BTreeNode
    BTree_API --> BTree
```

---

## 2. Insertion — Pre-Split Strategy

```mermaid
flowchart TD
    A([btreeInsert tree val]) --> B{root == NULL?}
    B -->|yes| C[Create root<br/>put val in root<br/>return 1]
    
    B -->|no| D{root->n == MAX_KEYS?}
    D -->|yes| E[Create new root<br/>split old root as child]
    D -->|no| F[btreeInsertNonFull root val]
    
    E --> F
    F --> G{Duplicates?}
    G -->|found| Z[return 0]
    G -->|not found| H[Find insertion index i]
    
    H --> I{isLeaf?}
    I -->|yes| J[Shift keys<br/>insert val at i<br/>return 1]
    
    I -->|no| K{child[i]->n == MAX_KEYS?}
    K -->|yes| L[splitChild parent i<br/>promote median key]
    K -->|no| M[Recurse to child[i]]
    
    L --> N{val goes to left or right?}
    N --> M
    
    style E fill:#fff9c4
    style L fill:#c8e6c9
```

---

## 3. Split Operation

```
  Full node with MAX_KEYS=4 (default order=5):
  
  Before:  [K0 K1 K2 K3]              (n=4, full)
  
  After split at mid=2:
           Left:  [K0 K1]             (n=2, stays in place)
           Promoted: K2               (goes to parent)
           Right: [K3]                (n=1, new sibling)
  
  If this was the root: create new root with [K2], children = [Left, Right]
  Tree height increases by 1.
```

---

## 4. API Reference

| Function | Signature | Return | Complexity |
|----------|-----------|--------|:---:|
| `btreeCreate` | `BTree* btreeCreate(int order, TreeDataCompare)` | tree or NULL | O(1) |
| `btreeDestroy` | `void btreeDestroy(BTree *)` | — | O(n) |
| `btreeInsert` | `int btreeInsert(BTree *, TreeDataType)` | 1/0 | **O(log_m n)** |
| `btreeSearch` | `int btreeSearch(BTree *, TreeDataType)` | 1/0 | **O(log_m n)** |
| `btreeTraverse` | `void btreeTraverse(BTreeNode *, func, ctx)` | — | O(n) |
| `btreeGetHeight` | `int btreeGetHeight(BTreeNode *)` | h | O(log_m n) |
| `btreePrint` | `void btreePrint(BTree *)` | — | O(n) |
| `btreeResetCounter` | `void btreeResetCounter(BTree *)` | — | O(1) |

---

## 5. B-Tree vs BST — Node Access Comparison

```
  For N = 1,000,000 keys:
  
                 BST (h ≈ 20)         B-Tree order=5 (h ≈ 9)     B-Tree order=100 (h ≈ 3)
  
  Insert I/O:    20 node reads         9 node reads               3 node reads
  Search I/O:    20 node reads         9 node reads               3 node reads
  
  Each "node read" ≈ one disk page access.
  Higher order → fewer accesses → better for disk-based storage.
```

---

## 6. Usage Example

```c
#include "BTree.h"

static int intCmp(TreeDataType a, TreeDataType b) {
    int ia, ib;
    memcpy(&ia, &a, sizeof(int)); memcpy(&ib, &b, sizeof(int));
    return ia - ib;
}

static void printKey(TreeDataType key, void *ctx) {
    (void)ctx;
    printf("%d ", key);
}

int main() {
    BTree *bt = btreeCreate(5, intCmp);  // Order 5, max 4 keys/node
    
    for (int i = 1; i <= 20; i++)
        btreeInsert(bt, i);
    
    // Print level by level
    btreePrint(bt);
    
    // Inorder traversal (sorted output)
    btreeTraverse(bt->root, printKey, NULL);
    
    // Check disk access proxy
    btreeResetCounter(bt);
    btreeSearch(bt, 15);
    printf("Node accesses for search: %d\n", bt->nodeAccesses);
    
    btreeDestroy(bt);
    return 0;
}
```

---

## 7. Complexity

| Operation | Time | I/O (proxy) |
|-----------|:---:|:---:|
| Insert | O(m log_m n) | O(log_m n) node accesses |
| Search | O(log₂ m · log_m n) | O(log_m n) node accesses |
| Split | O(m) | O(1) extra write |
| Traverse | O(n) | O(n/m) node reads |

---

## 8. Edge Cases

| Condition | Handling |
|-----------|----------|
| Empty tree | Insert creates root directly |
| Duplicate key | Returns 0, no insertion |
| Root full | Create new root, split old root → tree grows |
| Non-root full | Split during descent → parent guaranteed room |
| Minimum order | Enforced: order >= 3 |
| `tree->compare` not set | assert fires in debug |
