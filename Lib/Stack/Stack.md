# Stack — Linked-List Generic Stack

> **File:** `Lib/Stack/Stack.h` / `Lib/Stack/Stack.c`  
> **Depends on:** nothing (standalone)  
> **Generic type:** `void*` — stores pointers to any data type

---

## 0. Data Structure

```mermaid
classDiagram
    class StackNode {
        +void* data
        +StackNode* next
    }
    
    class Stack {
        +StackNode* top
        +int size
    }
    
    class Stack_API {
        +createStack() Stack*
        +stackPush(Stack*, void*) void
        +stackPop(Stack*) void*
        +stackPeek(Stack*) void*
        +isStackEmpty(Stack*) int
        +freeStack(Stack*) void
    }
    
    Stack *-- StackNode : top
    Stack_API --> Stack
```

---

## 1. API Reference

| Function | Signature | Return | Notes |
|----------|-----------|--------|-------|
| `createStack` | `Stack* createStack(void)` | New stack or NULL | malloc failure → stderr + NULL |
| `stackPush` | `void stackPush(Stack *, void *)` | — | assert(s≠NULL); malloc failure → stderr |
| `stackPop` | `void* stackPop(Stack *)` | Data or NULL | NULL = empty stack |
| `stackPeek` | `void* stackPeek(const Stack *)` | Data or NULL | Does NOT remove from stack |
| `isStackEmpty` | `int isStackEmpty(const Stack *)` | 1=empty, 0=not | NULL stack counts as empty |
| `freeStack` | `void freeStack(Stack *)` | — | Frees nodes + Stack; does NOT free data pointers |

---

## 2. Complexity

| Operation | Time | Space |
|-----------|:---:|:---:|
| push | O(1) | O(1) per node |
| pop | O(1) | O(1) |
| peek | O(1) | O(1) |
| isEmpty | O(1) | O(1) |

---

## 3. Usage Example

```c
#include "Stack.h"

int main() {
    Stack *s = createStack();
    
    int a = 10, b = 20, c = 30;
    stackPush(s, &a);
    stackPush(s, &b);
    stackPush(s, &c);            // Stack: [30, 20, 10]  (top→bottom)
    
    int *top = (int*)stackPop(s);  // → 30
    top = (int*)stackPeek(s);      // → 20 (still in stack)
    
    while (!isStackEmpty(s)) {
        int *val = (int*)stackPop(s);
    }
    
    freeStack(s);                  // Frees stack, NOT a,b,c
    return 0;
}
```

---

## 4. Edge Cases

| Condition | Handling |
|-----------|----------|
| Push to NULL stack | `assert` fires in debug |
| Pop from empty stack | Returns NULL |
| Peek on empty stack | Returns NULL |
| `freeStack` on NULL | Returns immediately |
| Memory exhausted | `malloc` failure → `fprintf(stderr)` |
