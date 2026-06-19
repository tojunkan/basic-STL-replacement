/**
 * Demo B2: Monotonic Queue — Sliding Window Maximum
 *
 * Classic O(n) problem. Given an array and window size k, for each
 * sliding window position, find the MAXIMUM within the window.
 *
 * Algorithm — Monotonic Deque:
 *   Maintain a deque of INDICES, storing them in DECREASING value order.
 *   For each new element arr[i]:
 *     1. Remove from FRONT: indices that are outside the current window
 *        (i.e., index <= i - k). They can no longer be max.
 *     2. Remove from BACK: indices whose values are <= arr[i]. These
 *        values are smaller AND older — they can NEVER be the maximum
 *        going forward (arr[i] will "shadow" them).
 *     3. Push i at back.
 *     4. The front element is the index of the max for window ending at i.
 *
 * Why O(n): each element is pushed and popped at most once.
 *
 * Since the project's Queue library only supports front-queue_pop and
 * back-queue_push, we implement a minimal Deque inline for this demo.
 *
 * Example: arr = [1, 3, -1, -3, 5, 3, 6, 7], k = 3
 *   Output:  [3, 3, 5, 5, 6, 7]
 */

#include <stdio.h>
#include <stdlib.h>

/* ---------- Mini Deque (double-ended) for this demo ---------- */
typedef struct DQNode {
    int index;
    struct DQNode *next;
    struct DQNode *prev;
} DQNode;

typedef struct {
    DQNode *front;
    DQNode *rear;
} Deque;

static Deque* dqCreate(void) {
    Deque *dq = (Deque*)malloc(sizeof(Deque));
    dq->front = dq->rear = NULL;
    return dq;
}
static void dqPushBack(Deque *dq, int idx) {
    DQNode *n = (DQNode*)malloc(sizeof(DQNode));
    n->index = idx; n->next = NULL; n->prev = dq->rear;
    if (dq->rear) dq->rear->next = n; else dq->front = n;
    dq->rear = n;
}
static int dqFront(Deque *dq) { return dq->front->index; }
static void dqPopFront(Deque *dq) {
    DQNode *t = dq->front;
    dq->front = t->next;
    if (dq->front) dq->front->prev = NULL; else dq->rear = NULL;
    free(t);
}
static void dqPopBack(Deque *dq) {
    DQNode *t = dq->rear;
    dq->rear = t->prev;
    if (dq->rear) dq->rear->next = NULL; else dq->front = NULL;
    free(t);
}
static int dqEmpty(Deque *dq) { return !dq->front; }
static void dqFree(Deque *dq) {
    while (!dqEmpty(dq)) dqPopFront(dq);
    free(dq);
}

int main(void) {
    printf("=== Demo B2: Monotonic Queue — Sliding Window Maximum ===\n\n");

    int arr[] = {1, 3, -1, -3, 5, 3, 6, 7};
    int n = sizeof(arr) / sizeof(arr[0]);
    int k = 3;

    printf("Array: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\nWindow size: k = %d\n\n", k);

    Deque *dq = dqCreate();

    printf("Window maxima (O(n) monotonic deque):\n");
    for (int i = 0; i < n; i++) {
        /* Step 1: Remove indices outside current window from FRONT */
        while (!dqEmpty(dq) && dqFront(dq) <= i - k) {
            dqPopFront(dq);
        }

        /* Step 2: Remove from BACK all indices with values <= arr[i]
         * (they are shadowed by the current larger/equal value) */
        while (!dqEmpty(dq) && arr[dq->rear->index] <= arr[i]) {
            dqPopBack(dq);
        }

        /* Step 3: Push current index at back */
        dqPushBack(dq, i);

        /* Step 4: Front is the max for current window */
        if (i >= k - 1) {
            printf("  Window [%d..%d]: %d\n", i - k + 1, i, arr[dqFront(dq)]);
        }
    }

    dqFree(dq);
    return 0;
}
