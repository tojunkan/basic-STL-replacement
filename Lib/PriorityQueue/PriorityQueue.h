#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * Priority Queue — STL-aligned binary heap (macro-generic via ELEMENT_TYPE)
 *
 * Usage:
 *   #define ELEMENT_TYPE int
 *   #define ELEMENT_FORMAT "%d"
 *   #include "PriorityQueue.h"
 *
 * Default: max-heap (cmp returns a - b for max; b - a for min)
 */

#ifndef ELEMENT_TYPE
#define ELEMENT_TYPE int
#endif

typedef ELEMENT_TYPE PQValueType;

typedef struct {
    PQValueType *data;
    int          size;
    int          capacity;
    int (*compare)(PQValueType, PQValueType);
} PriorityQueue;

/* ===== Construct / Destruct ===== */

PriorityQueue* pq_create(int (*cmp)(PQValueType, PQValueType));
void pq_destroy(PriorityQueue *pq);

/* ===== Element Access / Capacity ===== */

PQValueType pq_top(const PriorityQueue *pq);
int pq_size(const PriorityQueue *pq);
int pq_empty(const PriorityQueue *pq);

/* ===== Modifiers ===== */

void pq_push(PriorityQueue *pq, PQValueType val);
void pq_pop(PriorityQueue *pq);
void pq_swap(PriorityQueue *a, PriorityQueue *b);

#endif /* PRIORITY_QUEUE_H */
