# Hash Table Library — Overview

> **Files:** `Lib/Hash/Hash.h/c` (common), `OAHash.h/c`, `ChainHash.h/c`, `BSTHash.h/c`  
> **Depends on:** nothing (standalone)  
> **Generic type:** `void*` — stores pointers to caller-owned keys and values

---

## 0. Architecture

```mermaid
graph TD
    subgraph Hash_Common["Hash.h / Hash.c — Common Layer"]
        types["HashFunc, KeyCompare, ProbeFunc"]
        pair["HashPair {key, value}"]
        hf["hashInt / hashString / hashPointer"]
        cmp["hashCompareInt / String / Pointer"]
        probe["linearProbe / quadraticProbe / doubleHashProbe"]
    end

    subgraph OA["OAHash — Open Addressing"]
        oa_t["OATable"]
        oa_api["oaCreate / oaInsert / oaSearch / oaDelete / ..."]
    end

    subgraph Chain["ChainHash — Separate Chaining"]
        ch_t["ChainTable"]
        ch_api["chainCreate / chainInsert / chainSearch / chainDelete / ..."]
    end

    subgraph BSTHash["BSTHash — BST Chaining"]
        bh_t["BSTHashTable"]
        bh_api["bstHashCreate / bstHashInsert / bstHashSearch / ..."]
    end

    OA --> Hash_Common
    Chain --> Hash_Common
    BSTHash --> Hash_Common
```

The Hash library follows the same layered architecture as the Tree library: a common base (`Hash.h/c`) provides shared types and utility functions; three strategy-specific modules each have their own struct and API, mirroring how `BST.h/c`, `AVL.h/c`, and `RB.h/c` all build on `BinaryTree.h/c`.

---

## 1. Three Strategies

| Strategy | Module | Struct | Best For |
|----------|--------|--------|----------|
| Open Addressing | `OAHash` | `OATable` | Cache-friendly, low memory overhead, search-heavy workloads |
| Separate Chaining | `ChainHash` | `ChainTable` | High load factors, frequent insert/delete, unknown data size |
| BST Chaining | `BSTHash` | `BSTHashTable` | Worst-case collision guarantees, adversarial key patterns |

### When to Use Which

| Condition | Recommendation |
|-----------|---------------|
| Random keys, low load factor | Open Addressing (fastest) |
| High load factor or variable size | Separate Chaining |
| Untrusted key source (hash-flooding risk) | BST Chaining |
| Sequential integer keys | Open Addressing (modular hash works well) |
| String keys with high collision | BST Chaining |

---

## 2. Common Layer API

All three strategy modules include `Hash.h` and build on these types:

| Type | Purpose |
|------|---------|
| `HashFunc` | `unsigned int (*)(const void *key)` |
| `KeyCompare` | `int (*)(const void *a, const void *b)` — returns 0 if equal |
| `ProbeFunc` | `int (*)(int hash, int step, int size)` — open addressing only |
| `HashPair` | `{const void *key; void *value;}` |

### Built-in Hash Functions

| Function | Algorithm | Use Case |
|----------|-----------|----------|
| `hashInt` | `*(const int*)key` | Integer keys |
| `hashString` | djb2 (Bernstein) | String keys |
| `hashPointer` | `(uintptr_t)key` | Pointer identity |

### Built-in Key Comparisons

| Function | Algorithm |
|----------|-----------|
| `hashCompareInt` | `*(int*)a - *(int*)b` |
| `hashCompareString` | `strcmp(a, b)` |
| `hashComparePointer` | Pointer ordering |

### Built-in Probe Functions

| Function | Formula | Property |
|----------|---------|----------|
| `linearProbe` | `(h + step) mod N` | Simple, primary clustering |
| `quadraticProbe` | `(h + step²) mod N` | No primary clustering |
| `doubleHashProbe` | `(h + step·hash2) mod N` | Best distribution |

### Prime Utility

| Function | Purpose |
|----------|---------|
| `hashNextPrime(n)` | Returns smallest prime >= n (min 7), used for table sizing |

---

## 3. Cross-Strategy Complexity

| Operation | Open Addressing | Separate Chaining | BST Chaining |
|-----------|:---:|:---:|:---:|
| Insert (avg) | O(1) | O(1) | O(log L) |
| Search (avg) | O(1) | O(L) | O(log L) |
| Delete (avg) | O(1) + tombstone | O(L) | O(log L) |
| Space | Compact (1 array) | N extra pointers | 2N extra pointers |
| Cache friendly | Yes | No | No |

**L** = average chain length per bucket

---

## 4. Relationship with Tree Library

```
BinaryTree.h/c  →  TreeNode, Tree, traversals, construction
BST.h/c         →  bstInsert / bstSearch / bstDelete   (Tree-based)
AVL.h/c         →  avlInsert / avlSearch                (Tree-based)
RB.h/c          →  rbInsert / rbSearch                  (Tree-based)

Hash.h/c        →  HashFunc, KeyCompare, hashInt, ...
OAHash.h/c      →  oaCreate / oaInsert / oaSearch       (Hash-based)
ChainHash.h/c   →  chainCreate / chainInsert / chainSearch (Hash-based)
BSTHash.h/c     →  bstHashCreate / bstHashInsert / bstHashSearch (Hash-based)
```

Tree structures keep keys sorted and support range queries; hash tables offer O(1) average lookup but no ordering. Choose based on workload.

---

## 5. Usage Example

```c
#include "Hash/OAHash.h"

int main(void) {
    /* Create an open-addressing table for integer keys */
    OATable *t = oaCreate(16, hashInt, hashCompareInt, quadraticProbe);

    int k1 = 10, k2 = 20, k3 = 30;
    oaInsert(t, &k1, &k1);
    oaInsert(t, &k2, &k2);

    int *val = (int*)oaSearch(t, &k2);  // → 20
    int found = oaContains(t, &k3);     // → 0

    oaPrintStats(t);
    oaDestroy(t);
    return 0;
}
```

See `OAHash.md`, `ChainHash.md`, and `BSTHash.md` for strategy-specific details.
