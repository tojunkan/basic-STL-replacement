/*
 * Hash_FreqCount.c — Word Frequency Counter (Real-World Hash Use Case)
 *
 * Uses hashString + separate chaining to count word frequencies.
 * Algorithm:
 *   1. Tokenize text into words (split by spaces/punctuation)
 *   2. For each word: chainSearch to find existing count pointer
 *   3. If found: (*count)++ (increment in-place)
 *   4. If not found: malloc a new int counter, chainInsert it
 *   5. After processing: print top-10 words by frequency
 *
 * Key pattern: since chainInsert stores void* pointers and we need
 * mutable counters, each value is a heap-allocated int*. The table
 * stores the pointer; we dereference it to increment.
 *
 * Memory ownership: the caller (us) owns the malloc'd int counters.
 * chainDestroy does NOT free user values — we free them ourselves.
 */

#include "../Hash.h"
#include "../ChainHash.h"

#define MAX_UNIQUE 200

static void section(const char *title) {
    printf("\n----- %s -----\n\n", title);
}

static const char *text =
    "The quick brown fox jumps over the lazy dog "
    "the dog barks at the fox and the fox runs away "
    "quick as a fox the brown dog follows the fox "
    "over the hill and under the bridge the fox hides "
    "the lazy dog gives up and goes back to sleep "
    "dog dreams of chasing foxes through the forest "
    "the end of the story but the fox still runs free";

int main(void) {
    section("Word Frequency Counter");

    ChainTable *ch = chainCreate(32, hashString, hashCompareString);
    printf("Processing text (%d characters)...\n\n", (int)strlen(text));

    char *textCopy = (char*)malloc(strlen(text) + 1);
    strcpy(textCopy, text);

    int totalWords = 0, uniqueCount = 0;
    int *counters[MAX_UNIQUE];
    char *uniqueWords[MAX_UNIQUE];

    char *word = strtok(textCopy, " .?!,;:-\"\n\t");
    while (word) {
        totalWords++;
        for (char *p = word; *p; p++)
            if (*p >= 'A' && *p <= 'Z') *p += ('a' - 'A');

        int *cntPtr = (int*)chainSearch(ch, word);
        if (cntPtr) {
            (*cntPtr)++;
        } else {
            int *newCnt = (int*)malloc(sizeof(int));
            if (!newCnt) { fprintf(stderr, "malloc failed\n"); free(textCopy); chainDestroy(ch); return 1; }
            *newCnt = 1;
            chainInsert(ch, word, newCnt);
            if (uniqueCount < MAX_UNIQUE) {
                counters[uniqueCount] = newCnt;
                uniqueWords[uniqueCount] = word;
            }
            uniqueCount++;
        }
        word = strtok(NULL, " .?!,;:-\"\n\t");
    }

    printf("Total words: %d, Unique words: %d\n", totalWords, uniqueCount);
    chainPrintStats(ch);

    section("Top Words by Frequency");
    printf("%-4s %-20s %s\n", "Rank", "Word", "Count");
    printf("%-4s %-20s %s\n", "----", "----", "-----");

    int n = uniqueCount;
    for (int i = 0; i < n - 1; i++) {
        int best = i;
        for (int j = i + 1; j < n; j++)
            if (counters[j] && counters[best] && *counters[j] > *counters[best])
                best = j;
        if (best != i) {
            int *tmpC = counters[i]; counters[i] = counters[best]; counters[best] = tmpC;
            char *tmpW = uniqueWords[i]; uniqueWords[i] = uniqueWords[best]; uniqueWords[best] = tmpW;
        }
    }

    int top = (n < 10) ? n : 10;
    for (int i = 0; i < top; i++)
        printf("%-4d %-20s %d\n", i + 1, uniqueWords[i], *counters[i]);

    for (int i = 0; i < n; i++) free(counters[i]);
    chainDestroy(ch);
    free(textCopy);

    printf("\n(All memory freed — no leaks)\n");
    return 0;
}
