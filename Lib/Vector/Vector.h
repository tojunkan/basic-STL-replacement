#ifndef VECTOR_H
#define VECTOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * Vector — STL-aligned dynamic array (macro-generic via ELEMENT_TYPE)
 *
 * Usage:
 *   #define ELEMENT_TYPE int
 *   #define ELEMENT_FORMAT "%d"
 *   #include "Vector.h"
 *
 * Growth: capacity doubles when < 1 MiB, then grows by 1 MiB.
 * insert/erase may realloc — the returned Vector* must be reassigned.
 */

#ifndef ELEMENT_TYPE
#define ELEMENT_TYPE int
#endif
#ifndef ELEMENT_FORMAT
#define ELEMENT_FORMAT "%d"
#endif

typedef ELEMENT_TYPE VectorValueType;

typedef struct {
    VectorValueType *data;
    int              size;
    int              capacity;
} Vector;

/* ===== Construct / Destruct ===== */

Vector* vector_create(void);
Vector* vector_create_n(int count, VectorValueType val);
void    vector_destroy(Vector *v);
Vector* vector_copy(const Vector *other);

/* ===== Assignment ===== */

void vector_assign_n(Vector *v, int count, VectorValueType val);
void vector_swap(Vector *a, Vector *b);

/* ===== Element Access ===== */

VectorValueType vector_at(const Vector *v, int i);
VectorValueType vector_front(const Vector *v);
VectorValueType vector_back(const Vector *v);
VectorValueType* vector_data(Vector *v);

/* ===== Capacity ===== */

int  vector_size(const Vector *v);
int  vector_capacity(const Vector *v);
int  vector_empty(const Vector *v);
void vector_reserve(Vector *v, int new_cap);
void vector_shrink_to_fit(Vector *v);

/* ===== Modifiers ===== */

void    vector_clear(Vector *v);
void    vector_push_back(Vector *v, VectorValueType val);
void    vector_pop_back(Vector *v);
Vector* vector_insert(Vector *v, int pos, VectorValueType val);
void    vector_erase(Vector *v, int pos);
void    vector_erase_range(Vector *v, int first, int last);
void    vector_resize(Vector *v, int count, VectorValueType val);

/* ===== Comparison (requires compare function) ===== */

int vector_equals(const Vector *a, const Vector *b,
                  int (*cmp)(VectorValueType, VectorValueType));

/* ===== Algorithms (on the vector) ===== */

void vector_sort(Vector *v, int (*cmp)(VectorValueType, VectorValueType));
int  vector_find(const Vector *v, VectorValueType val,
                 int (*cmp)(VectorValueType, VectorValueType));
int  vector_binary_search(const Vector *v, VectorValueType val,
                          int (*cmp)(VectorValueType, VectorValueType));

#endif /* VECTOR_H */
