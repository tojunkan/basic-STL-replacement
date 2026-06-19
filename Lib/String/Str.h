#ifndef STR_H
#define STR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ========================================================================
   Dynamic String Library — Auto-Growing, Null-Terminated

   String wraps a heap-allocated char buffer with cached length and
   capacity. It follows the same exposed-struct pattern as Stack, Queue,
   and LinkedList in this project.

   Key design decisions:
     - buf is always null-terminated → safe to pass to printf, strcmp, etc.
     - length is cached → O(1) strLength, no strlen scan
     - mutation functions return the new pointer → caller MUST reassign:
         s = string_append(s, "suffix");
       (realloc may move the buffer; the old pointer is invalidated.)

   Memory ownership: String owns its buf. strDestroy frees both.
   ======================================================================== */

/* ========== String Structure ========== */

typedef struct {
    char *buf;       /* Heap-allocated, null-terminated buffer  */
    int   length;    /* strlen(buf), cached O(1)                */
    int   capacity;  /* Allocated bytes, always > length (\0)   */
} String;

/* ========== Lifecycle ========== */

/** Create a String from a C string. NULL or "" produces an empty String. */
String* string_create(const char *init);

/**
 * Create a String from the first n bytes of init (binary-safe).
 * If init contains \0, only the first n bytes are copied.
 */
String* string_create_n(const char *init, int n);

/** Destroy a String, freeing buf and the struct. NULL-safe. */
void string_destroy(String *s);

/** Deep-copy a String. */
String* string_copy(const String *s);

/** Ensure capacity for at least minCap bytes (includes \0). */
String* string_reserve(String *s, int minCap);

/** Clear contents but keep allocated capacity. */
void string_clear(String *s);

/* ========== Query (const, non-mutating) ========== */

int         string_length(const String *s);
int         string_capacity(const String *s);
int         string_empty(const String *s);
char        string_at(const String *s, int index);
const char* string_c_str(const String *s);    /* Return buf for printf / C interop */

/* ========== Modification (return new pointer) ========== */

String* string_append(String *s, const char *suffix);
String* string_append_str(String *s, const String *suffix);
String* string_push_back(String *s, char c);

/** Insert substr at position pos. pos=0 prepends; pos=length appends. */
String* string_insert(String *s, int pos, const char *sub);

/** Erase len characters starting at pos. */
String* string_erase(String *s, int pos, int len);

/** Replace all occurrences of 'old' with 'new'. */
String* string_replace(String *s, const char *oldStr, const char *newStr);

String* string_trim(String *s);
String* string_trim_left(String *s);
String* string_trim_right(String *s);
String* string_to_upper(String *s);
String* string_to_lower(String *s);
String* string_reverse(String *s);

/* ========== Search & Compare (const) ========== */

/** Find the first occurrence of 'sub'. Returns index or -1. */
int string_find(const String *s, const char *sub);

/** Find the last occurrence of 'sub'. Returns index or -1. */
int string_rfind(const String *s, const char *sub);

/** Count non-overlapping occurrences of 'sub'. */
int string_count(const String *s, const char *sub);

int string_starts_with(const String *s, const char *prefix);
int string_ends_with(const String *s, const char *suffix);

/** Lexicographic comparison. Returns -1 / 0 / 1. */
int string_compare(const String *a, const String *b);
int string_compare_cstr(const String *a, const char *b);

/* ========== Conversion & Split/Join ========== */

String* string_from_int(int n);

/** Parse s as an integer. Returns 1 on success, 0 on failure. */
int string_to_int(const String *s, int *out);

/**
 * Split s by delimiter characters.
 * @param count  Output: number of parts. NULL to ignore.
 * @return       Array of newly-allocated C strings; caller frees each
 *               and the array itself. NULL on malloc failure.
 */
char** string_split(const String *s, const char *delim, int *count);

/**
 * Join an array of C strings with a separator.
 * @return New String, or NULL on malloc failure.
 */
String* string_join(char **parts, int n, const char *sep);

#endif /* STR_H */
