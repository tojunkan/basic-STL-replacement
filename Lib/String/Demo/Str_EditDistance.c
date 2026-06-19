/*
 * Str_EditDistance.c — Spell Suggestion via Levenshtein Distance
 *
 * Demonstrates a classic application of edit distance: given a misspelled
 * word, search a small dictionary and suggest the closest words.
 *
 * Also demonstrates the LCS (Longest Common Subsequence) on the same words
 * to show the relationship between edit distance and LCS:
 *   editDistance(a,b) ≈ len(a) + len(b) - 2*lcsLength(a,b)
 *   (when only insert/delete are allowed, no substitution)
 *
 * Uses StringAlgos.h (editDistance + lcsLength + lcsString) independently
 * from the String struct — these algorithms work on plain const char*.
 */

#include "../StrAlgos.h"

static const char *dictionary[] = {
    "algorithm",  "allocate",   "array",      "balance",
    "binary",     "calculate",  "compare",    "compute",
    "container",  "create",     "delete",     "destroy",
    "distance",   "dynamic",    "element",    "function",
    "generate",   "hash",       "index",      "insert",
    "integer",    "library",    "linked",     "memory",
    "module",     "number",     "operation",  "pattern",
    "pointer",    "queue",      "recursive",  "result",
    "search",     "stack",      "string",     "structure",
    "template",   "traverse",   "tree",       "vector",
    NULL
};

int main(void) {
    printf("=== Spell Suggestion via Edit Distance ===\n\n");

    const char *misspellings[] = {
        "algorythm",   /* algorithm */
        "queu",        /* queue */
        "recurssive",  /* recursive */
        "destoy",      /* destroy */
        "travurse",    /* traverse */
        "containner",  /* container */
        "balence",     /* balance */
        "patern",      /* pattern */
    };
    int nTests = sizeof(misspellings) / sizeof(misspellings[0]);

    for (int t = 0; t < nTests; t++) {
        const char *query = misspellings[t];
        printf("Query: \"%s\"\n", query);

        /* Find top 3 closest dictionary words */
        int bestDist[3] = {9999, 9999, 9999};
        const char *bestWord[3] = {NULL, NULL, NULL};

        for (int d = 0; dictionary[d]; d++) {
            int dist = editDistance(query, dictionary[d]);
            if (dist < 0) continue;

            /* Insert into sorted top-3 */
            for (int i = 0; i < 3; i++) {
                if (dist < bestDist[i]) {
                    for (int j = 2; j > i; j--) {
                        bestDist[j] = bestDist[j - 1];
                        bestWord[j] = bestWord[j - 1];
                    }
                    bestDist[i] = dist;
                    bestWord[i] = dictionary[d];
                    break;
                }
            }
        }

        printf("  Suggestions:\n");
        for (int i = 0; i < 3 && bestWord[i]; i++)
            printf("    %d. \"%s\" (distance=%d)\n", i + 1, bestWord[i], bestDist[i]);
        printf("\n");
    }

    /* ======== LCS Demo ======== */
    printf("=== LCS (Longest Common Subsequence) Demo ===\n\n");

    const char *pairs[][2] = {
        {"algorithm", "logarithm"},
        {"container", "containment"},
        {"recursive", "cursive"},
        {"dynamic", "static"},
    };
    int nPairs = sizeof(pairs) / sizeof(pairs[0]);

    for (int i = 0; i < nPairs; i++) {
        const char *a = pairs[i][0];
        const char *b = pairs[i][1];
        int len = lcsLength(a, b);
        char *lcs = lcsString(a, b);

        printf("\"%s\" vs \"%s\"\n", a, b);
        printf("  LCS length: %d\n", len);
        if (lcs) {
            printf("  LCS string: \"%s\"\n", lcs);
            free(lcs);
        }
        printf("  Edit dist:  %d\n", editDistance(a, b));
    }

    printf("\n=== Edit Distance & LCS Demo Complete ===\n");
    return 0;
}
