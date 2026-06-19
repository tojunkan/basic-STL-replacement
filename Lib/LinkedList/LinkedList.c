#include "LinkedList.h"
#include <assert.h>

static ListNode* new_node(void *data) {
    ListNode *node = (ListNode*)malloc(sizeof(ListNode));
    if (!node) { fprintf(stderr, "Error: flist: malloc failed\n"); return NULL; }
    node->data = data;
    node->next = NULL;
    return node;
}

ListNodePtr flist_create(void) {
    ListNode *head = new_node(NULL);
    return head;
}

void flist_clear(ListNodePtr head) {
    if (!head) return;
    ListNode *cur = head->next;
    while (cur) { ListNode *t = cur; cur = cur->next; free(t); }
    head->next = NULL;
}

void flist_destroy(ListNodePtr head) {
    flist_clear(head);
    free(head);
}

ListNodePtr flist_front(ListNodePtr head) {
    assert(head != NULL);
    return head->next;
}

int flist_empty(ListNodePtr head) { return !head || !head->next; }

int flist_size(ListNodePtr head) {
    if (!head) return 0;
    int n = 0;
    for (ListNode *cur = head->next; cur; cur = cur->next) n++;
    return n;
}

void flist_push_front(ListNodePtr head, void *data) {
    assert(head != NULL);
    ListNode *node = new_node(data);
    if (!node) return;
    node->next = head->next;
    head->next = node;
}

void flist_push_back(ListNodePtr head, void *data) {
    assert(head != NULL);
    ListNode *node = new_node(data);
    if (!node) return;
    ListNode *cur = head;
    while (cur->next) cur = cur->next;
    cur->next = node;
}

void flist_pop_front(ListNodePtr head) {
    assert(head != NULL && head->next != NULL);
    ListNode *t = head->next;
    head->next = t->next;
    free(t);
}

void flist_insert_after(ListNodePtr prev, void *data) {
    assert(prev != NULL);
    ListNode *node = new_node(data);
    if (!node) return;
    node->next = prev->next;
    prev->next = node;
}

void flist_erase_after(ListNodePtr prev) {
    assert(prev != NULL && prev->next != NULL);
    ListNode *t = prev->next;
    prev->next = t->next;
    free(t);
}

ListNodePtr flist_find(ListNodePtr head, const void *data,
                       int (*cmp)(const void*, const void*)) {
    assert(head != NULL && cmp != NULL);
    for (ListNode *cur = head->next; cur; cur = cur->next)
        if (cmp(cur->data, data) == 0) return cur;
    return NULL;
}

void flist_reverse(ListNodePtr head) {
    assert(head != NULL);
    ListNode *prev = NULL, *cur = head->next;
    while (cur) { ListNode *next = cur->next; cur->next = prev; prev = cur; cur = next; }
    head->next = prev;
}

int flist_has_cycle(ListNodePtr head) {
    if (!head) return 0;
    ListNode *slow = head, *fast = head;
    while (fast && fast->next) { slow = slow->next; fast = fast->next->next; if (slow == fast) return 1; }
    return 0;
}

ListNodePtr flist_middle(ListNodePtr head) {
    if (!head || !head->next) return NULL;
    ListNode *slow = head->next, *fast = head->next;
    while (fast->next && fast->next->next) { slow = slow->next; fast = fast->next->next; }
    return slow;
}
