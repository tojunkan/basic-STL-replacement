# ChainHash — Separate Chaining Hash Table

> **File:** `Lib/Hash/ChainHash.h` / `Lib/Hash/ChainHash.c`  
> **Depends on:** `Hash.h` (HashFunc, KeyCompare, HashPair)  
> **Key insight:** each bucket is a linked list with a dummy head; handles high load factors gracefully

---

## 0. Mind Map

```mermaid
mindmap
  root[Separate Chaining Hash]
    Structure
      ChainTable
      ChainNode -> pair + next
      Dummy head pattern
    Operations
      chainInsert -> head-insertion O(1)
      chainSearch -> walk chain O(L)
      chainDelete -> physical removal
      chainContains
    Lifecycle
      chainCreate
      chainDestroy
      chainClear
    Properties
      No load factor limit
      Variable memory per entry
      No clustering
      Rehash at avg chain length over 1.0
```

---

## 1. Data Structure

```mermaid
classDiagram
    class ChainNode {
        +HashPair pair
        +ChainNode* next
        ---
        pair.key=NULL for dummy head
    }

    class ChainTable {
        +ChainNode** chainHeads
        +int capacity
        +int size
        +HashFunc hashFunc
        +KeyCompare keyCompare
        +float loadFactorThreshold
        +long totalProbes
        +int rehashCount
    }

    ChainTable *-- ChainNode
```

---

## 2. Insertion Algorithm

```mermaid
flowchart TD
    A(["chainInsert(t, key, value)"]) --> B["bucket = hashFunc(key) mod capacity"]
    B --> C["walk chain, check duplicate"]
    C --> D{"duplicate?"}
    D -->|yes| Z["return 0"]
    D -->|no| E["allocate new ChainNode<br/>head-insert after dummy"]
    E --> F{"avg chain length over 1.0?"}
    F -->|yes| G["rehash(capacity * 2)"]
    F -->|no| H(["return 1"])
    G --> H

    style E fill:#c8e6c9
    style G fill:#fff9c4
```

---

## 3. Performance Data

*Benchmark: N=20,000 random insertions, 50,000 random searches. Hash_Benchmark.c*

| Metric | Value |
|--------|-------|
| Insert time | 0.006s |
| Final capacity | 17,929 |
| Load factor | 0.837 |
| Rehashes | 9 |
| Search time (50k queries) | 0.002s |
| Avg probes per search | 0.73 |

---

## 4. Function Dependency

```mermaid
graph TD
    subgraph Public
        insert[chainInsert]
        search[chainSearch]
        delete[chainDelete]
        contains[chainContains]
        destroy[chainDestroy]
        clear[chainClear]
    end

    subgraph Internal[Internal static]
        cInsert[chainBucketInsert]
        cDelete[chainBucketDelete]
        cLen[chainBucketLength]
        cDestroy[chainBucketDestroy]
        nodeCreate[nodeCreate]
        rehash[rehash]
    end

    subgraph Hash_Common
        hf[hashInt / hashString]
        prime[hashNextPrime]
    end

    insert --> cInsert
    search --> cLen
    delete --> cDelete
    destroy --> cDestroy
    clear --> cDestroy
    cInsert --> nodeCreate
    rehash --> cInsert
    rehash --> cDestroy
    rehash --> prime
```

---

## 5. API Reference

| Function | Signature | Return | Complexity | Precondition |
|----------|-----------|--------|:---:|------|
| `chainCreate` | `ChainTable* chainCreate(int cap, HashFunc, KeyCompare)` | Table or NULL | O(cap) | Both fn ptrs != NULL |
| `chainDestroy` | `void chainDestroy(ChainTable*)` | — | O(cap + n) | — |
| `chainClear` | `void chainClear(ChainTable*)` | — | O(n) | — |
| `chainInsert` | `int chainInsert(ChainTable*, const void* key, void* value)` | 1/0 | O(1) avg | t≠NULL, key≠NULL |
| `chainSearch` | `void* chainSearch(const ChainTable*, const void* key)` | value/NULL | O(L) avg | t≠NULL, key≠NULL |
| `chainDelete` | `int chainDelete(ChainTable*, const void* key)` | 1/0 | O(L) avg | t≠NULL, key≠NULL |
| `chainContains` | `int chainContains(const ChainTable*, const void* key)` | 1/0 | O(L) avg | t≠NULL, key≠NULL |
| `chainSize` | `int chainSize(const ChainTable*)` | count | O(1) | — |
| `chainCapacity` | `int chainCapacity(const ChainTable*)` | capacity | O(1) | — |
| `chainLoadFactor` | `double chainLoadFactor(const ChainTable*)` | ratio | O(1) | — |
| `chainPrintStats` | `void chainPrintStats(const ChainTable*)` | — | O(1) | — |
| `chainPrintTable` | `void chainPrintTable(const ChainTable*)` | — | O(cap + n) | — |

---

## 6. Chain Visualization

```
  Capacity=3, hash(x) = x mod 3, separate chaining

  Insert 3: bucket=0, chain=[3]                Bucket 0: dummy → 3
  Insert 6: bucket=0, chain=[6 → 3]            Bucket 0: dummy → 6 → 3
  Insert 9: bucket=0, chain=[9 → 6 → 3]        Bucket 0: dummy → 9 → 6 → 3

  Search 6: bucket=0, walk: 9≠6, 6=6 ✓          (2 probes)
  Delete 6: bucket=0, unlink node               Bucket 0: dummy → 9 → 3

  The dummy head simplifies deletion: prev always points to a real node,
  so there is no special case for deleting the first element.
```

---

## 7. Complexity Comparison

| | Separate Chaining | Open Addressing | BST Chaining |
|---|:---:|:---:|:---:|
| Insert | O(1) head-insert | O(1) probe | O(log L) |
| Search | O(L) chain walk | O(1) probe | O(log L) |
| Delete | O(L) then O(1) unlink | O(1) tombstone | O(log L) |
| Memory overhead | 1 ptr per entry | 0 | 2 ptrs per entry |
| Load tolerance | Excellent (>1.0 ok) | < 0.75 | < 0.75 |
| Cache | Poor (linked) | Excellent | Poor |

---

## 8. Usage Example

```c
#include "Hash.h"
#include "ChainHash.h"

int main(void) {
    ChainTable *t = chainCreate(32, hashString, hashCompareString);

    chainInsert(t, "alice",   (void*)"Engineering");
    chainInsert(t, "bob",     (void*)"Design");
    chainInsert(t, "charlie", (void*)"Engineering");

    char *dept = (char*)chainSearch(t, "bob");
    printf("bob → %s\n", dept);  // → "Design"

    chainDelete(t, "alice");
    chainPrintStats(t);
    chainDestroy(t);
    return 0;
}
```

---

## 9. Edge Cases

| Condition | Handling |
|-----------|----------|
| `chainCreate` with NULL function pointers | `assert` fires |
| Insert NULL key | `assert` fires |
| Insert duplicate key | Returns 0 |
| Search absent key | Returns NULL |
| Delete absent key | Returns 0 |
| Empty bucket (dummy head only) | Search returns NULL, delete returns 0 |
| Rehash malloc failure | `fprintf(stderr)`, returns 0, table unchanged |
| `chainDestroy(NULL)` | Returns immediately |
| `chainClear` | Frees real nodes, keeps dummy heads intact |
| Very long chain (all keys collide) | Degrades to O(n); use BSTHash for worst-case |
