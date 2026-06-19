# LinkedList — Singly-Linked List with Dummy Head

> **File:** `Lib/LinkedList/LinkedList.h` / `Lib/LinkedList/LinkedList.c`  
> **Depends on:** nothing (standalone)  
> **Generic type:** `void*` — stores pointers to any data type  
> **Pattern:** dummy head node (no data) simplifies edge cases

---

## 0. Data Structure

```mermaid
classDiagram
    class ListNode {
        +void* data
        +ListNode* next
    }
    
    class LinkedList_API {
        +listCreate() ListNode*
        +listClear(head) void
        +listDestroy(head) void
        +listAdd(head, data) void
        +listAppend(head, data) void
        +listSearch(head, data, cmp, func, ctx) ListNode*
        +listInsert(prev, ctx) void
        +listDelete(prev, ctx) void
        +listModify(prev, ctx) void
        +isListEmpty(head) int
        +listHasCycle(head) int
        +listReverse(head) void
        +listFindMiddle(head) ListNode*
        +listGetSize(head) int
    }
    
    LinkedList_API --> ListNode
    note for LinkedList_API "Dummy head → data nodes\nhead is always non-data sentinel"
```

---

## 1. API Reference

| Function | Signature | Return | Notes |
|----------|-----------|--------|-------|
| `listCreate` | `ListNodePtr listCreate(void)` | Dummy head | Internal node with NULL data |
| `listClear` | `void listClear(ListNodePtr)` | — | Keeps dummy head, frees data nodes |
| `listDestroy` | `void listDestroy(ListNodePtr)` | — | Frees all including dummy head |
| `listAdd` | `void listAdd(ListNodePtr, void *)` | — | **Head insert** (after dummy) |
| `listAppend` | `void listAppend(ListNodePtr, void *)` | — | **Tail insert** (end of list) |
| `listSearch` | `ListNodePtr listSearch(head, data, cmp, func, ctx)` | Predecessor or NULL | Returns prev node for insert/delete |
| `listInsert` | `void listInsert(ListNodePtr, void *)` | — | InsertCtx controls before/after |
| `listDelete` | `void listDelete(ListNodePtr, void *)` | — | ctx unused (pass NULL) |
| `listModify` | `void listModify(ListNodePtr, void *)` | — | ModifyCtx has new data pointer |
| `isListEmpty` | `int isListEmpty(ListNodePtr)` | 1/0 | |
| `listHasCycle` | `int listHasCycle(ListNodePtr)` | 1/0 | Floyd fast/slow pointer |
| `listReverse` | `void listReverse(ListNodePtr)` | — | In-place 3-pointer reversal |
| `listFindMiddle` | `ListNodePtr listFindMiddle(ListNodePtr)` | Middle node | First middle for even length |
| `listGetSize` | `int listGetSize(ListNodePtr)` | Count | O(n) traversal |

---

## 2. Key Algorithms

### Cycle Detection (Floyd)
```
  slow = fast = head->next
  while fast and fast->next:
      slow = slow->next          (1 step)
      fast = fast->next->next    (2 steps)
      if slow == fast → CYCLE
```

### Reverse (3-pointer)
```
  Before: dummy → A → B → C → NULL
  After:  dummy → C → B → A → NULL
  
  prev=NULL, cur=head->next
  while cur: next=cur->next, cur->next=prev, prev=cur, cur=next
  head->next = prev
```

### Find Middle (fast/slow)
```
  slow = fast = head->next
  while fast->next and fast->next->next:
      slow = slow->next, fast = fast->next->next
  return slow   (first middle for even: [A,B,C,D] → B)
```

---

## 3. Complexity

| Operation | Time | Space |
|-----------|:---:|:---:|
| listAdd (head) | **O(1)** | O(1) |
| listAppend (tail) | O(n) | O(1) |
| listSearch | O(n) | O(1) |
| listInsert | O(1) | O(1) |
| listDelete | O(1) | O(1) |
| listHasCycle | O(n) | O(1) |
| listReverse | O(n) | O(1) |
| listFindMiddle | O(n) | O(1) |

---

## 4. Usage Example

```c
#include "LinkedList.h"

int cmp(const void *a, const void *b) { return (int*)a != (int*)b; }

int main() {
    ListNodePtr head = listCreate();     // dummy head
    int a = 10, b = 20, c = 30;
    
    listAppend(head, &a);                // [10]
    listAppend(head, &b);                // [10, 20]
    listAdd(head, &c);                   // [30, 10, 20]  (head insert)
    
    // Find predecessor of 10 then delete it
    ListNodePtr prev = listSearch(head, &a, cmp, NULL, NULL);
    if (prev) listDelete(prev, NULL);    // → [30, 20]
    
    listReverse(head);                   // → [20, 30]
    
    ListNodePtr mid = listFindMiddle(head);  // → node with 20
    int hasCycle = listHasCycle(head);       // → 0
    
    listDestroy(head);
    return 0;
}
```

---

## 5. Edge Cases

| Condition | Handling |
|-----------|----------|
| Empty list | `isListEmpty` returns 1, search returns NULL |
| Single element | `findMiddle` returns that element, `reverse` is no-op |
| listAdd/listAppend NULL head | `assert` fires in debug |
| listSearch with NULL compare | Falls back to pointer address comparison |
| `freeStack` equivalent | `listDestroy` frees everything |
