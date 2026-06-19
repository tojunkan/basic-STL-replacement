#include "../LinkedList.h"

int main(void) {
    printf("=== ForwardList: Find Middle Demo ===\n\n");
    ListNodePtr head = flist_create();
    int data[] = {1, 2, 3, 4, 5, 6, 7};
    for (int i = 0; i < 7; i++) flist_push_back(head, &data[i]);
    printf("List: 1 2 3 4 5 6 7\n");
    ListNodePtr mid = flist_middle(head);
    printf("Middle: %d (expected: 4)\n", mid ? *(int*)mid->data : -1);

    flist_push_back(head, &data[0]); /* Now 8 elements */
    printf("After push_back(1): 1 2 3 4 5 6 7 1\n");
    mid = flist_middle(head);
    printf("Middle: %d (expected: 4, first of two middles)\n", mid ? *(int*)mid->data : -1);
    flist_destroy(head);
    return 0;
}
