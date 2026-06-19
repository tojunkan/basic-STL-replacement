#ifndef QUEUE_H
#define QUEUE_H

#include <stdio.h>
#include <stdlib.h>

typedef struct QueueNode {
    void             *data;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *front;
    QueueNode *rear;
    int        size;
} Queue;

Queue* queue_create(void);
void   queue_destroy(Queue *q);
void*  queue_front(const Queue *q);
void*  queue_back(const Queue *q);
int    queue_size(const Queue *q);
int    queue_empty(const Queue *q);
void   queue_push(Queue *q, void *data);
void   queue_pop(Queue *q);
void   queue_swap(Queue *a, Queue *b);

#endif
