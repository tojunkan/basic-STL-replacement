/*
 * Vector_SortFind.c — sorting, searching, and deduplication with Vector
 */

#define ELEMENT_TYPE int
#define ELEMENT_FORMAT "%d"
#include "../Vector.h"

static int int_cmp(int a, int b) { return a - b; }

int main(void) {
    printf("=== Vector Sort & Find Demo ===\n\n");
    int data[] = {64, 34, 25, 12, 22, 11, 90, 45, 33, 12, 64, 25};

    Vector *v = vector_create();
    for (int i = 0; i < 12; i++) vector_push_back(v, data[i]);
    printf("Original:  ");
    for (int i = 0; i < vector_size(v); i++) printf("%d ", vector_at(v, i));
    printf("\n");

    /* Quick sort */
    vector_sort(v, int_cmp);
    printf("Sorted:    ");
    for (int i = 0; i < vector_size(v); i++) printf("%d ", vector_at(v, i));
    printf("\n\n");

    /* Binary search for all elements */
    printf("Binary search for [12]: %d\n", vector_binary_search(v, 12, int_cmp));
    printf("Binary search for [90]: %d\n", vector_binary_search(v, 90, int_cmp));
    printf("Binary search for [99]: %d (not present)\n\n", vector_binary_search(v, 99, int_cmp));

    /* Deduplication (after sort: adjacent duplicates are contiguous) */
    printf("--- Deduplication ---\n");
    printf("Before: ");
    for (int i = 0; i < vector_size(v); i++) printf("%d ", vector_at(v, i));
    printf("(size=%d)\n", vector_size(v));
    for (int i = 1; i < vector_size(v); ) {
        if (int_cmp(vector_at(v, i), vector_at(v, i - 1)) == 0)
            vector_erase(v, i);
        else
            i++;
    }
    printf("After:  ");
    for (int i = 0; i < vector_size(v); i++) printf("%d ", vector_at(v, i));
    printf("(size=%d)\n", vector_size(v));

    vector_destroy(v);
    printf("\n=== Sort & Find complete ===\n");
    return 0;
}
