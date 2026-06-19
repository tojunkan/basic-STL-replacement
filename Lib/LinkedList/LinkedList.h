#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stdio.h>
#include <stdlib.h>

typedef struct ListNode {
    void             *data;
    struct ListNode  *next;
} ListNode;

typedef ListNode* ListNodePtr;

/* ===== Construct / Destruct ===== */
ListNodePtr flist_create(void);
void        flist_clear(ListNodePtr head);
void        flist_destroy(ListNodePtr head);

/* ===== Element Access ===== */
ListNodePtr flist_front(ListNodePtr head);

/* ===== Capacity ===== */
int flist_empty(ListNodePtr head);
int flist_size(ListNodePtr head);

/* ===== Modifiers ===== */
void flist_push_front(ListNodePtr head, void *data);
void flist_push_back(ListNodePtr head, void *data);
void flist_pop_front(ListNodePtr head);
void flist_insert_after(ListNodePtr prev, void *data);
void flist_erase_after(ListNodePtr prev);

/* ===== Operations ===== */
ListNodePtr flist_find(ListNodePtr head, const void *data,
                       int (*cmp)(const void*, const void*));
void        flist_reverse(ListNodePtr head);
int         flist_has_cycle(ListNodePtr head);
ListNodePtr flist_middle(ListNodePtr head);

#endif
