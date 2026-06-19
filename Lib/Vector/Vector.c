#include "Vector.h"
#include <assert.h>

#define VEC_MIN_CAP  4
#define VEC_GROW_LIMIT (1024 * 1024 / (int)sizeof(VectorValueType))

static int grow_cap(int current, int needed) {
    int cap = (current > 0) ? current : VEC_MIN_CAP;
    while (cap < needed) {
        if ((int)sizeof(VectorValueType) * cap < 1024 * 1024)
            cap *= 2;
        else
            cap += VEC_GROW_LIMIT;
    }
    return cap;
}

static int ensure_cap(Vector *v, int needed) {
    if (v->capacity >= needed) return 1;
    int newCap = grow_cap(v->capacity, needed);
    VectorValueType *newData = (VectorValueType*)realloc(v->data, (size_t)newCap * sizeof(VectorValueType));
    if (!newData) {
        fprintf(stderr, "Error: vector: realloc failed for %d elements\n", newCap);
        return 0;
    }
    v->data = newData;
    v->capacity = newCap;
    return 1;
}

/* ===== Construct / Destruct ===== */

Vector* vector_create(void) {
    Vector *v = (Vector*)malloc(sizeof(Vector));
    if (!v) { fprintf(stderr, "Error: vector_create: malloc failed\n"); return NULL; }
    int cap = VEC_MIN_CAP;
    v->data = (VectorValueType*)malloc((size_t)cap * sizeof(VectorValueType));
    if (!v->data) { fprintf(stderr, "Error: vector_create: malloc failed for data\n"); free(v); return NULL; }
    v->size = 0;
    v->capacity = cap;
    return v;
}

Vector* vector_create_n(int count, VectorValueType val) {
    Vector *v = (Vector*)malloc(sizeof(Vector));
    if (!v) { fprintf(stderr, "Error: vector_create_n: malloc failed\n"); return NULL; }
    int cap = grow_cap(0, count);
    v->data = (VectorValueType*)malloc((size_t)cap * sizeof(VectorValueType));
    if (!v->data) { fprintf(stderr, "Error: vector_create_n: malloc failed for data\n"); free(v); return NULL; }
    for (int i = 0; i < count; i++) v->data[i] = val;
    v->size = count;
    v->capacity = cap;
    return v;
}

void vector_destroy(Vector *v) {
    if (!v) return;
    free(v->data);
    free(v);
}

Vector* vector_copy(const Vector *other) {
    assert(other != NULL);
    Vector *v = (Vector*)malloc(sizeof(Vector));
    if (!v) { fprintf(stderr, "Error: vector_copy: malloc failed\n"); return NULL; }
    v->data = (VectorValueType*)malloc((size_t)other->capacity * sizeof(VectorValueType));
    if (!v->data) { fprintf(stderr, "Error: vector_copy: malloc failed for data\n"); free(v); return NULL; }
    memcpy(v->data, other->data, (size_t)other->size * sizeof(VectorValueType));
    v->size = other->size;
    v->capacity = other->capacity;
    return v;
}

/* ===== Assignment ===== */

void vector_assign_n(Vector *v, int count, VectorValueType val) {
    assert(v != NULL);
    if (!ensure_cap(v, count)) return;
    for (int i = 0; i < count; i++) v->data[i] = val;
    v->size = count;
}

void vector_swap(Vector *a, Vector *b) {
    assert(a != NULL && b != NULL);
    Vector t = *a; *a = *b; *b = t;
}

/* ===== Element Access ===== */

VectorValueType vector_at(const Vector *v, int i) {
    assert(v != NULL);
    if (i < 0 || i >= v->size) {
        fprintf(stderr, "Error: vector_at: index %d out of range [0, %d)\n", i, v->size);
        VectorValueType zero; memset(&zero, 0, sizeof(zero)); return zero;
    }
    return v->data[i];
}

VectorValueType vector_front(const Vector *v) { assert(v != NULL && v->size > 0); return v->data[0]; }
VectorValueType vector_back(const Vector *v)  { assert(v != NULL && v->size > 0); return v->data[v->size - 1]; }
VectorValueType* vector_data(Vector *v)       { assert(v != NULL); return v->data; }

/* ===== Capacity ===== */

int vector_size(const Vector *v)     { return v ? v->size : 0; }
int vector_capacity(const Vector *v) { return v ? v->capacity : 0; }
int vector_empty(const Vector *v)    { return v ? (v->size == 0) : 1; }

void vector_reserve(Vector *v, int new_cap) {
    assert(v != NULL);
    ensure_cap(v, new_cap);
}

void vector_shrink_to_fit(Vector *v) {
    assert(v != NULL);
    if (v->size == 0) { free(v->data); v->data = NULL; v->capacity = 0; return; }
    if (v->capacity == v->size) return;
    VectorValueType *newData = (VectorValueType*)realloc(v->data, (size_t)v->size * sizeof(VectorValueType));
    if (newData) { v->data = newData; v->capacity = v->size; }
}

/* ===== Modifiers ===== */

void vector_clear(Vector *v) {
    assert(v != NULL);
    v->size = 0;
}

void vector_push_back(Vector *v, VectorValueType val) {
    assert(v != NULL);
    if (!ensure_cap(v, v->size + 1)) return;
    v->data[v->size++] = val;
}

void vector_pop_back(Vector *v) {
    assert(v != NULL && v->size > 0);
    v->size--;
}

Vector* vector_insert(Vector *v, int pos, VectorValueType val) {
    assert(v != NULL);
    if (pos < 0) pos = 0;
    if (pos > v->size) pos = v->size;
    if (!ensure_cap(v, v->size + 1)) return v;
    memmove(v->data + pos + 1, v->data + pos, (size_t)(v->size - pos) * sizeof(VectorValueType));
    v->data[pos] = val;
    v->size++;
    return v;
}

void vector_erase(Vector *v, int pos) {
    assert(v != NULL);
    if (pos < 0 || pos >= v->size) return;
    if (pos < v->size - 1)
        memmove(v->data + pos, v->data + pos + 1, (size_t)(v->size - pos - 1) * sizeof(VectorValueType));
    v->size--;
}

void vector_erase_range(Vector *v, int first, int last) {
    assert(v != NULL);
    if (first < 0) first = 0;
    if (last > v->size) last = v->size;
    if (first >= last) return;
    int n = last - first;
    if (last < v->size)
        memmove(v->data + first, v->data + last, (size_t)(v->size - last) * sizeof(VectorValueType));
    v->size -= n;
}

void vector_resize(Vector *v, int count, VectorValueType val) {
    assert(v != NULL);
    if (count < v->size) { v->size = count; return; }
    if (!ensure_cap(v, count)) return;
    for (int i = v->size; i < count; i++) v->data[i] = val;
    v->size = count;
}

/* ===== Comparison ===== */

int vector_equals(const Vector *a, const Vector *b,
                  int (*cmp)(VectorValueType, VectorValueType)) {
    assert(a != NULL && b != NULL && cmp != NULL);
    if (a->size != b->size) return 0;
    for (int i = 0; i < a->size; i++)
        if (cmp(a->data[i], b->data[i]) != 0) return 0;
    return 1;
}

/* ===== Algorithms ===== */

static int default_cmp_int(VectorValueType a, VectorValueType b) { return a - b; }

/* Quick sort wrapper */
static void qsort_impl(VectorValueType *arr, int lo, int hi,
                       int (*cmp)(VectorValueType, VectorValueType)) {
    if (lo >= hi) return;
    VectorValueType pivot = arr[(lo + hi) / 2];
    int i = lo, j = hi;
    while (i <= j) {
        while (cmp(arr[i], pivot) < 0) i++;
        while (cmp(arr[j], pivot) > 0) j--;
        if (i <= j) { VectorValueType t = arr[i]; arr[i] = arr[j]; arr[j] = t; i++; j--; }
    }
    qsort_impl(arr, lo, j, cmp);
    qsort_impl(arr, i, hi, cmp);
}

void vector_sort(Vector *v, int (*cmp)(VectorValueType, VectorValueType)) {
    assert(v != NULL);
    if (!cmp) cmp = default_cmp_int;
    if (v->size > 1) qsort_impl(v->data, 0, v->size - 1, cmp);
}

int vector_find(const Vector *v, VectorValueType val,
                int (*cmp)(VectorValueType, VectorValueType)) {
    assert(v != NULL);
    if (!cmp) cmp = default_cmp_int;
    for (int i = 0; i < v->size; i++)
        if (cmp(v->data[i], val) == 0) return i;
    return -1;
}

int vector_binary_search(const Vector *v, VectorValueType val,
                         int (*cmp)(VectorValueType, VectorValueType)) {
    assert(v != NULL);
    if (!cmp) cmp = default_cmp_int;
    int lo = 0, hi = v->size - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        int c = cmp(v->data[mid], val);
        if (c == 0) return mid;
        if (c < 0) lo = mid + 1;
        else       hi = mid - 1;
    }
    return -1;
}
