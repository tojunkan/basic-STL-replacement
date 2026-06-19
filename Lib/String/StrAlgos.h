#ifndef STR_ALGOS_H
#define STR_ALGOS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ========================================================================
   String Algorithms Library

   All functions operate on plain const char* C strings — they do NOT
   depend on the String struct from String.h. This keeps them usable
   independently (e.g., with stack-allocated buffers or third-party strings).

   Algorithms:
     KMP            — Knuth-Morris-Pratt single-pattern matching, O(n+m)
     Rabin-Karp     — Rolling-hash pattern matching, O(n+m) expected
     Edit Distance  — Levenshtein distance (insert/delete/substitute), O(nm)
     LCS            — Longest Common Subsequence length and retrieval, O(nm)
   ======================================================================== */

/* ===== KMP (Knuth-Morris-Pratt) ===== */

/**
 * Build the LPS (longest proper prefix which is also suffix) array.
 * Caller frees the returned array.
 * @param pattern  Search pattern
 * @return         malloc'd LPS array of length strlen(pattern), or NULL
 */
int* kmpBuildNext(const char *pattern);

/**
 * Search for pattern in text using KMP.
 * @param text     The text to search in
 * @param pattern  The pattern to search for
 * @return         Index of first match, or -1 if not found
 */
int kmpSearch(const char *text, const char *pattern);

/* ===== Rabin-Karp ===== */

/**
 * Search for pattern in text using rolling hash.
 * Uses polynomial rolling hash with a large prime modulus.
 * @return Index of first match, or -1 if not found
 */
int rkSearch(const char *text, const char *pattern);

/* ===== Edit Distance (Levenshtein) ===== */

/**
 * Compute the Levenshtein edit distance between two strings.
 * Allowed operations: insert, delete, substitute (each cost = 1).
 * @return Distance (0 = identical strings)
 */
int editDistance(const char *a, const char *b);

/* ===== Longest Common Subsequence ===== */

/** Length of longest common subsequence. */
int lcsLength(const char *a, const char *b);

/**
 * Retrieve one LCS string. If there are multiple, returns one of them.
 * @return malloc'd C string (caller frees), or NULL on malloc failure
 */
char* lcsString(const char *a, const char *b);

#endif /* STR_ALGOS_H */
