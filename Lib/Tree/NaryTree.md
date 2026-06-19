# NaryTree — Generic N-ary Tree (Left-Child Right-Sibling)

> **File:** `Lib/Tree/NaryTree.h` / `Lib/Tree/NaryTree.c`  
> **Depends on:** `Lib/Stack.h`, `Lib/Queue.h` (not BinaryTree.h; parallel, not derived)  
> **Representation:** child/sibling pointers — only 2 pointers per node regardless of arity

---

## 0. Mind Map

```mermaid
mindmap
  root[N-ary Tree]
    Representation
      child :: first child
      sibling :: next sibling
      Only 2 pointers per node
    Properties
      getNaryHeight :: logical depth
      getBinaryHeight :: child/sibling as binary tree
    Traversals
      preOrder :: visit then children
      postOrder :: children then visit
      levelOrder :: BFS
      No inorder :: undefined for N-ary
    Construction
      buildFromDUSequence :: d/u string
      addChild :: append to child list
    Conversion
      naryToBinaryTree :: child→left, sibling→right
      Use BinaryTree printing on result
    Serialize
      serializeToDU :: tree → d/u string
```

---

## 1. Data Structure

```mermaid
classDiagram
    class NaryNode {
        +TreeDataType data
        +NaryNode* child
        +NaryNode* sibling
        ---
        child = first child
        sibling = next sibling
    }
    
    class NaryTree {
        +NaryNode* root
        +int count
    }
    
    class NaryTree_API {
        +createNaryNode / createNaryTree
        +destroyNarySubtree / destroyNaryTree
        +getNaryHeight / getBinaryHeight
        +naryPreOrder / naryPostOrder / naryLevelOrder
        +naryFindNode / naryFindMostChildChild
        +naryAddChild / naryCountChildren
        +naryBuildFromDU(str, depth)
        +naryToBinaryTree(root) TreeNode*
        +narySerializeToDU(root, buf, size)
    }
    
    NaryTree *-- NaryNode
    NaryTree_API --> NaryTree
```

---

## 2. Child/Sibling Representation

```
  Logical N-ary tree:          Child/Sibling representation:
  
       root(A)                      A
     /   |   \                    /  (child)
    B    C    D                  B → C → D
    |   / \                    /  (child)
    E  F   G                  E   (B has no siblings)
                                \
                                 F → G   (F is child of C, G is sibling of F)
  
  child = "go down one level"
  sibling = "go across at same level"
```

---

## 3. DU String Construction

```
  'd' = descend (add child, go deeper)
  'u' = ascend (go back to parent)
  
  Example: "dudduduudu" encodes:
  
      0
     / \
    1   2
       / \
      3   4
  
  Build algorithm:
    Start: root(0), push stack
    'd' → add child +1, push, depth++
    'u' → pop, depth--
```

---

## 4. API Reference

| Function | Return | Complexity |
|----------|--------|:---:|
| `createNaryTree()` | empty tree | O(1) |
| `destroyNaryTree(tree)` | — | O(n) |
| `getNaryHeight(root)` | logical depth (edges) | O(n) |
| `getBinaryHeight(root)` | depth of child/sibling tree | O(n) |
| `naryPreOrder(root, func, ctx)` | — | O(n) |
| `naryPostOrder(root, func, ctx)` | — | O(n) |
| `naryLevelOrder(root, func, ctx)` | — | O(n) |
| `naryFindNode(root, val)` | node/NULL | O(n) |
| `naryAddChild(parent, val)` | new node/NULL | O(c) c=children |
| `naryBuildFromDU(str, depth)` | tree or NULL | O(len) |
| `naryToBinaryTree(root)` | TreeNode* | O(n) |
| `narySerializeToDU(root, buf, size)` | chars written | O(n) |

---

## 5. Usage Example

```c
#include "NaryTree.h"
#include "BinaryTree.h"

int main() {
    // Build from d/u string
    int depth;
    NaryTree *nary = naryBuildFromDU("dudduduudu", &depth);
    
    printf("N-ary depth: %d\n", depth);           // → 2
    printf("Binary depth: %d\n", getBinaryHeight(nary->root));  // → 3
    
    // Convert to BinaryTree for printing
    TreeNode *bin = naryToBinaryTree(nary->root);
    PrintCtx cfg = {4, 'L', 'R', '|', '-'};
    printTree(&(Tree){bin, nary->count, NULL}, &cfg);
    // Visualizes the child/sibling structure
    
    // Serialize round-trip
    char buf[256];
    narySerializeToDU(nary->root, buf, 256);
    // buf = "dudduduudu"
    
    destroyNaryTree(nary);
    destroySubtree(bin);
    return 0;
}
```

---

## 6. Edge Cases

| Condition | Handling |
|-----------|----------|
| Empty tree | All traversals return immediately |
| Single child | child points to it, sibling=NULL |
| Many children | Linked via sibling chain |
| DU string with only root | str="" → root only |
| naryToBinaryTree on NULL | Returns NULL |
| BFS on deep wide tree | Queue-based, no recursion depth issue |
