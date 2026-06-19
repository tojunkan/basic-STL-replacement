# Vector — STL-aligned Dynamic Array

> **File:** `Lib/Vector/Vector.h` / `Lib/Vector/Vector.c`  
> **Generic type:** macro `ELEMENT_TYPE` (default `int`)  
> **Key insight:** contiguous heap array with amortized O(1) push_back

---

## 0. Data Structure

```mermaid
classDiagram
    class Vector {
        +ELEMENT_TYPE* data
        +int size
        +int capacity
    }
```

---

## 1. API Reference

| Category | Function | STL Equivalent |
|----------|----------|:---:|
| Create | `vector_create()` | `vector()` |
| Create | `vector_create_n(count, val)` | `vector(count, val)` |
| Create | `vector_copy(other)` | copy ctor |
| Destroy | `vector_destroy(v)` | `~vector()` |
| Access | `vector_at(v, i)` | `at(pos)` |
| Access | `vector_front(v)` / `vector_back(v)` | `front()` / `back()` |
| Access | `vector_data(v)` | `data()` |
| Capacity | `vector_size(v)` / `vector_capacity(v)` | `size()` / `capacity()` |
| Capacity | `vector_empty(v)` | `empty()` |
| Capacity | `vector_reserve(v, n)` / `vector_shrink_to_fit` | `reserve()` / `shrink_to_fit` |
| Modifiers | `vector_push_back(v, val)` | `push_back()` |
| Modifiers | `vector_pop_back(v)` | `pop_back()` |
| Modifiers | `vector_insert(v, pos, val)` | `insert()` |
| Modifiers | `vector_erase(v, pos)` | `erase()` |
| Modifiers | `vector_clear(v)` | `clear()` |
| Modifiers | `vector_resize(v, count, val)` | `resize()` |
| Modifiers | `vector_assign_n(v, count, val)` | `assign()` |
| Modifiers | `vector_swap(a, b)` | `swap()` |
| Algorithms | `vector_sort(v, cmp)` | `std::sort` |
| Algorithms | `vector_find(v, val, cmp)` | `std::find` |
| Algorithms | `vector_binary_search(v, val, cmp)` | `std::binary_search` |
| Compare | `vector_equals(a, b, cmp)` | `operator==` |

---

## 2. Complexity

| Operation | Time |
|-----------|:---:|
| push_back | O(1) amortized |
| insert/erase | O(n) |
| at/front/back | O(1) |
| sort | O(n log n) |
| find | O(n) |
| binary_search | O(log n) |

---

## 3. Usage Example

```c
#define ELEMENT_TYPE int
#include "Vector.h"

static int cmp(int a, int b) { return a - b; }

int main(void) {
    Vector *v = vector_create();
    vector_push_back(v, 42);
    vector_push_back(v, 13);
    vector_push_back(v, 7);
    vector_sort(v, cmp);
    for (int i = 0; i < vector_size(v); i++)
        printf("%d ", vector_at(v, i));  // → 7 13 42
    vector_destroy(v);
    return 0;
}
```

---

## 4. Edge Cases

| Condition | Handling |
|-----------|----------|
| Empty vector | size=0, front/back assert-fail |
| insert at pos > size | Clamped to end |
| erase out of bounds | No-op |
| realloc failure | `fprintf(stderr)`, vector unchanged |
| shrink_to_fit on empty | Frees data array |
| `vector_destroy(NULL)` | No-op |
