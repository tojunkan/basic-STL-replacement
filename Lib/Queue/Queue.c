#include "Queue.h"
#include <assert.h>

Queue* queue_create(void) {
    Queue *q = (Queue*)malloc(sizeof(Queue));
    if (!q) { fprintf(stderr, "Error: queue_create: malloc failed\n"); return NULL; }
    q->front = NULL;
    q->rear = NULL;
    q->size = 0;
    return q;
}

void queue_destroy(Queue *q) {
    if (!q) return;
    while (q->front) {
        QueueNode *t = q->front;
        q->front = q->front->next;
        free(t);
    }
    free(q);
}

void* queue_front(const Queue *q) {
    assert(q != NULL);
    return q->front ? q->front->data : NULL;
}

void* queue_back(const Queue *q) {
    assert(q != NULL);
    return q->rear ? q->rear->data : NULL;
}

int queue_size(const Queue *q) { return q ? q->size : 0; }
int queue_empty(const Queue *q) { return q ? (q->size == 0) : 1; }

void queue_push(Queue *q, void *data) {
    assert(q != NULL);
    QueueNode *node = (QueueNode*)malloc(sizeof(QueueNode));
    if (!node) { fprintf(stderr, "Error: queue_push: malloc failed\n"); return; }
    node->data = data;
    node->next = NULL;
    if (q->rear) q->rear->next = node;
    else         q->front = node;
    q->rear = node;
    q->size++;
}

void queue_pop(Queue *q) {
    assert(q != NULL && q->size > 0);
    QueueNode *t = q->front;
    q->front = q->front->next;
    if (!q->front) q->rear = NULL;
    free(t);
    q->size--;
}

void queue_swap(Queue *a, Queue *b) {
    assert(a != NULL && b != NULL);
    Queue t = *a; *a = *b; *b = t;
}
