#include <stdio.h>
#include <stdlib.h>

/* ========== Type Definitions and Macros ========== */
typedef int DataType;

/* Deletion marker and empty marker */
#define DEL_SIGN (-2147483647-1)
#define EMPTY_SIGN NULL
#define DUMMY_SIGN -1

/* Hash function pointer type */
typedef int (*HashFunc)(DataType x, int tableSize);

/* Linked List structure */
typedef struct Node {
    DataType val;
    struct Node *next;
} Node;
typedef Node *NodePtr;

typedef void (*NodeVisitFunc)(NodePtr prev, void *ctx);

/* ========== Function Declarations ========== */

/* Link list creation ande destruction */
NodePtr NewNode(DataType val);
NodePtr List_Create();
void List_Clear(NodePtr head);
void List_Destroy(NodePtr head);

/* Link list operations*/
void List_Add(NodePtr head, DataType val);
NodePtr List_Search(NodePtr head, DataType val, NodeVisitFunc func, void *ctx);
void List_Insert(NodePtr prev, void *ctx);
void List_Delete(NodePtr prev, void *ctx);
void List_Modify(NodePtr prev, void *ctx);
int IsEmptyList(NodePtr head);

/* Link List VisitFunction Context definition */

typedef struct{
    DataType val;
    int pos_after; 
    /**
     * 1 means insert after the current node, while
     * 0 means insert before.
     */
} InsertCtx;

typedef struct{
    DataType val;
} ModifyCtx;

/**
 * @brief generate a new initialized node. Return NULL if failed.
 * @param val the value of the node.
 */
NodePtr NewNode(DataType val)
{
    NodePtr node = (NodePtr)malloc(sizeof(Node));
    if(!node)return NULL;
    node->val = val;
    node->next = NULL;
    return node;
}

/**
 * @brief Construct the Linked list, including the dummy node.
 * @return the head of the linked list.
 */
NodePtr List_Create()
{
    NodePtr head = NewNode(DUMMY_SIGN);
    return head;
}

/**
 * @brief Free all memory of the Linked list, except for the dummy node.
 * @param head the head dummy node.
 */
void List_Clear(NodePtr head)
{
    if(!head)return;
    NodePtr cur = head->next, prev = head;
    /*here, cur points to the first real node, while prev points to the dummy node.*/
    while(cur != NULL)
    {
        prev = cur;
        cur = cur->next;
        free(prev);
    }
    head->next = NULL;
}

/**
 * @brief Free all memory of the linked list. Including the dummy node.
 * @param head the head dummy node.
 */
void List_Destroy(NodePtr head)
{
    List_Clear(head);
    free(head);
}

/**
 * @brief append an element at the head of the list.
 * @param head the head dummy node of the list.
 * @param val the element to be append.
 */
void List_Add(NodePtr head, DataType val)
{
    NodePtr node = NewNode(val);
    node->next = head->next;
    head->next = node;
}

/**
 * @brief traverse the whole list until find the matched value.
 * @param head the head dummy node of the list.
 * @param val the searching value
 * @param func the VisitFunction, executed when found the matched node. you can pass NULL if don't want anyting happen.
 * @param ctx extra parameters for VisitFunction, passed in from outside.
 * @return return the previous node when found, or NULL when not found.
 */
NodePtr List_Search(NodePtr head, DataType val, NodeVisitFunc func, void *ctx)
{
    if(!head)return NULL;
    NodePtr cur = head->next, prev = head;
    while(cur != NULL)
    {
        if(cur->val == val)
        {
            if(func) func(prev, ctx);
            return prev;
        }
        prev = cur;
        cur = cur->next;
    }
    return NULL;/* if not found, return NULL*/
}

/**
 * @brief insert an element at specified position.
 * @param prev the node before the target position. if insert before the target, then prev is necessary.
 * @param ctx extra paramters. Actual context is struct InsertCtx, not the base ctx.
 */
void List_Insert(NodePtr prev, void *ctx)
{
    InsertCtx *context = (InsertCtx *)ctx;
    if(context->pos_after)prev = prev->next;
    NodePtr newnode = NewNode(context->val);
    newnode->next = prev->next;
    prev->next = newnode;
}

/**
 * @brief delete an element at specified position.
 * @param prev the node before the target position.
 * @param ctx extra parameters, but consist nothing.
 */
void List_Delete(NodePtr prev, void *ctx)
{
    (void)ctx; /* ignore the context passed in.*/
    NodePtr to_be_del = prev->next;
    prev->next = to_be_del->next;
    free(to_be_del);
}

/**
 * @brief modify the value at specified position.
 * @param prev the node before the target position.
 * @param ctx extra parameters, consisting the new value.
 */
void List_Modify(NodePtr prev, void *ctx)
{
    ModifyCtx *context = (ModifyCtx *)ctx;
    prev->next->val = context->val;
}

/**
 * @brief check if the list is empty.
 * @param head the head dummy node of the list.
 * @return return 1 if is empty. 0 otherwise.
 */
int IsEmptyList(NodePtr head){return (!head || !head->next);}
