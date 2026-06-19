# BSTHash — BST-Based Chaining Hash Table

> **File:** `Lib/Hash/BSTHash.h` / `Lib/Hash/BSTHash.c`  
> **Depends on:** `Hash.h` (HashFunc, KeyCompare, HashPair)  
> **Key insight:** each bucket is a BST; worst-case search degrades to O(log L) instead of O(L)

---

## 0. Mind Map

```mermaid
mindmap
  root[BST-based Chaining Hash]
    Structure
      BSTHashTable
      BSTHashNode -> pair + left + right
    Operations
      bstHashInsert -> recursive BST insert
      bstHashSearch -> BST walk O(log L)
      bstHashDelete -> 3 cases + successor
      bstHashContains
    Lifecycle
      bstHashCreate
      bstHashDestroy -> post-order free
      bstHashClear
    Properties
      Worst-case O(log L) per bucket
      2N extra pointers
      Self-balancing not needed
      Adversarial-key resistant
```

---

## 1. Data Structure

```mermaid
classDiagram
    class BSTHashNode {
        +HashPair pair
        +BSTHashNode* left
        +BSTHashNode* right
    }

    class BSTHashTable {
        +BSTHashNode** bstRoots
        +int capacity
        +int size
        +HashFunc hashFunc
        +KeyCompare keyCompare
        +float loadFactorThreshold
        +long totalProbes
        +int rehashCount
    }

    BSTHashTable *-- BSTHashNode
```

---

## 2. Insertion Algorithm

```mermaid
flowchart TD
    A(["bstHashInsert(t, key, value)"]) --> B{"load factor<br/> over threshold?"}
    B -->|yes| C["rehash(capacity * 2)"]
    B -->|no| D["bucket = hashFunc(key) mod capacity"]
    C --> D
    D --> E["recursive BST insert"]
    E --> F{"result?"}
    F -->|"duplicate (0)"| Z["return 0"]
    F -->|"malloc fail (-1)"| Z
    F -->|"inserted (1)"| G["size++"]
    G --> H(["return 1"])

    style C fill:#fff9c4
    style G fill:#c8e6c9
```

---

## 3. Performance Data

*Benchmark: N=20,000 random insertions, 50,000 random searches. Hash_Benchmark.c*

| Metric | Value |
|--------|-------|
| Insert time | 0.004s |
| Final capacity | 35,863 |
| Load factor | 0.418 |
| Rehashes | 10 |
| Search time (50k queries) | 0.001s |
| Avg probes per search | 0.46 |

*BST chaining is the fastest at search due to lower probe counts per bucket.*

---

## 4. Function Dependency

```mermaid
graph TD
    subgraph Public
        insert[bstHashInsert]
        search[bstHashSearch]
        delete[bstHashDelete]
        contains[bstHashContains]
        destroy[bstHashDestroy]
        clear[bstHashClear]
    end

    subgraph Internal[Internal BST static]
        bInsert[bstInsert]
        bDelete[bstDelete]
        bFindMin[bstFindMin]
        bHeight[bstHeight]
        bDestroy[bstDestroy]
        nodeCreate[bstNodeCreate]
        rehash[rehash]
    end

    subgraph Hash_Common
        hf[hashInt / hashString]
        prime[hashNextPrime]
    end

    insert --> bInsert
    search --> bHeight
    delete --> bDelete
    bDelete --> bFindMin
    destroy --> bDestroy
    clear --> bDestroy
    bInsert --> nodeCreate
    rehash --> bInsert
    rehash --> prime
```

---

## 5. API Reference

| Function | Signature | Return | Complexity | Precondition |
|----------|-----------|--------|:---:|------|
| `bstHashCreate` | `BSTHashTable* bstHashCreate(int cap, HashFunc, KeyCompare)` | Table or NULL | O(cap) | Both fn ptrs != NULL |
| `bstHashDestroy` | `void bstHashDestroy(BSTHashTable*)` | — | O(n) | — |
| `bstHashClear` | `void bstHashClear(BSTHashTable*)` | — | O(n) | — |
| `bstHashInsert` | `int bstHashInsert(BSTHashTable*, const void* key, void* value)` | 1/0 | O(log L) avg | t≠NULL, key≠NULL |
| `bstHashSearch` | `void* bstHashSearch(const BSTHashTable*, const void* key)` | value/NULL | O(log L) avg | t≠NULL, key≠NULL |
| `bstHashDelete` | `int bstHashDelete(BSTHashTable*, const void* key)` | 1/0 | O(log L) avg | t≠NULL, key≠NULL |
| `bstHashContains` | `int bstHashContains(const BSTHashTable*, const void* key)` | 1/0 | O(log L) avg | t≠NULL, key≠NULL |
| `bstHashSize` | `int bstHashSize(const BSTHashTable*)` | count | O(1) | — |
| `bstHashCapacity` | `int bstHashCapacity(const BSTHashTable*)` | capacity | O(1) | — |
| `bstHashLoadFactor` | `double bstHashLoadFactor(const BSTHashTable*)` | ratio | O(1) | — |
| `bstHashPrintStats` | `void bstHashPrintStats(const BSTHashTable*)` | — | O(1) | — |
| `bstHashPrintTable` | `void bstHashPrintTable(const BSTHashTable*)` | — | O(cap) | — |

---

## 6. BST Delete — Three Cases

```
  Delete from a bucket BST (same BST delete algorithm as Lib/Tree/BST):

  Case 1 (Leaf):                Case 2 (One child):          Case 3 (Two children):
       parent                       parent                       target(50)
         |                            |                          /        \
      target(65)                  target(60)                 left(30)  right(70)
                                /                                         \
                             child(65)                              succ(60) ← inorder successor
                                                                        \
       free target              bypass: link parent                copy succ->data to target
                                directly to child                  delete succ (Case 1 or 2)
```

---

## 7. Complexity Comparison

| | BST Chaining | Separate Chaining | Open Addressing |
|---|:---:|:---:|:---:|
| Insert (avg) | O(log L) | O(1) | O(1) |
| Search (avg) | O(log L) | O(L) | O(1) |
| Delete (avg) | O(log L) | O(L) | O(1) tombstone |
| Worst-case insert | O(n) if degenerate BST | O(n) chain | O(n) probe |
| Worst-case search | O(log n) for balanced, O(n) degenerate | O(n) chain | O(n) probe |
| Memory overhead | 2 ptrs per entry | 1 ptr per entry | 0 |
| Adversarial resistance | Good (if keys arrive sorted → degenerate BST) | Poor | Poor |

*Note: BST chaining does NOT self-balance the bucket BSTs. For adversarial key sequences (e.g., sorted keys all hashing to the same bucket), the BST becomes degenerate. In practice, a good hash function distributes keys across buckets, making this unlikely.*

---

## 8. Usage Example

```c
#include "Hash.h"
#include "BSTHash.h"

int main(void) {
    BSTHashTable *t = bstHashCreate(16, hashInt, hashCompareInt);

    int keys[] = {50, 30, 70, 20, 40, 60, 80};
    for (int i = 0; i < 7; i++)
        bstHashInsert(t, &keys[i], &keys[i]);

    int *val = (int*)bstHashSearch(t, &keys[3]);  // → 20
    bstHashDelete(t, &keys[0]);                     // Remove 50

    bstHashPrintStats(t);
    bstHashDestroy(t);
    return 0;
}
```

---

## 9. Edge Cases

| Condition | Handling |
|-----------|----------|
| `bstHashCreate` with NULL function pointers | `assert` fires |
| Insert NULL key | `assert` fires |
| Insert duplicate key | Returns 0 |
| Search absent key | Returns NULL |
| Delete absent key | Returns 0 |
| Empty bucket (root=NULL) | Search returns NULL, delete returns 0 |
| Rehash malloc failure | `fprintf(stderr)`, returns 0, table unchanged |
| `bstHashDestroy(NULL)` | Returns immediately |
| BST becomes degenerate (all keys sorted) | Can reach O(n); rehash redistributes keys |
| Delete root of bucket BST (2 children) | Replaced with inorder successor |
