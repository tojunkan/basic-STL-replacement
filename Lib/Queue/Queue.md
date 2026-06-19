# Queue — Linked-List Generic FIFO Queue

> **File:** `Lib/Queue/Queue.h` / `Lib/Queue/Queue.c`  
> **Depends on:** nothing (standalone)  
> **Generic type:** `void*` — stores pointers to any data type

---

## 0. Data Structure

```mermaid
classDiagram
    class QueueNode {
        +void* data
        +QueueNode* next
    }
    
    class Queue {
        +QueueNode* front
        +QueueNode* rear
        +int size
    }
    
    class Queue_API {
        +createQueue() Queue*
        +enqueue(Queue*, void*) void
        +dequeue(Queue*) void*
        +isQueueEmpty(Queue*) int
        +freeQueue(Queue*) void
    }
    
    Queue *-- QueueNode : front
    Queue *-- QueueNode : rear
    Queue_API --> Queue
```

---

## 1. API Reference

| Function | Signature | Return | Notes |
|----------|-----------|--------|-------|
| `createQueue` | `Queue* createQueue(void)` | New queue or NULL | malloc failure → stderr + NULL |
| `enqueue` | `void enqueue(Queue *, void *)` | — | assert(q≠NULL); adds to rear |
| `dequeue` | `void* dequeue(Queue *)` | Data or NULL | NULL = empty queue; removes from front |
| `isQueueEmpty` | `int isQueueEmpty(const Queue *)` | 1=empty, 0=not | NULL queue counts as empty |
| `freeQueue` | `void freeQueue(Queue *)` | — | Frees nodes + Queue; does NOT free data |

---

## 2. Complexity

| Operation | Time | Space |
|-----------|:---:|:---:|
| enqueue | O(1) | O(1) per node |
| dequeue | O(1) | O(1) |
| isEmpty | O(1) | O(1) |

---

## 3. Usage Example

```c
#include "Queue.h"

int main() {
    Queue *q = createQueue();
    
    int a = 10, b = 20, c = 30;
    enqueue(q, &a);               // [10]
    enqueue(q, &b);               // [10, 20]
    enqueue(q, &c);               // [10, 20, 30]
    
    int *first = (int*)dequeue(q);  // → 10 (FIFO order)
    first = (int*)dequeue(q);       // → 20
    
    freeQueue(q);
    return 0;
}
```

---

## 4. Edge Cases

| Condition | Handling |
|-----------|----------|
| enqueue to NULL queue | `assert` fires in debug |
| dequeue from empty queue | Returns NULL |
| freeQueue on NULL | Returns immediately |
| Memory exhausted | `malloc` failure → `fprintf(stderr)` |
