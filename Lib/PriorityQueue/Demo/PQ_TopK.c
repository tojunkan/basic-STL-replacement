/*
 * PQ_TopK.c — top-K problem using a min-heap
 *
 * To find the K largest elements in a stream, maintain a min-heap of size K.
 * When a new element is larger than the heap's minimum, pop the minimum
 * and push the new element. At the end, the heap contains the K largest.
 *
 * This is O(N log K) instead of O(N log N) for full sorting.
 */

#define ELEMENT_TYPE int
#include "../PriorityQueue.h"

static int min_cmp(int a, int b) { return b - a; }

int main(void) {
    printf("=== Top-K via Min-Heap ===\n\n");
    int stream[] = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 8, 9, 4, 7, 1, 0, 8, 5, 2, 6};
    int N = 20, K = 5;

    printf("Stream (%d numbers): ", N);
    for (int i = 0; i < N; i++) printf("%d ", stream[i]);
    printf("\nFind top K=%d\n\n", K);

    PriorityQueue *pq = pq_create(min_cmp);  /* min-heap of size K */

    for (int i = 0; i < N; i++) {
        if (pq_size(pq) < K) {
            pq_push(pq, stream[i]);
            printf("  push(%d) → heap size=%d\n", stream[i], pq_size(pq));
        } else if (stream[i] > pq_top(pq)) {
            printf("  replace %d → %d\n", pq_top(pq), stream[i]);
            pq_pop(pq);
            pq_push(pq, stream[i]);
        }
    }

    /* Extract top K (in ascending order via min-heap pops) */
    int result[5], idx = K - 1;
    while (!pq_empty(pq)) { result[idx--] = pq_top(pq); pq_pop(pq); }

    printf("\nTop %d (descending): ", K);
    for (int i = 0; i < K; i++) printf("%d ", result[i]);
    printf("\n");

    pq_destroy(pq);
    printf("\n=== Top-K complete ===\n");
    return 0;
}
