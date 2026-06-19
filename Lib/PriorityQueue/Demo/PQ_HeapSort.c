/*
 * PQ_HeapSort.c — heap sort via PriorityQueue
 *
 * Pushes all elements into a max-heap, then pops them in descending order.
 * For ascending order, use a min-heap (cmp returns b - a).
 */

#define ELEMENT_TYPE int
#include "../PriorityQueue.h"

static int max_cmp(int a, int b) { return a - b; }   /* max heap */
static int min_cmp(int a, int b) { return b - a; }   /* min heap */

int main(void) {
    printf("=== Heap Sort via PriorityQueue ===\n\n");
    int data[] = {42, 13, 7, 99, 23, 5, 67, 38, 55, 91};

    /* Max heap → descending order */
    PriorityQueue *pq = pq_create(max_cmp);
    for (int i = 0; i < 10; i++) pq_push(pq, data[i]);

    printf("Descending (max-heap): ");
    while (!pq_empty(pq)) { printf("%d ", pq_top(pq)); pq_pop(pq); }
    printf("\n");
    pq_destroy(pq);

    /* Min heap → ascending order */
    pq = pq_create(min_cmp);
    for (int i = 0; i < 10; i++) pq_push(pq, data[i]);

    printf("Ascending (min-heap):  ");
    while (!pq_empty(pq)) { printf("%d ", pq_top(pq)); pq_pop(pq); }
    printf("\n\n");

    pq_destroy(pq);
    printf("=== Heap Sort complete ===\n");
    return 0;
}
