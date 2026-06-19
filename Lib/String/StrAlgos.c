#include "StrAlgos.h"
#include <assert.h>

/* ========================================================================
   KMP — Knuth-Morris-Pratt String Matching
   ======================================================================== */

int* kmpBuildNext(const char *pattern) {
    assert(pattern != NULL);
    int m = (int)strlen(pattern);
    int *next = (int*)malloc((size_t)m * sizeof(int));
    if (!next) {
        fprintf(stderr, "Error: kmpBuildNext: malloc failed for next array\n");
        return NULL;
    }
    if (m == 0) return next;

    next[0] = 0;
    int k = 0;  /* Length of current matching prefix-suffix */
    for (int i = 1; i < m; i++) {
        /*
         * Phase 1 (fallback): while pattern[i] doesn't match pattern[k],
         * backtrack k to next[k-1]. This uses the LPS knowledge already
         * computed for the prefix to skip redundant comparisons.
         *
         * Phase 2 (extend): if pattern[i] == pattern[k], extend the
         * matching prefix-suffix by 1.
         */
        while (k > 0 && pattern[i] != pattern[k])
            k = next[k - 1];
        if (pattern[i] == pattern[k])
            k++;
        next[i] = k;
    }
    return next;
}

int kmpSearch(const char *text, const char *pattern) {
    assert(text != NULL && pattern != NULL);
    int n = (int)strlen(text);
    int m = (int)strlen(pattern);
    if (m == 0) return 0;
    if (n < m) return -1;

    int *next = kmpBuildNext(pattern);
    if (!next) return -1;

    int result = -1;
    int j = 0;  /* Position in pattern */
    for (int i = 0; i < n; i++) {
        while (j > 0 && text[i] != pattern[j])
            j = next[j - 1];
        if (text[i] == pattern[j])
            j++;
        if (j == m) {
            result = i - m + 1;
            break;
        }
    }
    free(next);
    return result;
}

/* ========================================================================
   Rabin-Karp — Rolling-Hash String Matching
   ======================================================================== */

/*
 * Polynomial rolling hash: H(s[0..k-1]) = (s[0]*B^(k-1) + ... + s[k-1]) mod P
 * We use a single 64-bit modulus for simplicity (no multi-mod trick).
 * Collision probability is ~1/P; with P near 2^63 this is negligible.
 */
#define RK_BASE   131
#define RK_MOD    0x7FFFFFFFFFFFFFFFULL  /* 2^63 - 1, a Mersenne prime */

int rkSearch(const char *text, const char *pattern) {
    assert(text != NULL && pattern != NULL);
    int n = (int)strlen(text);
    int m = (int)strlen(pattern);
    if (m == 0) return 0;
    if (n < m) return -1;

    /* Compute pattern hash and the highest base power B^(m-1) mod P */
    unsigned long long patHash = 0, textHash = 0, powB = 1;
    for (int i = 0; i < m; i++) {
        patHash  = (patHash  * RK_BASE + (unsigned char)pattern[i]) % RK_MOD;
        textHash = (textHash * RK_BASE + (unsigned char)text[i])   % RK_MOD;
        if (i < m - 1) powB = (powB * RK_BASE) % RK_MOD;
    }

    /* Slide the window */
    for (int i = 0; i <= n - m; i++) {
        if (patHash == textHash) {
            /* Verify (hash match may be a false positive) */
            if (strncmp(text + i, pattern, (size_t)m) == 0)
                return i;
        }
        if (i < n - m) {
            /* Roll: remove text[i], add text[i+m] */
            textHash = (textHash + RK_MOD -
                        ((unsigned char)text[i] * powB) % RK_MOD) % RK_MOD;
            textHash = (textHash * RK_BASE + (unsigned char)text[i + m]) % RK_MOD;
        }
    }
    return -1;
}

/* ========================================================================
   Edit Distance — Levenshtein (Dynamic Programming)
   ======================================================================== */

int editDistance(const char *a, const char *b) {
    assert(a != NULL && b != NULL);
    int n = (int)strlen(a);
    int m = (int)strlen(b);

    /* Space optimization: only need two rows of the DP table */
    int *prev = (int*)malloc((size_t)(m + 1) * sizeof(int));
    int *curr = (int*)malloc((size_t)(m + 1) * sizeof(int));
    if (!prev || !curr) {
        fprintf(stderr, "Error: editDistance: malloc failed\n");
        free(prev); free(curr);
        return -1;
    }

    /* Base case: transforming empty string to b[0..j] = j inserts */
    for (int j = 0; j <= m; j++) prev[j] = j;

    for (int i = 1; i <= n; i++) {
        curr[0] = i;  /* Transforming a[0..i-1] to empty = i deletes */
        for (int j = 1; j <= m; j++) {
            int cost = (a[i - 1] == b[j - 1]) ? 0 : 1;
            int del  = prev[j] + 1;           /* Delete  a[i-1] */
            int ins  = curr[j - 1] + 1;       /* Insert  b[j-1] */
            int sub  = prev[j - 1] + cost;    /* Substitute (or keep) */
            curr[j] = del;
            if (ins < curr[j]) curr[j] = ins;
            if (sub < curr[j]) curr[j] = sub;
        }
        /* Swap rows */
        int *tmp = prev; prev = curr; curr = tmp;
    }

    int result = prev[m];
    free(prev); free(curr);
    return result;
}

/* ========================================================================
   LCS — Longest Common Subsequence (Dynamic Programming)
   ======================================================================== */

int lcsLength(const char *a, const char *b) {
    assert(a != NULL && b != NULL);
    int n = (int)strlen(a);
    int m = (int)strlen(b);

    int *prev = (int*)calloc((size_t)(m + 1), sizeof(int));
    int *curr = (int*)malloc((size_t)(m + 1) * sizeof(int));
    if (!prev || !curr) {
        fprintf(stderr, "Error: lcsLength: malloc failed\n");
        free(prev); free(curr);
        return -1;
    }

    for (int i = 1; i <= n; i++) {
        curr[0] = 0;
        for (int j = 1; j <= m; j++) {
            if (a[i - 1] == b[j - 1])
                curr[j] = prev[j - 1] + 1;
            else
                curr[j] = (prev[j] > curr[j - 1]) ? prev[j] : curr[j - 1];
        }
        int *tmp = prev; prev = curr; curr = tmp;
    }

    int result = prev[m];
    free(prev); free(curr);
    return result;
}

char* lcsString(const char *a, const char *b) {
    assert(a != NULL && b != NULL);
    int n = (int)strlen(a);
    int m = (int)strlen(b);
    if (n == 0 || m == 0) {
        char *empty = (char*)malloc(1);
        if (empty) empty[0] = '\0';
        return empty;
    }

    /* Full DP table for backtracking (space not optimized here) */
    int **dp = (int**)malloc((size_t)(n + 1) * sizeof(int*));
    if (!dp) { fprintf(stderr, "Error: lcsString: malloc failed\n"); return NULL; }
    for (int i = 0; i <= n; i++) {
        dp[i] = (int*)calloc((size_t)(m + 1), sizeof(int));
        if (!dp[i]) {
            for (int k = 0; k < i; k++) free(dp[k]);
            free(dp);
            return NULL;
        }
    }

    /* Fill DP table */
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (a[i - 1] == b[j - 1])
                dp[i][j] = dp[i - 1][j - 1] + 1;
            else
                dp[i][j] = (dp[i - 1][j] > dp[i][j - 1]) ? dp[i - 1][j] : dp[i][j - 1];
        }
    }

    /* Backtrack to build the LCS string */
    int len = dp[n][m];
    char *result = (char*)malloc((size_t)(len + 1));
    if (!result) {
        fprintf(stderr, "Error: lcsString: malloc failed for result\n");
        for (int i = 0; i <= n; i++) free(dp[i]);
        free(dp);
        return NULL;
    }
    result[len] = '\0';

    int i = n, j = m, pos = len - 1;
    while (i > 0 && j > 0) {
        if (a[i - 1] == b[j - 1]) {
            result[pos--] = a[i - 1];
            i--; j--;
        } else if (dp[i - 1][j] > dp[i][j - 1]) {
            i--;
        } else {
            j--;
        }
    }

    for (i = 0; i <= n; i++) free(dp[i]);
    free(dp);
    return result;
}
