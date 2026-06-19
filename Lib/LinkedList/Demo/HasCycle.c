#include "../LinkedList.h"

int main(void) {
    printf("=== ForwardList: Cycle Detection Demo ===\n\n");
    /* No cycle */
    ListNodePtr h1 = flist_create();
    int d1[] = {10, 20, 30};
    for (int i = 0; i < 3; i++) flist_push_back(h1, &d1[i]);
    printf("Linear list has cycle: %s\n", flist_has_cycle(h1) ? "YES" : "NO");
    flist_destroy(h1);

    /* With cycle */
    ListNodePtr h2 = flist_create();
    int d2[] = {10, 20, 30, 40};
    for (int i = 0; i < 4; i++) flist_push_back(h2, &d2[i]);
    ListNodePtr last = h2;
    while (last->next) last = last->next;
    last->next = h2->next; /* 40 -> 10, creating a cycle */
    printf("Cyclic list has cycle: %s\n", flist_has_cycle(h2) ? "YES" : "NO");
    /* Don't destroy — we created a cycle, just report */
    printf("(skipping destroy for cyclic list)\n");
    return 0;
}
