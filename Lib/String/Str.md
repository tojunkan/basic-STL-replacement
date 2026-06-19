# String — Dynamic String Library

> **File:** `Lib/String/Str.h` / `Lib/String/Str.c`  
> **Depends on:** nothing (standalone)  
> **Key insight:** auto-growing heap buffer with cached O(1) length, always null-terminated

---

## 0. Data Structure

```mermaid
classDiagram
    class String {
        +char* buf
        +int length
        +int capacity
        ---
        buf always null-terminated
        length cached O(1)
        capacity auto-grows
    }

    class String_API {
        +strCreate(init) String*
        +strDestroy(s) void
        +strLength(s) int
        +strAppend(s, suffix) String*
        +strInsert(s, pos, sub) String*
        +strErase(s, pos, len) String*
        +strReplace(s, old, new) String*
        +strTrim(s) String*
        +strToUpper(s) / strToLower(s) String*
        +strReverse(s) String*
        +strFind(s, sub) int
        +strStartsWith / strEndsWith int
        +strSplit(s, delim, count) char**
        +strJoin(parts, n, sep) String*
        +strFromInt(n) String*
        +strToInt(s, out) int
    }

    String_API --> String
```

---

## 1. API Reference

### Lifecycle

| Function | Signature | Return | Notes |
|----------|-----------|--------|-------|
| `strCreate` | `String* strCreate(const char *init)` | String or NULL | NULL → empty string |
| `strCreateN` | `String* strCreateN(const char *init, int n)` | String or NULL | Binary-safe (n bytes) |
| `strDestroy` | `void strDestroy(String *s)` | — | NULL-safe |
| `strDup` | `String* strDup(const String *s)` | String or NULL | Deep copy |
| `strReserve` | `String* strReserve(String *s, int minCap)` | s or NULL | Pre-allocate capacity |
| `strClear` | `void strClear(String *s)` | — | Keep capacity, zero length |

### Query (const, O(1))

| Function | Return |
|----------|--------|
| `strLength(s)` | int — cached, never scans |
| `strCapacity(s)` | int — allocated bytes |
| `strIsEmpty(s)` | int — 1 if length == 0 |
| `strCharAt(s, index)` | char — '\0' if out of bounds |
| `strCStr(s)` | const char* — for printf / C interop |

### Modification (return new pointer — realloc may move buffer)

| Function | Notes |
|----------|-------|
| `strAppend(s, suffix)` | Append C string |
| `strAppendStr(s, suffix)` | Append another String |
| `strAppendChar(s, c)` | Append single char |
| `strInsert(s, pos, sub)` | Insert at position |
| `strErase(s, pos, len)` | Erase range |
| `strReplace(s, oldStr, newStr)` | Replace all occurrences |
| `strTrim(s)` / `strTrimLeft` / `strTrimRight` | Remove whitespace |
| `strToUpper(s)` / `strToLower(s)` | Case conversion |
| `strReverse(s)` | In-place reverse |

### Search & Compare

| Function | Return |
|----------|--------|
| `strFind(s, sub)` | First index or -1 |
| `strRFind(s, sub)` | Last index or -1 |
| `strCount(s, sub)` | Non-overlapping occurrences |
| `strStartsWith(s, prefix)` | 1/0 |
| `strEndsWith(s, suffix)` | 1/0 |
| `strCompare(a, b)` | -1 / 0 / 1 |
| `strCompareCStr(a, b)` | -1 / 0 / 1 |

### Conversion & Split/Join

| Function | Notes |
|----------|-------|
| `strFromInt(n)` | int → String |
| `strToInt(s, &out)` | Returns 1 on success |
| `strSplit(s, delim, &count)` | Returns malloc'd char** — caller frees each part + array |
| `strJoin(parts, n, sep)` | Join with separator |

---

## 2. Complexity

| Operation | Time | Notes |
|-----------|:---:|------|
| create / dup | O(n) | Copies input |
| length / capacity / isEmpty | O(1) | Cached |
| charAt | O(1) | Array access |
| append / appendChar | O(n) amortized | realloc on growth |
| insert / erase | O(n) | memmove |
| replace | O(n * count) | One pass + temp buffer |
| trim / case / reverse | O(n) | In-place |
| find / startsWith / endsWith | O(n) | strstr / strncmp |
| split / join | O(n) | One pass each |

---

## 3. Usage Example

```c
#include "Str.h"

int main(void) {
    String *s = strCreate("Hello");
    s = strAppend(s, " World");
    s = strAppendChar(s, '!');
    printf("%s (len=%d)\n", strCStr(s), strLength(s));
    // → "Hello World!" (len=12)

    s = strReplace(s, "World", "DSALib");
    s = strToUpper(s);
    printf("%s\n", strCStr(s));  // → "HELLO DSALIB!"

    /* Split & Join */
    int count;
    char **parts = strSplit(s, " ", &count);
    String *joined = strJoin(parts, count, " | ");
    printf("%s\n", strCStr(joined));  // → "HELLO | DSALIB!"

    for (int i = 0; i < count; i++) free(parts[i]);
    free(parts);
    strDestroy(joined);
    strDestroy(s);
    return 0;
}
```

---

## 4. Edge Cases

| Condition | Handling |
|-----------|----------|
| `strCreate(NULL)` | Creates empty string (buf[0]='\0') |
| Append empty string | No-op, returns s unchanged |
| Insert at pos > length | Clamped to end (append) |
| Insert at pos < 0 | Clamped to 0 (prepend) |
| Erase beyond length | Clamped to end |
| `strCharAt` out of bounds | Returns '\0' |
| Replace with empty search string | No-op |
| `strSplit` on empty string | Returns 1 part: empty string |
| `strJoin` with n=0 | Returns empty String |
| realloc failure | `fprintf(stderr)`, returns original pointer |
| `strDestroy(NULL)` | Returns immediately |
| `strClear(NULL)` | Returns immediately |

---

## 5. Growth Strategy

| Buffer Size | Growth Factor |
|-------------|:---:|
| < 1 MiB | Double capacity |
| ≥ 1 MiB | Add 1 MiB each time |
| Minimum | 16 bytes |

Call `strReserve(s, n)` to pre-allocate if the final size is known.
