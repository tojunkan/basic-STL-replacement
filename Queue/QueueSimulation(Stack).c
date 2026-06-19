#include<stdio.h>
#include<stdlib.h>

typedef int Type;

typedef struct {
    Type *data;
    int capacity;
    int top;
}Stack;

void destroy_stack(Stack *s)
{
    free(s->data);
    free(s);
}

Stack *build_stack(int capacity)
{
    Stack *s = (Stack *)malloc(sizeof(Stack));
    if(!s)return NULL;
    s->data = (Type *)malloc(sizeof(Type) * capacity);
    if(!s->data)
    {
        destroy_stack(s);
        return NULL;
    }
    s->capacity = capacity;
    s->top = 0;
    return s;
}

inline int empty_stack(Stack *s){return s->top <= 0;}
inline int full_stack(Stack *s){return s->top >= s->capacity;}
int push_stack(Stack *s, Type x)
{
    if(full_stack(s))return 0;
    s->data[s->top++] = x;
    return 1;
}

int pop_stack(Stack *s, Type *ret_val)
{
    if(empty_stack(s))return 0;
    *ret_val = s->data[--s->top];
    return 1;
}

typedef struct{
    Stack *front;
    Stack *rear;
    int capacity;
}Queue;

void destroy_queue(Queue *q)
{
    destroy_stack(q->front);
    destroy_stack(q->rear);
    free(q);
}

Queue *build_queue(int capacity)
{
    Queue *q = (Queue *)malloc(sizeof(Queue));
    if(!q)return NULL;
    q->front = build_stack(capacity);
    q->rear = build_stack(capacity);
    if(!q->front || !q->rear)
    {
        destroy_queue(q);
        return NULL;
    }
    q->capacity = capacity;
    return q;
}

inline int empty_queue(Queue *q){return empty_stack(q->front)&& empty_stack(q->rear);}

int push_queue(Queue *q, Type x)
{
    if(full_stack(q->rear))return 0;
    push_stack(q->rear, x);

    return 1;
}

int pop_queue(Queue *q, Type *ret_val)
{
    if(empty_queue(q))return 0;
    if(!empty_stack(q->front))return pop_stack(q->front, ret_val);
    Type val;
    while(!empty_stack(q->rear))
    {
        pop_stack(q->rear, &val);
        push_stack(q->front, val);
    }
    return pop_stack(q->front, ret_val);
}