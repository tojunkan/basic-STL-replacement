#include "PriorityQueue.h"
#include <assert.h>

#define PQ_MIN_CAP 8

static int grow_cap(int current, int needed) {
    int cap = (current > 0) ? current : PQ_MIN_CAP;
    while (cap < needed) {
        if ((int)sizeof(PQValueType) * cap < 1024 * 1024) cap *= 2;
        else cap += 256;
    }
    return cap;
}

static int ensure_cap(PriorityQueue *pq, int needed) {
    if (pq->capacity >= needed) return 1;
    int newCap = grow_cap(pq->capacity, needed);
    PQValueType *newData = (PQValueType*)realloc(pq->data, (size_t)newCap * sizeof(PQValueType));
    if (!newData) {
        fprintf(stderr, "Error: pq: realloc failed for %d elements\n", newCap);
        return 0;
    }
    pq->data = newData;
    pq->capacity = newCap;
    return 1;
}

/*
 * Binary heap on array data[0..size-1]:
 *   parent(i) = (i-1)/2
 *   left(i)   = 2*i + 1
 *   right(i)  = 2*i + 2
 *
 * sift_up:   bubble a newly-inserted element upward
 * sift_down: sink the root downward after pop
 */

static void sift_up(PriorityQueue *pq, int i) {
    PQValueType val = pq->data[i];
    while (i > 0) {
        int p = (i - 1) / 2;
        if (pq->compare(pq->data[p], val) >= 0) break;  /* parent >= child → max-heap ok */
        pq->data[i] = pq->data[p];
        i = p;
    }
    pq->data[i] = val;
}

static void sift_down(PriorityQueue *pq, int i) {
    PQValueType val = pq->data[i];
    int n = pq->size;
    while (1) {
        int child = 2 * i + 1;  /* left child */
        if (child >= n) break;
        if (child + 1 < n && pq->compare(pq->data[child + 1], pq->data[child]) > 0)
            child++;  /* right child is larger */
        if (pq->compare(val, pq->data[child]) >= 0) break;
        pq->data[i] = pq->data[child];
        i = child;
    }
    pq->data[i] = val;
}

/* ===== Construct / Destruct ===== */

PriorityQueue* pq_create(int (*cmp)(PQValueType, PQValueType)) {
    assert(cmp != NULL);
    PriorityQueue *pq = (PriorityQueue*)malloc(sizeof(PriorityQueue));
    if (!pq) { fprintf(stderr, "Error: pq_create: malloc failed\n"); return NULL; }
    int cap = PQ_MIN_CAP;
    pq->data = (PQValueType*)malloc((size_t)cap * sizeof(PQValueType));
    if (!pq->data) { fprintf(stderr, "Error: pq_create: malloc failed for data\n"); free(pq); return NULL; }
    pq->size = 0;
    pq->capacity = cap;
    pq->compare = cmp;
    return pq;
}

void pq_destroy(PriorityQueue *pq) {
    if (!pq) return;
    free(pq->data);
    free(pq);
}

/* ===== Access ===== */

PQValueType pq_top(const PriorityQueue *pq) {
    assert(pq != NULL && pq->size > 0);
    return pq->data[0];
}

int pq_size(const PriorityQueue *pq) { return pq ? pq->size : 0; }
int pq_empty(const PriorityQueue *pq) { return pq ? (pq->size == 0) : 1; }

/* ===== Modifiers ===== */

void pq_push(PriorityQueue *pq, PQValueType val) {
    assert(pq != NULL);
    if (!ensure_cap(pq, pq->size + 1)) return;
    pq->data[pq->size] = val;
    sift_up(pq, pq->size);
    pq->size++;
}

void pq_pop(PriorityQueue *pq) {
    assert(pq != NULL && pq->size > 0);
    pq->data[0] = pq->data[pq->size - 1];
    pq->size--;
    if (pq->size > 0) sift_down(pq, 0);
}

void pq_swap(PriorityQueue *a, PriorityQueue *b) {
    assert(a != NULL && b != NULL);
    PriorityQueue t = *a; *a = *b; *b = t;
}
