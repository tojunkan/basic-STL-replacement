# CLAUDE.md — Data Structure & Algorithm Library

## Project Identity

This is **DSALib** — a C data structure and algorithm library that serves dual purposes:

1. **Production toolkit**: performance-robust, well-tested generic containers and algorithms usable in real projects
2. **Learning resource**: every data structure is accompanied by clear algorithm documentation (Mermaid diagrams) and abundant demo programs so users can understand the logic and get started quickly

The library targets C99, favors simplicity over premature abstraction, and prioritizes correctness (asserts everywhere) alongside educational clarity.

---

## Directory Structure

```
DataStructureAndAlgorithm/
├── Lib/                          # The reusable library
│   ├── Stack/                    # void* linked-list stack
│   │   ├── Stack.h / Stack.c
│   │   ├── Stack.md
│   │   └── Demo/                 # Per-library demo programs
│   ├── Queue/                    # void* linked-list queue
│   ├── LinkedList/               # void* singly-linked list (dummy head)
│   └── Tree/                     # All tree structures
│       ├── BinaryTree.h / .c     # Base: 50+ functions, TreeNode{data,left,right,tag}
│       ├── BST.h / .c            # Binary Search Tree (sub-library of BinaryTree)
│       ├── AVL.h / .c            # AVL self-balancing tree (tag = balance factor)
│       ├── RB.h / .c             # Red-Black tree (tag = color: 0=BLACK, 1=RED)
│       ├── BTree.h / .c          # B-Tree (multi-way, disk-optimized)
│       ├── BPlusTree.h / .c      # B+ Tree (leaf linked list, range queries)
│       ├── NaryTree.h / .c       # N-ary tree (child/sibling representation)
│       ├── *.md                  # One .md doc per library
│       └── Demo/                 # Tree demos (benchmarks, traversals, etc.)
├── LinearList/                   # Exercises: sequential lists, linked lists
├── String/                       # Exercises: KMP, string operations
├── Stack/                        # Exercises: prefix expr, bracket match
├── Queue/                        # Exercises: double queue, monotonic queue
├── Sort/                         # Exercises: quicksort, multi-key sort
├── Recursion/                    # Exercises: Hanoi, factorization
├── DFS/                          # Exercises: flood fill
├── DynamicProgramming/           # Exercises: LIS, DP on axis
└── .claude/skills/run-dsalib/smoke.sh   # Build + test harness
```

---

## Build & Test

```bash
# Compile all 10 libraries and 22 demos, then run every demo
bash .claude/skills/run-dsalib/smoke.sh --run

# Compile only (check for build errors)
bash .claude/skills/run-dsalib/smoke.sh

# Quick mode: shorter timeout, compile only
bash .claude/skills/run-dsalib/smoke.sh --quick
```

- Compiler: `gcc -Wall -Wextra -pedantic -std=c99`
- Timeout: 10s per demo, 30s for benchmarks
- Smoke test verifies: compilation succeeds + demo runs without timeout + output doesn't contain "FAILED"

---

## Coding Conventions

### Assert Strategy (3 tiers)

| Tier | Condition | Mechanism |
|------|-----------|-----------|
| Programming error | NULL tree/stack, unset compare, out-of-range index | `assert()` — fires in debug, no overhead in release |
| Runtime error | malloc failure, file not found | `fprintf(stderr, ...)` + return NULL/0 |
| External input error | Mismatched traversal arrays, invalid triplets | `fprintf(stderr, ...)` + return NULL/0 |

### Naming & Structure

- **Types**: `TreeNode`, `Tree`, `Stack`, `Queue` — PascalCase structs
- **Functions**: `snake_case` — `createTreeNode`, `bstInsert`, `stackPush`
- **Files**: PascalCase `.h`/`.c` — `BinaryTree.h`, `AVL.c`
- **Include guards**: `#ifndef BINARY_TREE_H` / `#define BINARY_TREE_H`
- **Internal helpers**: declared `static` in `.c` files, not exposed in headers
- **Return convention**: `1` = success/true, `0` = failure/false (unless returning a pointer)

### TreeNode Extension via `int tag`

All binary tree variants share `TreeNode`:

```c
typedef struct TreeNode {
    TreeDataType data;
    struct TreeNode *left, *right;
    int tag;  // AVL=balance factor, RB=color (0=BLACK,1=RED), Treap=priority, etc.
} TreeNode;
```

No Wrapper pattern (AVLNode {TreeNode base; ...}) and no `void* ext` pointer — `int tag` covers every balanced-tree variant that uses left/right structure.

### Generic Containers

- **Trees**: configurable via `#define ELEMENT_TYPE` / `ELEMENT_FORMAT` macros (default `int`)
- **Stack / Queue / LinkedList**: `void*` for truly generic storage
- **Comparison**: `TreeDataCompare` typedef stored in `Tree.compare` — set once, used by all BST/AVL/RB operations without per-call parameter

### Comment Style

- Section headers: `/* ======== Section Name ======== */` (80-col banner)
- Function docs: Doxygen-style `@brief` / `@param` / `@return` block before each public function
- Inline comments: explain *why*, not *what* — well-named identifiers already say what
- Algorithm explanations: block comments at top of `.c` files describing the algorithm and its edge cases
- **BST and complex algorithms**: extra-detailed comments — the user is actively learning these topics

#### When Comments Are Required

Long procedures, recursion, and functions with complex logic chains **must** have comments. The primary purpose of these comments is to **highlight the structure** of the code — its phases, branches, and decision points — not to narrate what each line does. A reader should grasp the overall flow from the comments alone before reading the code.

Good (structural):
```c
/* Phase 1: walk to leaf, splitting full nodes on the way down */
/* Phase 2: insert key into the non-full leaf */
/* Phase 3: if root was split, create new root */
```

Bad (line-by-line narration):
```c
/* Set cur to root */
/* Loop while cur is not NULL */
/* Compare val with cur->data */
```

### Code Quality

- No `//` comments in C files (C99, though gcc accepts them)
- No unused variables / parameters (except explicit `(void)unused`)
- malloc result always checked
- `freeStack` / `freeQueue` do NOT free user data pointers (caller owns data)
- `destroyTree` DOES recursively free all nodes (tree owns its nodes)

---

## Library Documentation Standards

Every library has a companion `.md` file with Mermaid diagrams. Follow these rules strictly.

### Chapter Template

| Chapter | Complex libraries (Tree variants) | Simple libraries (Stack/Queue/LinkedList) |
|---------|:---:|:---:|
| 0. Mind Map | Required | Optional |
| 1. Data Structure Diagram (classDiagram) | Required | Required |
| 2. Algorithm Flowchart | Required | — |
| 3. Performance Data (real benchmark) | Required | — |
| 4. Dependency Graph | Required | — |
| 5. API Reference Table | Required | Required |
| 6. Core Operation Diagrams | Required | — |
| 7. Complexity Comparison | Required | — |
| 8. Usage Example (compilable code) | Required | Required |
| 9. Edge Cases Table | Required | Required |

**Complex**: BinaryTree, BST, AVL, RB, BTree, BPlusTree, NaryTree
**Simple**: Stack, Queue, LinkedList

### Mermaid Rules (Mandatory)

| # | Rule | Reason |
|---|------|--------|
| 1 | **Use Mermaid, never PlantUML** | VS Code / GitHub render Mermaid natively |
| 2 | **No `\|` in Mermaid node text** | Parsed as link syntax; use `"..."` wrapping or reword |
| 3 | **Mindmap root uses `[ ]` not `(( ))`** | `(( ))` causes `Cannot read properties of null` |
| 4 | **Edge labels use double quotes** | Protects `\|`, `<`, `>` inside labels |
| 5 | **Benchmark data must be real** | Run the actual benchmark; never fabricate numbers |
| 6 | **Flowchart arrows go right (LR)** | Matches reading direction |
| 7 | **BF/height values must be concrete** | Assign specific heights to subtrees; no ±/0 ambiguity |
| 8 | **Show only maximal cases** | LR subsumes LL, RL subsumes RR — diagram only LR and RL |

### Common Mermaid Syntax Errors to Avoid

| # | Error | Symptom | Fix |
|---|-------|---------|-----|
| 1 | `::` in mindmap as separator | `Expecting 'NODE_DESCR'` | Use `->` or `:` instead |
| 2 | `<` `>` in flowchart diamond nodes | `Expecting 'SQE', ...got 'PS'` | Use words: `"val smaller"` |
| 3 | `\n` in Mermaid note text | Renders as literal `\n` | Use `<br/>` |
| 4 | `(( ))` on mindmap root | `Cannot read properties of null` | Use `[ ]` |
| 5 | `\|` unquoted in node text | Parsed as link syntax | Wrap node in `"..."` |
| 6 | `{ }` diamond with special chars | Parser confusion | Wrap full label in `"..."` |

---

## Key Design Decisions (Don't Revisit)

These were debated and settled. Don't re-litigate unless the user brings new information.

1. **BST is separate from BinaryTree** — BST is a sub-library (`Lib/Tree/BST.h/.c`), not merged into the base. BinaryTree remains a plain unordered binary tree.

2. **`int tag` not Wrapper pattern** — rejected `AVLNode {TreeNode base; int bf;}` because: casting overhead, incompatibility with base library construction functions, and `int tag` covers every known balanced-tree variant.

3. **`Tree.compare` stored at tree level** — comparison function is set once on the Tree struct, not passed per-call. Every BST/AVL/RB function reads `tree->compare`.

4. **Iterative over recursive for core BST ops** — `bstInsert` and `bstSearch` are iterative (avoid stack overflow on deep trees), while AVL/RB insert is recursive (simpler fix-up on unwind).

5. **No `void* ext` on TreeNode** — rejected because malloc overhead, memory leak risk, and no real use case requiring pointer indirection beyond `int tag`.

6. **N-ary tree is parallel to binary tree, not a base class** — NaryTree has its own node type (`NaryNode {child, sibling}`), not inheriting from TreeNode. They're conceptually related but structurally incompatible.

---

## User Preferences

- The user is learning BST and balanced tree algorithms — code in BST.c, AVL.c, RB.c should have **extra-detailed comments**
- Documentation is as important as code — every library must have a high-quality `.md`
- Prefer editing existing files over creating new ones
- Default to no comments when code is self-explanatory; only add comments for non-obvious *why*
- Avoid feature flags, backwards-compatibility shims, and premature abstractions
- Remove unused code rather than commenting it out
