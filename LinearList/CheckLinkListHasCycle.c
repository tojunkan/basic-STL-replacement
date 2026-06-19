#include<stdio.h>

typedef int Datatype;
typedef struct ListNode{
    Datatype data;
    struct ListNode *next;
}ListNode;

typedef ListNode *ListPtr;

int has_cycle(ListPtr head)
{
    if(head == NULL)return 0;
    if(head->next == NULL)return 0;
    ListPtr cur = head->next, prev = head->next;
    while(cur != NULL && cur->next != NULL)
    {
        prev = prev->next;
        cur = cur->next->next;
        if(prev == cur)return 1;
    }
    return 0;
}