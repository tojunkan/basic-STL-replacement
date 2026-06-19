# B+ Tree — All Data in Leaves

> **File:** `Lib/Tree/BPlusTree.h` / `Lib/Tree/BPlusTree.c`  
> **Depends on:** `BinaryTree.h` (for TreeDataType, TreeDataCompare only)  
> **Key difference from B-Tree:** ALL data lives in leaf nodes; internal nodes only route.

---

## 0. Mind Map

```mermaid
mindmap
  root[B+ Tree]
    Structure
      Internal nodes :: routing keys only
      Leaf nodes :: all data + next pointer
      Leaves form linked list
      All leaves at same depth
    Insert
      Search to leaf
      Split leaf if full :: COPY key up
      Split internal nodes :: MOVE key up
    Range Query
      Find starting leaf :: O(log n)
      Walk leaf linked list :: O(k)
      Total :: O(log n + k)
    Use Case
      Database indexes :: MySQL InnoDB
      Range scans :: linked list enables sequential access
      File systems :: NTFS, HFS+
```

---

## 1. Data Structure

```mermaid
classDiagram
    class BPlusNode {
        +TreeDataType keys[BP_MAX_KEYS]
        +BPlusNode* children[B_TREE_ORDER]
        +int n
        +int isLeaf
        ---
        Leaf: children[0] = next leaf
        Internal: children[0..n] = subtrees
    }
    
    class BPlusTree {
        +BPlusNode* root
        +int count
        +int order
        +TreeDataCompare compare
        +int nodeAccesses
    }
    
    class BPlusTree_API {
        +bplusCreate(order, cmp)
        +bplusDestroy(tree)
        +bplusInsert(tree, val)
        +bplusSearch(tree, val)
        +bplusRangeQuery(tree, low, high, out, max) int
        +bplusPrint(tree)
    }
    
    BPlusTree *-- BPlusNode
    BPlusTree_API --> BPlusTree
```

---

## 2. B-Tree vs B+ Tree — Key Differences

```
  B-Tree:                      B+ Tree:
  
      [10   20]                   [10   20]          ← internal (routing only)
     /    |    \                 /    |    \
  [5]  [15]  [25]           [5|8]  [15|18] [22|25]  ← leaves (all data)
                                  ↓       ↓       ↓
                              linked list for range scans
  
  B-tree: data in ALL nodes           B+ tree: data ONLY in leaves
  B-tree: no leaf links               B+ tree: leaves linked for O(k) range query
  B-tree: keys move up on split       B+ tree: keys COPIED up on leaf split
```

---

## 3. Range Query — Leaf Linked List Walk

```mermaid
flowchart LR
    A["bplusRangeQuery<br/>tree, low=12, high=22"] --> B[Search to leaf<br/>containing 12]
    B --> C["Leaf: [5,8] → next"]
    C --> D["Leaf: [15,18] → next<br/>collect 15,18"]
    D --> E["Leaf: [22,25]<br/>collect 22, stop (exceeds high)"]
    
    style C fill:#e0e0e0
    style D fill:#c8e6c9
    style E fill:#fff9c4
```

---

## 4. API Reference

| Function | Signature | Return | Complexity |
|----------|-----------|--------|:---:|
| `bplusCreate` | `BPlusTree* bplusCreate(int order, TreeDataCompare)` | tree/NULL | O(1) |
| `bplusDestroy` | `void bplusDestroy(BPlusTree *)` | — | O(n) |
| `bplusInsert` | `int bplusInsert(BPlusTree *, TreeDataType)` | 1/0 | O(log_m n) |
| `bplusSearch` | `int bplusSearch(BPlusTree *, TreeDataType)` | 1/0 | O(log_m n) |
| `bplusRangeQuery` | `int bplusRangeQuery(tree, low, high, outArr, maxOut)` | count | **O(log_m n + k)** |
| `bplusTraverse` | `void bplusTraverse(BPlusNode *, func, ctx)` | — | O(n) |
| `bplusPrint` | `void bplusPrint(BPlusTree *)` | — | O(n) |

---

## 5. Usage Example

```c
#include "BPlusTree.h"

static int intCmp(TreeDataType a, TreeDataType b) {
    int ia, ib;
    memcpy(&ia, &a, sizeof(int)); memcpy(&ib, &b, sizeof(int));
    return ia - ib;
}

int main() {
    BPlusTree *bp = bplusCreate(5, intCmp);
    
    // Insert data
    int vals[] = {8, 5, 15, 18, 22, 25, 10};
    for (int i = 0; i < 7; i++) bplusInsert(bp, vals[i]);
    
    bplusPrint(bp);
    
    // Range query: keys in [10, 20]
    int results[10];
    int n = bplusRangeQuery(bp, 10, 20, results, 10);
    // results = [10, 15, 18], n = 3
    
    bplusDestroy(bp);
    return 0;
}
```

---

## 6. Complexity

| Operation | Time | I/O (proxy) |
|-----------|:---:|:---:|
| Insert | O(m log_m n) | O(log_m n) |
| Search | O(log_m n) | O(log_m n) |
| Range query | **O(log_m n + k)** | O(log_m n + k/m) |
| Traverse | O(n) | O(n/m) |
| Space | O(n) | — |

---

## 7. Edge Cases

| Condition | Handling |
|-----------|----------|
| Empty tree | Insert creates root leaf directly |
| Leaf split | Middle key COPIED to parent, stays in right leaf |
| Internal split | Middle key MOVED to parent (B-tree style) |
| Range query with no results | Returns 0 |
| Range query buffer full | Stops collecting, returns count |
| Duplicate key | Returns 0 |
