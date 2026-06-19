/**
 * Demo A1: Simulating Recursion with an Explicit Stack
 *
 * Shows how depth-first search (traditionally done via recursion) can be
 * implemented using an explicit Stack from Lib/Stack. This avoids the
 * system call stack limit, allowing deeper searches without overflow.
 *
 * Concrete example: generate all binary strings of length N.
 *
 * Recursive version (for reference):
 *   void generate(char *buf, int pos, int N) {
 *       if (pos == N) { print(buf); return; }
 *       buf[pos] = '0'; generate(buf, pos+1, N);
 *       buf[pos] = '1'; generate(buf, pos+1, N);
 *   }
 *
 * Stack-based version:
 *   Instead of recursive calls, push "frames" onto an explicit stack.
 *   Each frame = { buffer, position, choice } where "choice" is the
 *   next character to try (0 → try '0', 1 → try '1', 2 → done/backtrack).
 *   The loop pops a frame, applies the next choice, pushes updated frames.
 *
 * This correctly handles backtracking because each frame explicitly tracks
 * which choice to try next — unlike the previous buggy version which
 * always restarted from '0' after backtracking.
 */

#include "../Stack.h"
#include <string.h>

/* Each stack frame captures the full state of one recursion level */
typedef struct {
    char *buf;       /* String buffer (shared across frames, not freed by frame) */
    int pos;         /* Current write position in buf */
    int choice;      /* 0=trying '0', 1=trying '1', 2=done */
    int maxLen;      /* Target string length */
} StackFrame;

/* Push a frame: try writing choice at position pos */
static void pushFrame(Stack *s, char *buf, int pos, int choice, int maxLen) {
    StackFrame *frame = (StackFrame*)malloc(sizeof(StackFrame));
    frame->buf = buf;
    frame->pos = pos;
    frame->choice = choice;
    frame->maxLen = maxLen;
    stack_push(s, (void*)frame);
}

/**
 * @brief Generate all binary strings of length N using an explicit stack
 *
 * Algorithm:
 *   1. Start with frame (pos=0, choice=0) on the stack.
 *   2. Pop the top frame. If choice == 2, this branch is done — go to next.
 *   3. Write buf[pos] = '0' or '1' based on choice.
 *   4. Push an *updated* frame with choice+1 (to try the other value later).
 *   5. If pos+1 < maxLen, push a new frame for the next position.
 *   6. If pos+1 == maxLen, we have a complete string — output it.
 *   7. Repeat until stack empty.
 *
 * This directly mirrors what the recursive call stack does:
 *   Call → push, Return → pop, Next sibling → choice++
 */
static void generateBinaryStrings(int N) {
    char *buf = (char*)malloc(N + 1);
    buf[N] = '\0';

    Stack *s = stack_create();

    /* Start with position 0, choice 0 (meaning: try '0' next) */
    pushFrame(s, buf, 0, 0, N);

    while (!stack_empty(s)) {
        StackFrame *frame = (StackFrame*)stack_top(s); stack_pop(s);

        /* choice == 2 means both '0' and '1' have been tried — backtrack */
        if (frame->choice >= 2) {
            free(frame);
            continue;
        }

        /* Write the current choice to the buffer */
        buf[frame->pos] = (frame->choice == 0) ? '0' : '1';

        /*
         * Push the "next sibling" frame — when we backtrack to this level,
         * we'll try choice=1 (i.e., '1') after trying choice=0 ('0').
         */
        pushFrame(s, buf, frame->pos, frame->choice + 1, N);
        free(frame);

        if (frame->pos + 1 == N) {
            /* Complete string: output it */
            printf("  %s\n", buf);
        } else {
            /* Go deeper: push a new frame for the next position */
            pushFrame(s, buf, frame->pos + 1, 0, N);
        }
    }

    stack_destroy(s);
    free(buf);
}

int main(void) {
    printf("=== Demo A1: Recursion → Stack ===\n\n");

    int N = 3;
    printf("All binary strings of length %d (stack-based DFS):\n", N);
    generateBinaryStrings(N);

    printf("\nAll 2^%d = %d strings generated using an explicit stack —\n", N, 1 << N);
    printf("no recursion, no system call stack involved.\n");
    return 0;
}
