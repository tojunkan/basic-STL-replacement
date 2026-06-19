/**
 * Demo A2: Monotonic Stack — Next Greater Element
 *
 * Classic O(n) monotonic stack problem. Given an array, for each element
 * find the first element to its RIGHT that is GREATER than it.
 * If no such element exists, output -1.
 *
 * Algorithm: Maintain a stack of INDICES whose "next greater" hasn't
 * been found yet. The stack is monotonically DECREASING in values.
 * For each new element:
 *   - While stack is not empty AND current value > value at stack top,
 *     pop and record current as the answer for that index.
 *   - Push current index onto stack.
 *
 * Why O(n): Each element is pushed once and popped at most once.
 *
 * Example: [2, 1, 5, 3, 4, 7]
 *   Output: [5, 5, 7, 4, 7, -1]
 */

#include "../Stack.h"

int main(void) {
    printf("=== Demo A2: Monotonic Stack — Next Greater Element ===\n\n");

    int arr[] = {2, 1, 5, 3, 4, 7};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Input array: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n\n");

    int result[6];
    for (int i = 0; i < n; i++) result[i] = -1;

    Stack *s = stack_create();

    for (int i = 0; i < n; i++) {
        /*
         * Pop all indices whose value is less than current arr[i].
         * For each popped index, arr[i] is the next greater element.
         */
        while (!stack_empty(s)) {
            int *topIdx = (int*)stack_top(s);
            if (arr[*topIdx] < arr[i]) {
                stack_pop(s);
                result[*topIdx] = arr[i];
            } else {
                break;  /* Stack is monotonic decreasing — stop when larger found */
            }
        }
        /* Push current index (stored as int on stack via casting) */
        int *idx = (int*)malloc(sizeof(int));
        *idx = i;
        stack_push(s, idx);
    }

    /* Remaining indices have no greater element to their right */
    while (!stack_empty(s)) {
        int *idx = (int*)stack_top(s); stack_pop(s);
        free(idx);
    }

    printf("Next greater elements:\n  ");
    for (int i = 0; i < n; i++) printf("%d ", result[i]);
    printf("\n");

    stack_destroy(s);
    return 0;
}
