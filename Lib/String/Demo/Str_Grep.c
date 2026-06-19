/*
 * Str_Grep.c — Mini Grep (Combined String API Demo)
 *
 * Combines String.h and StringAlgos.h to implement a simple grep-like
 * utility that searches for a pattern across multiple lines of text.
 *
 * Demonstrates:
 *   - String struct for line-by-line processing
 *   - KMP for pattern matching within each line
 *   - strSplit for tokenizing lines
 *   - strFind / strAppend for result formatting
 *
 * This is a real-world integration demo showing how the String struct
 * and the algorithm library work together.
 */

#include "../Str.h"
#include "../StrAlgos.h"

/* Hardcoded "file" content to search through */
static const char *sampleText =
    "The quick brown fox\n"
    "jumps over the lazy dog\n"
    "the dog barks at the fox\n"
    "and the fox runs away\n"
    "quick as a fox the brown dog\n"
    "follows the fox over the hill\n"
    "and under the bridge\n"
    "the fox hides in the shadows\n"
    "the lazy dog gives up\n"
    "and goes back to sleep peacefully\n"
    "dog dreams of chasing foxes\n"
    "through the dark forest\n"
    "the end of the chase\n"
    "but the fox still runs free\n";

int main(void) {
    printf("=== Mini Grep Demo ===\n\n");

    printf("Text to search (%d bytes):\n", (int)strlen(sampleText));
    printf("----\n%s----\n\n", sampleText);

    /* Patterns to search for */
    const char *patterns[] = {"fox", "dog", "the", "lazy"};
    int nPatterns = sizeof(patterns) / sizeof(patterns[0]);

    for (int p = 0; p < nPatterns; p++) {
        const char *pat = patterns[p];
        printf("--- Searching for: \"%s\" ---\n", pat);

        /* Split text into lines, search each line */
        String *all = string_create(sampleText);
        int lineCount = 0;
        char **lines = string_split(all, "\n", &lineCount);

        int matchCount = 0;
        for (int i = 0; i < lineCount; i++) {
            int idx = kmpSearch(lines[i], pat);
            if (idx >= 0) {
                matchCount++;
                printf("  Line %2d (col %2d): %s\n", i + 1, idx + 1, lines[i]);

                /* Count all occurrences in this line */
                int count = 0, subLen = (int)strlen(pat);
                const char *cur = lines[i];
                while ((cur = strstr(cur, pat))) {
                    count++;
                    cur += subLen;
                }
                if (count > 1)
                    printf("           (%d occurrences in this line)\n", count);
            }
        }

        printf("  Total: %d lines matched\n\n", matchCount);

        /* Cleanup */
        for (int i = 0; i < lineCount; i++) free(lines[i]);
        free(lines);
        string_destroy(all);
    }

    /* ======== Bonus: word frequency analysis ======== */
    printf("--- Word Frequency (top 5) ---\n");

    String *text = string_create(sampleText);
    String *singleLine = string_replace(string_copy(text), "\n", " ");

    int wc = 0;
    char **words = string_split(singleLine, " ", &wc);

    /* Count frequencies with a simple O(n²) tally */
    typedef struct { char *word; int count; } WCount;
    WCount *freq = (WCount*)calloc((size_t)wc, sizeof(WCount));
    int uniqueW = 0;

    for (int i = 0; i < wc; i++) {
        if (words[i][0] == '\0') continue;
        int found = 0;
        for (int j = 0; j < uniqueW; j++) {
            if (strcmp(freq[j].word, words[i]) == 0) {
                freq[j].count++;
                found = 1;
                break;
            }
        }
        if (!found) {
            freq[uniqueW].word = words[i];
            freq[uniqueW].count = 1;
            uniqueW++;
        }
    }

    /* Sort by count descending and print top 5 */
    for (int i = 0; i < uniqueW - 1; i++) {
        int best = i;
        for (int j = i + 1; j < uniqueW; j++)
            if (freq[j].count > freq[best].count) best = j;
        if (best != i) { WCount t = freq[i]; freq[i] = freq[best]; freq[best] = t; }
    }

    int top = (uniqueW < 5) ? uniqueW : 5;
    for (int i = 0; i < top; i++)
        printf("  %2d. \"%s\" — %d times\n", i + 1, freq[i].word, freq[i].count);

    /* Cleanup */
    free(freq);
    for (int i = 0; i < wc; i++) free(words[i]);
    free(words);
    string_destroy(singleLine);
    string_destroy(text);

    printf("\n=== Mini Grep Demo Complete ===\n");
    return 0;
}
