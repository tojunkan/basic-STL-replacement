/**
 * Demo B4: Two-Stack Queue
 *
 * Implements a Queue using TWO Stacks, inspired by the existing
 * Queue/QueueSimulation(Stack).c in the project.
 *
 * Architecture:
 *   Stack `in`  — for queue_push (push here)
 *   Stack `out` — for queue_pop (pop from here)
 *
 * Algorithm:
 *   queue_push(x): push onto `in` stack. O(1).
 *   queue_pop():  if `out` is empty, POP ALL elements from `in` and
 *               PUSH them onto `out` (this reverses the order, which
 *               is exactly what turns LIFO into FIFO). Then pop from
 *               `out`. Amortized O(1).
 *
 * Why it works: The "flip" operation (in → out) reverses the order.
 *   Elements pushed as [1, 2, 3] onto `in` (3 on top)
 *   get flipped to `out` as [3, 2, 1] (1 on top)
 *   so 1 (oldest) is queue_popd first — FIFO behavior.
 *
 * Amortized analysis: each element is pushed twice and popped twice
 * (once per stack), so total work is O(n) for n operations.
 */

#include "../../Stack/Stack.h"

typedef struct {
    Stack *in;
    Stack *out;
} TwoStackQueue;

static TwoStackQueue* tsqCreate(void) {
    TwoStackQueue *q = (TwoStackQueue*)malloc(sizeof(TwoStackQueue));
    q->in = stack_create();
    q->out = stack_create();
    return q;
}

static void tsqEnqueue(TwoStackQueue *q, int val) {
    int *p = (int*)malloc(sizeof(int));
    *p = val;
    stack_push(q->in, p);
    printf("    queue_push(%d)\n", val);
}

static int tsqDequeue(TwoStackQueue *q) {
    /* If out stack is empty, flip all from in to out */
    if (stack_empty(q->out)) {
        while (!stack_empty(q->in)) {
            int *vp = (int*)stack_top(q->in); stack_pop(q->in);
            stack_push(q->out, vp);
        }
    }
    if (stack_empty(q->out)) return -1;
    int *vp = (int*)stack_top(q->out); stack_pop(q->out);
    int val = *vp;
    free(vp);
    return val;
}

static void tsqFree(TwoStackQueue *q) {
    while (!stack_empty(q->in))  { int *p = (int*)stack_top(q->in); stack_pop(q->in); free(p); }
    while (!stack_empty(q->out)) { int *p = (int*)stack_top(q->out); stack_pop(q->out); free(p); }
    stack_destroy(q->in);
    stack_destroy(q->out);
    free(q);
}

int main(void) {
    printf("=== Demo B4: Two-Stack Queue ===\n\n");

    TwoStackQueue *q = tsqCreate();

    printf("Operations:\n");
    tsqEnqueue(q, 10);
    tsqEnqueue(q, 20);
    tsqEnqueue(q, 30);
    printf("    queue_pop() → %d\n", tsqDequeue(q));
    tsqEnqueue(q, 40);
    printf("    queue_pop() → %d\n", tsqDequeue(q));
    printf("    queue_pop() → %d\n", tsqDequeue(q));
    printf("    queue_pop() → %d\n\n", tsqDequeue(q));

    printf("Expected output order: 10, 20, 30, 40 (FIFO from two LIFO stacks)\n");

    tsqFree(q);
    return 0;
}
