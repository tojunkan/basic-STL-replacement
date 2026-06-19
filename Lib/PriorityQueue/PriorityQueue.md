# PriorityQueue — STL-aligned Binary Heap

> **File:** `Lib/PriorityQueue/PriorityQueue.h` / `.c`  
> **Generic type:** macro `ELEMENT_TYPE` (default `int`)  
> **Key insight:** max-heap by default (cmp(a,b) returns a-b); min-heap via cmp(b-a)

---

## 0. Data Structure

```mermaid
classDiagram
    class PriorityQueue {
        +ELEMENT_TYPE* data
        +int size
        +int capacity
        +int (*compare)(ELEMENT_TYPE, ELEMENT_TYPE)
    }
```

---

## 1. API Reference

| Function | STL Equivalent |
|----------|:---:|
| `pq_create(cmp)` | constructor with comparator |
| `pq_destroy(pq)` | `~priority_queue()` |
| `pq_top(pq)` | `top()` |
| `pq_size(pq)` | `size()` |
| `pq_empty(pq)` | `empty()` |
| `pq_push(pq, val)` | `push()` |
| `pq_pop(pq)` | `pop()` |
| `pq_swap(a, b)` | `swap()` |

---

## 2. Heap Operations

| Operation | Time |
|-----------|:---:|
| push | O(log n) |
| pop | O(log n) |
| top | O(1) |

---

## 3. Usage Example

```c
#define ELEMENT_TYPE int
#include "PriorityQueue.h"

static int max_cmp(int a, int b) { return a - b; }

int main(void) {
    PriorityQueue *pq = pq_create(max_cmp);
    pq_push(pq, 42); pq_push(pq, 13); pq_push(pq, 99);
    while (!pq_empty(pq)) { printf("%d ", pq_top(pq)); pq_pop(pq); }
    // → 99 42 13 (descending)
    pq_destroy(pq);
    return 0;
}
```

---

## 4. Edge Cases

| Condition | Handling |
|-----------|----------|
| `pq_top` on empty | `assert` fires |
| `pq_pop` on empty | `assert` fires |
| Comparator=NULL | `assert` fires |
| realloc failure | `fprintf(stderr)`, push fails silently |
