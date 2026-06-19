/*
 * Vector_BasicOps.c — STL-aligned vector operations demo
 *
 * Demonstrates:
 *   - create / create_n / copy / destroy
 *   - push_back / pop_back / insert / erase / clear
 *   - at / front / back / data
 *   - size / capacity / empty / reserve / shrink_to_fit
 *   - assign / swap / resize
 *   - sort / find / binary_search
 */

#define ELEMENT_TYPE int
#define ELEMENT_FORMAT "%d"
#include "../Vector.h"

static int int_cmp(int a, int b) { return a - b; }

int main(void) {
    printf("=== Vector Basic Operations Demo ===\n\n");

    /* ===== Create & push_back ===== */
    printf("--- Create & push_back ---\n");
    Vector *v = vector_create();
    for (int i = 10; i <= 50; i += 10) vector_push_back(v, i);
    printf("After push_back 10..50: ");
    for (int i = 0; i < vector_size(v); i++) printf("%d ", vector_at(v, i));
    printf("\nsize=%d, capacity=%d, empty=%d\n\n", vector_size(v), vector_capacity(v), vector_empty(v));

    /* ===== Element access ===== */
    printf("--- Element access ---\n");
    printf("front()=%d, back()=%d, at(2)=%d\n", vector_front(v), vector_back(v), vector_at(v, 2));
    int *raw = vector_data(v);
    printf("data() = [ ");
    for (int i = 0; i < vector_size(v); i++) printf("%d ", raw[i]);
    printf("]\n\n");

    /* ===== insert & erase ===== */
    printf("--- insert & erase ---\n");
    v = vector_insert(v, 2, 25);
    printf("insert(2, 25): ");
    for (int i = 0; i < vector_size(v); i++) printf("%d ", vector_at(v, i));
    printf("\n");
    vector_erase(v, 0);
    printf("erase(0):      ");
    for (int i = 0; i < vector_size(v); i++) printf("%d ", vector_at(v, i));
    printf("\n\n");

    /* ===== pop_back ===== */
    vector_pop_back(v);
    printf("After pop_back: ");
    for (int i = 0; i < vector_size(v); i++) printf("%d ", vector_at(v, i));
    printf("\n\n");

    /* ===== reserve & shrink_to_fit ===== */
    printf("--- reserve & shrink_to_fit ---\n");
    printf("Before reserve: capacity=%d\n", vector_capacity(v));
    vector_reserve(v, 100);
    printf("After reserve(100): capacity=%d\n", vector_capacity(v));
    vector_shrink_to_fit(v);
    printf("After shrink_to_fit: capacity=%d\n\n", vector_capacity(v));

    /* ===== resize & assign ===== */
    printf("--- resize & assign ---\n");
    vector_resize(v, 8, 99);
    printf("resize(8, 99): ");
    for (int i = 0; i < vector_size(v); i++) printf("%d ", vector_at(v, i));
    printf("\n");
    vector_assign_n(v, 4, 0);
    printf("assign(4, 0):   ");
    for (int i = 0; i < vector_size(v); i++) printf("%d ", vector_at(v, i));
    printf("\n\n");

    /* ===== copy & swap ===== */
    printf("--- copy & swap ---\n");
    Vector *v2 = vector_copy(v);
    printf("copy: v2 = [ ");
    for (int i = 0; i < vector_size(v2); i++) printf("%d ", vector_at(v2, i));
    printf("]\n");
    Vector *v3 = vector_create_n(3, 7);
    vector_swap(v2, v3);
    printf("swap v2 <-> [7,7,7]: v2 = [ ");
    for (int i = 0; i < vector_size(v2); i++) printf("%d ", vector_at(v2, i));
    printf("]\n\n");

    /* ===== sort & find ===== */
    printf("--- sort & find ---\n");
    int arr[] = {42, 13, 7, 99, 23, 5, 67};
    Vector *vs = vector_create();
    for (int i = 0; i < 7; i++) vector_push_back(vs, arr[i]);
    printf("Before sort: ");
    for (int i = 0; i < vector_size(vs); i++) printf("%d ", vector_at(vs, i));
    printf("\n");
    vector_sort(vs, int_cmp);
    printf("After sort:  ");
    for (int i = 0; i < vector_size(vs); i++) printf("%d ", vector_at(vs, i));
    printf("\n");
    int idx = vector_binary_search(vs, 42, int_cmp);
    printf("binary_search(42) = %d (found after sort)\n", idx);
    idx = vector_find(vs, 99, int_cmp);
    printf("find(99) = %d\n\n", idx);

    /* ===== clear ===== */
    vector_clear(v);
    printf("After clear: size=%d, empty=%d\n\n", vector_size(v), vector_empty(v));

    vector_destroy(v); vector_destroy(v2); vector_destroy(v3); vector_destroy(vs);
    printf("=== Vector BasicOps complete ===\n");
    return 0;
}
