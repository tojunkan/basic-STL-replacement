/*
 * Str_KMP.c — KMP Pattern Matching Demo
 *
 * Demonstrates the KMP (Knuth-Morris-Pratt) algorithm:
 *   1. Build the LPS (longest proper prefix = suffix) array
 *   2. Search for all occurrences of a pattern in a text
 *   3. Print the LPS array structure (educational)
 *
 * KMP avoids re-scanning characters by using the LPS array to skip ahead
 * when a mismatch occurs. This gives O(n+m) time regardless of pattern
 * or text content — unlike the naive O(n*m) approach.
 */

#include "../StrAlgos.h"

int main(void) {
    const char *text =
        "TCGATCGTACGATCGATCGATCGACTGATCGTAGCTACGATCGTACGATCG";

    const char *patterns[] = {
        "TCGA",      /* Should be found */
        "GATCGT",    /* Should be found (multiple times) */
        "XXXXX",     /* Not present */
        "TCGATCGTACGATCG",  /* Long match at start */
    };
    int nPatterns = sizeof(patterns) / sizeof(patterns[0]);

    printf("=== KMP Pattern Matching Demo ===\n\n");
    printf("Text (%d chars): %s\n\n", (int)strlen(text), text);

    for (int p = 0; p < nPatterns; p++) {
        const char *pat = patterns[p];
        printf("--- Pattern: \"%s\" (len=%d) ---\n", pat, (int)strlen(pat));

        /* Show the LPS array */
        int *next = kmpBuildNext(pat);
        if (!next) { printf("  malloc failed\n\n"); continue; }

        printf("  LPS array: [");
        int m = (int)strlen(pat);
        for (int i = 0; i < m; i++)
            printf("%d%s", next[i], (i < m - 1) ? ", " : "");
        printf("]\n");

        /* Find first occurrence */
        int idx = kmpSearch(text, pat);
        printf("  First match at index: %d\n", idx);

        /* Find ALL occurrences */
        printf("  All occurrences: ");
        int found = 0;
        const char *cur = text;
        while (*cur) {
            idx = kmpSearch(cur, pat);
            if (idx < 0) break;
            printf("%td ", idx + (cur - text));
            found++;
            if (idx + 1 >= (int)strlen(cur)) break;
            cur += idx + 1;
        }
        if (found == 0) printf("(none)");
        printf("  [%d total]\n\n", found);

        free(next);
    }

    printf("=== KMP Demo Complete ===\n");
    return 0;
}
