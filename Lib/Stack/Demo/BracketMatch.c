/**
 * Demo A3: Bracket Matching
 *
 * Uses a stack to validate whether a string of parentheses is properly
 * balanced. Supports three bracket types: (), [], {}.
 *
 * Algorithm:
 *   - On opening bracket: push onto stack.
 *   - On closing bracket: pop stack — the popped bracket must be the
 *     matching opening bracket for the closing one.
 *   - After processing all characters, the stack must be empty.
 *
 * Why stack: brackets must match in LIFO order (most recently opened
 * must be closed first), which is exactly stack semantics.
 */

#include "../Stack.h"

static int isOpening(char c)  { return c == '(' || c == '[' || c == '{'; }
static int isClosing(char c)  { return c == ')' || c == ']' || c == '}'; }
static char getMatch(char c) {
    if (c == ')') return '(';
    if (c == ']') return '[';
    if (c == '}') return '{';
    return 0;
}

/**
 * @brief Validate bracket string, returns 1 if balanced, 0 otherwise.
 */
static int checkBrackets(const char *expr) {
    Stack *s = stack_create();
    if (!s) return 0;

    for (int i = 0; expr[i]; i++) {
        char c = expr[i];
        if (isOpening(c)) {
            char *ch = (char*)malloc(sizeof(char));
            *ch = c;
            stack_push(s, ch);
        } else if (isClosing(c)) {
            if (stack_empty(s)) { stack_destroy(s); return 0; }
            char *top = (char*)stack_top(s); stack_pop(s);
            char expected = getMatch(c);
            if (*top != expected) { free(top); stack_destroy(s); return 0; }
            free(top);
        }
    }

    int balanced = stack_empty(s);
    stack_destroy(s);
    return balanced;
}

int main(void) {
    printf("=== Demo A3: Bracket Matching ===\n\n");

    const char *tests[] = {
        "()",            /* balanced */
        "([]){}",        /* balanced */
        "([)]",          /* NOT balanced — crossing brackets */
        "((()))",        /* balanced */
        "(()",           /* NOT balanced — unclosed */
        "{[()]}",        /* balanced */
    };

    for (int i = 0; i < 6; i++) {
        printf("  \"%s\" → %s\n", tests[i],
               checkBrackets(tests[i]) ? "BALANCED" : "NOT BALANCED");
    }

    return 0;
}
