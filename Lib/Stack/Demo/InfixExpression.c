/**
 * Demo A4: Infix Expression Evaluation
 *
 * Evaluates arithmetic expressions using the classic TWO-STACK algorithm
 * (Dijkstra's shunting-yard). One stack holds OPERANDS (numbers), the
 * other holds OPERATORS (+, -, *, /).
 *
 * Algorithm:
 *   1. Scan the expression left to right.
 *   2. Operand → push onto operand stack.
 *   3. Operator → while the operator on top of the operator stack has
 *      >= precedence, POP and APPLY it (pop two operands, compute, push
 *      result back). Then push the new operator.
 *   4. '(' → push onto operator stack.
 *   5. ')' → pop and apply operators until '(' is found.
 *   6. After scanning, pop and apply all remaining operators.
 *
 * Why two stacks: operands and operators have different semantics.
 * The operator stack enforces precedence and associativity.
 *
 * Supports: +, -, *, /, ( )
 * Limitation: integers only, no unary minus.
 */

#include "../Stack.h"
#include <ctype.h>

static int precedence(char op) {
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

static int applyOp(char op, int a, int b) {
    switch (op) {
    case '+': return a + b;
    case '-': return a - b;
    case '*': return a * b;
    case '/': return a / b;
    default:  return 0;
    }
}

/**
 * @brief Evaluate an integer infix expression, returns the result.
 */
static int evaluate(const char *expr) {
    Stack *operands = stack_create();
    Stack *operators = stack_create();

    int i = 0;
    while (expr[i]) {
        if (expr[i] == ' ') { i++; continue; }

        if (isdigit((unsigned char)expr[i])) {
            /* Parse multi-digit integer */
            int val = 0;
            while (isdigit((unsigned char)expr[i])) {
                val = val * 10 + (expr[i] - '0');
                i++;
            }
            int *vp = (int*)malloc(sizeof(int)); *vp = val;
            stack_push(operands, vp);
            continue;
        }

        if (expr[i] == '(') {
            char *op = (char*)malloc(sizeof(char)); *op = '(';
            stack_push(operators, op);
        } else if (expr[i] == ')') {
            /* Pop and apply until '(' */
            while (!stack_empty(operators)) {
                char *top = (char*)stack_top(operators);
                if (*top == '(') break;
                stack_pop(operators);
                int *bp = (int*)stack_top(operands); stack_pop(operands);
                int *ap = (int*)stack_top(operands); stack_pop(operands);
                int *rp = (int*)malloc(sizeof(int));
                *rp = applyOp(*top, *ap, *bp);
                stack_push(operands, rp);
                free(bp); free(ap); free(top);
            }
            /* Pop '(' */
            if (!stack_empty(operators)) {
                char *lp = (char*)stack_top(operators); stack_pop(operators); free(lp);
            }
        } else {
            /* Operator: pop higher/equal precedence first */
            while (!stack_empty(operators)) {
                char *top = (char*)stack_top(operators);
                if (*top == '(' || precedence(*top) < precedence(expr[i])) break;
                stack_pop(operators);
                int *bp = (int*)stack_top(operands); stack_pop(operands);
                int *ap = (int*)stack_top(operands); stack_pop(operands);
                int *rp = (int*)malloc(sizeof(int));
                *rp = applyOp(*top, *ap, *bp);
                stack_push(operands, rp);
                free(bp); free(ap); free(top);
            }
            char *op = (char*)malloc(sizeof(char)); *op = expr[i];
            stack_push(operators, op);
        }
        i++;
    }

    /* Apply remaining operators */
    while (!stack_empty(operators)) {
        char *op = (char*)stack_top(operators); stack_pop(operators);
        int *bp = (int*)stack_top(operands); stack_pop(operands);
        int *ap = (int*)stack_top(operands); stack_pop(operands);
        int *rp = (int*)malloc(sizeof(int));
        *rp = applyOp(*op, *ap, *bp);
        stack_push(operands, rp);
        free(bp); free(ap); free(op);
    }

    int *result = (int*)stack_top(operands); stack_pop(operands);
    int val = result ? *result : 0;
    free(result);
    stack_destroy(operands);
    stack_destroy(operators);
    return val;
}

int main(void) {
    printf("=== Demo A4: Infix Expression Evaluation ===\n\n");

    const char *tests[] = {
        "3 + 4 * 2",       /* = 11 */
        "(1 + 2) * 3",     /* = 9 */
        "10 - 3 + 2",      /* = 9 (left associative) */
        "(8 - 3) * (4 + 1)", /* = 25 */
        "2 + 3 * 4 - 1",   /* = 13 */
    };

    for (int i = 0; i < 5; i++) {
        printf("  \"%s\" = %d\n", tests[i], evaluate(tests[i]));
    }

    return 0;
}
