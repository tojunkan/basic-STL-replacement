# StrAlgos — String Algorithms Library

> **File:** `Lib/String/StrAlgos.h` / `Lib/String/StrAlgos.c`  
> **Depends on:** nothing — operates on plain `const char*`  
> **Key insight:** all algorithms are independent of the `String` struct; use with stack buffers, third-party strings, etc.

---

## 0. Mind Map

```mermaid
mindmap
  root[String Algorithms]
    Pattern Matching
      KMP -> O(n+m) deterministic
      Rabin-Karp -> O(n+m) expected rolling hash
    Sequence Analysis
      Edit Distance -> Levenshtein DP
      LCS -> Longest Common Subsequence
    Properties
      All operate on const char*
      Independent of String struct
      Each algorithm in its own function
```

---

## 1. API Reference

| Function | Signature | Return | Complexity | Notes |
|----------|-----------|--------|:---:|-------|
| `kmpBuildNext` | `int* kmpBuildNext(const char *pattern)` | LPS array or NULL | O(m) | Caller frees |
| `kmpSearch` | `int kmpSearch(const char *text, const char *pattern)` | Index or -1 | O(n+m) | Pattern="" → returns 0 |
| `rkSearch` | `int rkSearch(const char *text, const char *pattern)` | Index or -1 | O(n+m) expected | Rolling hash, verifies |
| `editDistance` | `int editDistance(const char *a, const char *b)` | Distance or -1 | O(nm) | Insert/del/sub = 1 |
| `lcsLength` | `int lcsLength(const char *a, const char *b)` | Length or -1 | O(nm) | Space-optimized |
| `lcsString` | `char* lcsString(const char *a, const char *b)` | LCS string or NULL | O(nm) | Caller frees |

---

## 2. KMP Algorithm

```mermaid
flowchart TD
    A(["kmpSearch(text, pattern)"]) --> B["Build LPS array<br/>kmpBuildNext(pattern)"]
    B --> C["i=0, j=0"]
    C --> D{"i < n?"}
    D -->|no| Z["return -1"]
    D -->|yes| E{"text[i] == pattern[j]?"}
    E -->|yes| F["i++, j++"]
    E -->|no| G{"j > 0?"}
    G -->|yes| H["j = next[j-1]"]
    H --> E
    G -->|no| I["i++"]
    I --> D
    F --> J{"j == m?"}
    J -->|yes| K["return i - m"]
    J -->|no| D

    style B fill:#fff9c4
    style K fill:#c8e6c9
```

The KMP (Knuth-Morris-Pratt) algorithm avoids re-examining characters by precomputing the LPS (longest proper prefix which is also suffix) array. When a mismatch occurs at `pattern[j]`, the algorithm falls back to `next[j-1]` rather than restarting from position 0. This guarantees O(n+m) regardless of input.

### LPS Array Example

```
Pattern: "ABABCABAB"
LPS:     [0,0,1,2,0,1,2,3,4]

Interpretation:
  LPS[3]=2: the prefix of length 2 ("AB") = suffix ending at position 3 ("AB")
  LPS[8]=4: the prefix of length 4 ("ABAB") = suffix ending at position 8 ("ABAB")
```

---

## 3. Edit Distance — Dynamic Programming

```
      ""  k  i  t  t  e  n
  ""   0  1  2  3  4  5  6
   s   1  1  2  3  4  5  6
   i   2  2  1  2  3  4  5
   t   3  3  2  1  2  3  4
   t   4  4  3  2  1  2  3
   i   5  5  4  3  2  2  3
   n   6  6  5  4  3  3  2
   g   7  7  6  5  4  4  3

  editDistance("sitting", "kitten") = 3

  DP recurrence:
    if a[i-1] == b[j-1]:
      dp[i][j] = dp[i-1][j-1]
    else:
      dp[i][j] = 1 + min(dp[i-1][j],      // delete
                          dp[i][j-1],      // insert
                          dp[i-1][j-1])    // substitute
```

Space is optimized to two rows (O(min(n,m)) instead of the full O(nm) table).

---

## 4. Complexity Comparison

| Algorithm | Preprocessing | Search | Space | Use Case |
|-----------|:---:|:---:|:---:|------|
| KMP | O(m) | O(n+m) | O(m) | Single pattern, deterministic |
| Rabin-Karp | O(m) | O(n+m) expected | O(1) | Multi-pattern, hash-based |
| Edit Distance | — | O(nm) | O(min(n,m)) | Fuzzy matching, spell check |
| LCS | — | O(nm) | O(nm) for string, O(min(n,m)) for length | Diff tools, DNA alignment |

---

## 5. Usage Example

```c
#include "StrAlgos.h"

int main(void) {
    /* KMP: find pattern in text */
    int idx = kmpSearch("hello world hello", "world");
    printf("'world' found at index %d\n", idx);  // → 6

    /* Edit distance: spell suggestion */
    int dist = editDistance("algorithm", "algorythm");
    printf("editDistance = %d\n", dist);  // → 1 (one substitution)

    /* LCS: longest common subsequence */
    int len = lcsLength("abcdef", "acf");
    printf("lcsLength = %d\n", len);  // → 3 ("acf")

    char *lcs = lcsString("abcdef", "acf");
    printf("lcsString = \"%s\"\n", lcs);  // → "acf"
    free(lcs);

    return 0;
}
```

---

## 6. Edge Cases

| Condition | Handling |
|-----------|----------|
| `kmpSearch` with empty pattern | Returns 0 (matches at position 0) |
| `kmpSearch` with pattern longer than text | Returns -1 |
| `kmpSearch` with NULL arguments | `assert` fires |
| `editDistance` with empty string | Returns length of other string |
| `editDistance` with identical strings | Returns 0 |
| `lcsString` with empty string(s) | Returns empty string "" |
| malloc failure in any function | `fprintf(stderr)` + return NULL or -1 |
