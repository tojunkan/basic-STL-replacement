# Red-Black Tree — Self-Balancing BST

> **File:** `Lib/Tree/RB.h` / `Lib/Tree/RB.c`  
> **Depends on:** `BinaryTree.h`, `BST.h`  
> **Key insight:** uses `TreeNode.tag` as color: 0=BLACK, 1=RED

---

## 0. Mind Map

```mermaid
mindmap
  root[Red-Black Tree]
    Five Rules
      Every node RED or BLACK
      Root always BLACK
      NULL leaves are BLACK
      No consecutive REDs
      Same black-height on all paths
    Color
      node->tag = 0 :: BLACK
      node->tag = 1 :: RED
    Operations
      rbInsert :: BST insert + fix-up
      rbSearch :: same as BST
      rbIsValid :: verify all 5 rules
    Fix-up Cases
      Case 1 :: recolor
      Case 2+3 :: rotate + recolor
    Rotation colors
      LL :: rightRotate + recolor
      RR :: leftRotate + recolor
      LR :: leftRotate + rightRotate + recolor
      RL :: rightRotate + leftRotate + recolor
```

---

## 1. Data Structures

```mermaid
classDiagram
    class TreeNode {
        +TreeDataType data
        +TreeNode* left
        +TreeNode* right
        +int tag
        ---
        RB: tag = color
        0 = BLACK
        1 = RED
    }
    
    class Tree {
        +TreeNode* root
        +int count
        +TreeDataCompare compare
        ---
        compare MUST be set
    }
    
    class RB_Public {
        +rbInsert(Tree*, val) int
        +rbSearch(Tree*, val) TreeNode*
        +rbIsValid(Tree*) int
    }
    
    class RB_Internal {
        -rightRotate(TreeNode*) TreeNode*
        -leftRotate(TreeNode*) TreeNode*
        -rbInsertHelper(root, val, cmp) TreeNode*
        -rbValidateHelper(root) int
    }
    
    Tree *-- TreeNode
    RB_Public ..> RB_Internal : calls
    RB_Public --> Tree
```

---

## 2. Insertion Algorithm — Fix-Up Flow

```mermaid
flowchart TD
    A([rbInsert tree, val]) --> B[BST insert<br/>color new node RED]
    B --> C[Fix RB violations<br/>on return from recursion]
    
    C --> D{Node is RED<br/>AND parent is RED?}
    D -->|no| E[Done — no violation]
    E --> Z([return])
    
    D -->|yes| F{Violation type?}
    
    F -->|"LL: parent=RED, uncle=BLACK<br/>node is outer grandchild"| G["rightRotate(grandparent)<br/>parent→BLACK, gp→RED"]
    F -->|"LR: parent=RED, uncle=BLACK<br/>node is inner grandchild"| H["leftRotate(parent)→LL<br/>then rightRotate(gp) + recolor"]
    F -->|"RR: parent=RED, uncle=BLACK<br/>node is outer grandchild"| I["leftRotate(grandparent)<br/>parent→BLACK, gp→RED"]
    F -->|"RL: parent=RED, uncle=BLACK<br/>node is inner grandchild"| J["rightRotate(parent)→RR<br/>then leftRotate(gp) + recolor"]
    
    G --> K[Root = BLACK]
    H --> K
    I --> K
    J --> K
    K --> Z
    
    style G fill:#c8e6c9
    style I fill:#c8e6c9
    style H fill:#fff9c4
    style J fill:#fff9c4
```

---

## 3. Performance Data

*Same benchmark as AVL: N=20,000 random insertions, 50,000 random searches.*

| Metric | BST | AVL | Red-Black |
|--------|:---:|:---:|:---:|
| Insert time (random) | 0.010s | 0.012s | 0.014s |
| Insert time (sequential) | 0.129s | **0.003s** | 0.004s |
| Tree height (random) | 31 | **17** | **17** |
| Tree height (sequential) | 5000 | **13** | **18** |
| Search time | 0.025s | 0.021s | **0.020s** |

*Note: After fixing Case 1 (uncle-is-RED recolor), RB sequential height is now O(log n) as expected.*

---

## 4. Function Dependency

```mermaid
graph TD
    subgraph RB_Public
        insert[rbInsert]
        search[rbSearch]
        validate[rbIsValid]
    end
    
    subgraph RB_Internal
        helper[rbInsertHelper]
        rr[rightRotate]
        lr[leftRotate]
        val[rbValidateHelper]
    end
    
    subgraph Base
        bsearch[bstSearch]
        cnode[createTreeNode]
    end
    
    insert --> helper
    helper --> rr
    helper --> lr
    helper --> cnode
    search --> bsearch
    validate --> val
    insert --> cnode
```

---

## 5. API Reference

| Function | Signature | Return | Complexity | Precondition |
|----------|-----------|--------|:---:|------|
| `rbInsert` | `int rbInsert(Tree *, TreeDataType)` | 1=ok, 0=dup/fail | O(log n) | tree≠NULL, compare≠NULL |
| `rbSearch` | `TreeNodePtr rbSearch(const Tree *, TreeDataType)` | node/NULL | O(log n) | tree≠NULL, compare≠NULL |
| `rbIsValid` | `int rbIsValid(const Tree *)` | 1=valid, 0=invalid | O(n) | tree≠NULL |

**Also usable:** All BinaryTree traversals, printing, serialization.

---

## 6. Five Rules Visual

```
  Rule 1: Every node is RED or BLACK           ✓ enforced by tag ∈ {0,1}
  
  Rule 2: Root is always BLACK                 ✓ rbInsert sets root->tag = BLACK
  
  Rule 3: NULL leaves are BLACK                ✓ nodeColor(NULL) returns BLACK
  
  Rule 4: RED node cannot have RED child       ✓ checked in rbValidateHelper
         (no two consecutive REDs)             ✓ fixed by rotations + recoloring
  
  Rule 5: Every path root→leaf has same        ✓ checked by comparing black-heights
         number of BLACK nodes                 ✓ rotations preserve black-height
```

---

## 7. AVL vs Red-Black Comparison

| | AVL | Red-Black |
|---|:---:|:---:|
| Balance criterion | `\|BF\| ≤ 1` (strict) | 5 color rules (relaxed) |
| Max height | 1.44 log₂ n | 2 log₂ n |
| Rotations per insert | ≤ 2 | ≤ 2 |
| Typical rotations | More (stricter) | Fewer (looser) |
| Search speed | Faster | Slightly slower |
| Insert speed | Slower (more rotations) | Faster (fewer rotations) |
| Best use case | **Search-heavy** | **Insert-heavy** |
| Implementation | Simpler | More complex (5 rules) |

---

## 8. Usage Example

```c
#include "RB.h"

static int intCmp(TreeDataType a, TreeDataType b) {
    int ia, ib;
    memcpy(&ia, &a, sizeof(int)); memcpy(&ib, &b, sizeof(int));
    return ia - ib;
}

int main() {
    Tree *rb = createTree();
    rb->compare = intCmp;

    rbInsert(rb, 50);
    rbInsert(rb, 30);
    rbInsert(rb, 70);

    TreeNodePtr found = rbSearch(rb, 30);
    int valid = rbIsValid(rb);  // → 1 (all 5 rules hold)

    inOrder(rb->root, printTreeNode, NULL);  // → 30 50 70
    destroyTree(rb);
    return 0;
}
```

---

## 9. Edge Cases

| Condition | Handling |
|-----------|----------|
| Empty tree | Insert creates BLACK root directly |
| Single node | Root is BLACK, no violations |
| Duplicate key | Returns 0, no insertion |
| RED parent + RED uncle (Case 1) | Recolor both BLACK, grandparent RED |
| RED parent + BLACK uncle (Case 2+3) | Rotate + recolor |
| Root turns RED after fix-up | `rbInsert` always sets root BLACK at end |
