#ifndef STACK_H
#define STACK_H

#include <stdio.h>
#include <stdlib.h>

typedef struct StackNode {
    void             *data;
    struct StackNode *next;
} StackNode;

typedef struct {
    StackNode *top;
    int        size;
} Stack;

Stack* stack_create(void);
void   stack_destroy(Stack *s);
void*  stack_top(const Stack *s);
int    stack_size(const Stack *s);
int    stack_empty(const Stack *s);
void   stack_push(Stack *s, void *data);
void   stack_pop(Stack *s);
void   stack_swap(Stack *a, Stack *b);

#endif
