#include "../LinkedList.h"

int main(void) {
    printf("=== ForwardList: Reverse Demo ===\n\n");
    ListNodePtr head = flist_create();
    int data[] = {1, 2, 3, 4, 5};
    for (int i = 0; i < 5; i++) flist_push_back(head, &data[i]);

    printf("Before: ");
    for (ListNode *cur = flist_front(head); cur; cur = cur->next)
        printf("%d ", *(int*)cur->data);
    printf("\n");

    flist_reverse(head);
    printf("After:  ");
    for (ListNode *cur = flist_front(head); cur; cur = cur->next)
        printf("%d ", *(int*)cur->data);
    printf("\n");
    flist_destroy(head);
    return 0;
}
