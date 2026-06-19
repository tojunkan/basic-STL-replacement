#include "Stack.h"
#include <assert.h>

Stack* stack_create(void) {
    Stack *s = (Stack*)malloc(sizeof(Stack));
    if (!s) { fprintf(stderr, "Error: stack_create: malloc failed\n"); return NULL; }
    s->top = NULL;
    s->size = 0;
    return s;
}

void stack_destroy(Stack *s) {
    if (!s) return;
    while (s->top) {
        StackNode *t = s->top;
        s->top = s->top->next;
        free(t);
    }
    free(s);
}

void* stack_top(const Stack *s) {
    assert(s != NULL);
    return s->top ? s->top->data : NULL;
}

int stack_size(const Stack *s) { return s ? s->size : 0; }
int stack_empty(const Stack *s) { return s ? (s->size == 0) : 1; }

void stack_push(Stack *s, void *data) {
    assert(s != NULL);
    StackNode *node = (StackNode*)malloc(sizeof(StackNode));
    if (!node) { fprintf(stderr, "Error: stack_push: malloc failed\n"); return; }
    node->data = data;
    node->next = s->top;
    s->top = node;
    s->size++;
}

void stack_pop(Stack *s) {
    assert(s != NULL && s->size > 0);
    StackNode *t = s->top;
    s->top = s->top->next;
    free(t);
    s->size--;
}

void stack_swap(Stack *a, Stack *b) {
    assert(a != NULL && b != NULL);
    Stack t = *a; *a = *b; *b = t;
}
