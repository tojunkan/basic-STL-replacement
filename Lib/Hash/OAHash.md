# OAHash — Open Addressing Hash Table

> **File:** `Lib/Hash/OAHash.h` / `Lib/Hash/OAHash.c`  
> **Depends on:** `Hash.h` (HashFunc, KeyCompare, ProbeFunc, HashPair)  
> **Key insight:** flat array storage with probe-based collision resolution; cache-friendly

---

## 0. Mind Map

```mermaid
mindmap
  root[Open Addressing Hash]
    Structure
      OATable
      OAEntry -> pair + status
      OAEntryStatus -> EMPTY / OCCUPIED / DELETED
    Probe Strategies
      Linear Probe -> h+step mod N
      Quadratic Probe -> h+step² mod N
      Double Hash -> h+step·hash2 mod N
    Operations
      oaInsert
      oaSearch
      oaDelete -> tombstone
      oaContains
    Lifecycle
      oaCreate
      oaDestroy
      oaClear
    Statistics
      totalProbes
      ASL
      loadFactor -> triggers rehash at 0.75
    Properties
      Cache-friendly -> contiguous array
      Low memory -> no pointers
      Load limit -> 0.75 recommended
```

---

## 1. Data Structure

```mermaid
classDiagram
    class OAEntryStatus {
        OA_EMPTY = 0
        OA_OCCUPIED = 1
        OA_DELETED = 2
    }

    class OAEntry {
        +HashPair pair
        +OAEntryStatus status
    }

    class OATable {
        +OAEntry* entries
        +int capacity
        +int size
        +HashFunc hashFunc
        +KeyCompare keyCompare
        +ProbeFunc probeFunc
        +float loadFactorThreshold
        +long totalProbes
        +int rehashCount
    }

    OATable *-- OAEntry
    OAEntry *-- OAEntryStatus
```

---

## 2. Insertion Algorithm

```mermaid
flowchart TD
    A(["oaInsert(t, key, value)"]) --> B{"load factor<br/> over threshold?"}
    B -->|yes| C["rehash(capacity * 2)"]
    B -->|no| D["hash = hashFunc(key) mod capacity"]
    C --> D
    D --> E["findEmptyOrDeleted slot<br/>via probeFunc chain"]
    E --> F{"found?"}
    F -->|"duplicate key"| Z["return 0"]
    F -->|"empty slot"| G["write pair, status=OCCUPIED<br/>size++, totalProbes += probes"]
    F -->|"deleted slot"| G
    G --> I(["return 1"])

    style C fill:#fff9c4
    style G fill:#c8e6c9
```

---

## 3. Performance Data

*Benchmark: N=20,000 random insertions, 50,000 random searches. Hash_Benchmark.c*

| Probe Strategy | Insert Time (s) | Final Capacity | Load Factor | Rehashes |
|----------------|:---:|:---:|:---:|:---:|
| Linear | 0.002 | 21,911 | 0.685 | 9 |
| Quadratic | 0.003 | 21,911 | 0.685 | 9 |
| Double Hash | 0.003 | 21,911 | 0.685 | 9 |

| Metric | Value |
|--------|-------|
| Search time (50k queries) | 0.002s |
| Avg probes per search | 1.00 |
| Hit rate | ~46% (random queries) |

---

## 4. Function Dependency

```mermaid
graph TD
    subgraph Public
        insert[oaInsert]
        search[oaSearch]
        delete[oaDelete]
        contains[oaContains]
        destroy[oaDestroy]
        clear[oaClear]
    end

    subgraph Internal[Internal static]
        findSlot[findSlot]
        findEmpty[findEmptyForInsert]
        rehash[rehash]
    end

    subgraph Hash_Common[Hash.h common]
        hf[hashInt / hashString]
        probe[linearProbe / quadraticProbe / doubleHashProbe]
        prime[hashNextPrime]
    end

    insert --> findEmpty
    insert --> rehash
    search --> findSlot
    delete --> findSlot
    findSlot --> probe
    findEmpty --> probe
    rehash --> findEmpty
    rehash --> prime
```

---

## 5. API Reference

| Function | Signature | Return | Complexity | Precondition |
|----------|-----------|--------|:---:|------|
| `oaCreate` | `OATable* oaCreate(int cap, HashFunc, KeyCompare, ProbeFunc)` | Table or NULL | O(cap) | All 3 fn ptrs != NULL |
| `oaDestroy` | `void oaDestroy(OATable*)` | — | O(cap) | — |
| `oaClear` | `void oaClear(OATable*)` | — | O(cap) | — |
| `oaInsert` | `int oaInsert(OATable*, const void* key, void* value)` | 1/0 | O(1) avg | t≠NULL, key≠NULL |
| `oaSearch` | `void* oaSearch(const OATable*, const void* key)` | value/NULL | O(1) avg | t≠NULL, key≠NULL |
| `oaDelete` | `int oaDelete(OATable*, const void* key)` | 1/0 | O(1) avg | t≠NULL, key≠NULL |
| `oaContains` | `int oaContains(const OATable*, const void* key)` | 1/0 | O(1) avg | t≠NULL, key≠NULL |
| `oaSize` | `int oaSize(const OATable*)` | count | O(1) | — |
| `oaCapacity` | `int oaCapacity(const OATable*)` | capacity | O(1) | — |
| `oaLoadFactor` | `double oaLoadFactor(const OATable*)` | ratio | O(1) | — |
| `oaPrintStats` | `void oaPrintStats(const OATable*)` | — | O(1) | — |
| `oaPrintTable` | `void oaPrintTable(const OATable*)` | — | O(cap) | — |

---

## 6. Probe Visualization

```
  Capacity=7, hash(x) = x mod 7, linear probing

  Insert 10: hash=3 → slot[3]=EMPTY → write          [ _ _ _ 10 _ _ _ ]
  Insert 17: hash=3 → slot[3]=OCCUPIED → probe [4]   [ _ _ _ 10 17 _ _ ]
  Insert 24: hash=3 → slot[3,4]=OCCUPIED → probe [5] [ _ _ _ 10 17 24 _ ]

  Delete 17: find 17 at [4] → status=DELETED
  Search 24: hash=3 → [3]=10≠24 → [4]=DEL(continue) → [5]=24 ✓  (3 probes)

  Tombstones keep the probe chain intact while allowing slot reuse.
```

---

## 7. Complexity Comparison

| | Open Addressing | Separate Chaining | BST Chaining |
|---|:---:|:---:|:---:|
| Insert (avg) | O(1) | O(1) | O(log L) |
| Search (avg) | O(1) | O(L) | O(log L) |
| Delete | tombstone O(1) | O(L) physical | O(log L) |
| Memory | 1 array | N extra ptrs | 2N extra ptrs |
| Cache | Excellent | Poor | Poor |
| Load limit | < 0.75 | No hard limit | < 0.75 |
| Clustering | Possible (linear) | None | None |

---

## 8. Usage Example

```c
#include "Hash.h"
#include "OAHash.h"

int main(void) {
    OATable *t = oaCreate(16, hashInt, hashCompareInt, quadraticProbe);

    int keys[] = {10, 20, 30, 40, 50};
    for (int i = 0; i < 5; i++)
        oaInsert(t, &keys[i], &keys[i]);

    int *val = (int*)oaSearch(t, &keys[2]);
    printf("Search 30 → %s\n", val ? "found" : "not found");

    oaDelete(t, &keys[0]);
    oaPrintStats(t);
    oaDestroy(t);
    return 0;
}
```

---

## 9. Edge Cases

| Condition | Handling |
|-----------|----------|
| `oaCreate` with NULL function pointers | `assert` fires in debug |
| Insert NULL key | `assert` fires |
| Insert duplicate key | Returns 0, value not overwritten |
| Search absent key | Returns NULL |
| Delete absent key | Returns 0 |
| Table full (no empty slots) | Triggers rehash; if rehash fails, returns 0 |
| Rehash malloc failure | `fprintf(stderr)`, returns 0, table unchanged |
| Load factor over threshold | Automatic rehash triggered before insert |
| Tombstone accumulation | Rehash rebuilds cleanly, clearing tombstones |
| `oaDestroy(NULL)` | Returns immediately (no-op) |
