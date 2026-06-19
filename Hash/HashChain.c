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

/* Hash table structure */
typedef struct HashTable {
    int capacity;         /* Hash table capacity */
    int size;             /* Current number of elements */
    NodePtr *values;         /* Linked list of values */
    int *searchLengths;   /* Search length for each element (probe count during insertion) */
    HashFunc hashFunc;    /* Hash function */
} HashTable;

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

/* Hash table creation and destruction */
HashTable* HashTable_Create(int capacity, HashFunc hashFunc);
void HashTable_Destroy(HashTable *ht);
void HashTable_Clear(HashTable *ht);

/* Hash table operations */
int HashTable_Insert(HashTable *ht, DataType x);
int HashTable_Search(HashTable *ht, DataType x);
int HashTable_Delete(HashTable *ht, DataType x);
void HashTable_CheckStatus(HashTable *ht);

/* Built-in hash functions */
int HashFunc_Mod(DataType x, int tableSize);

/* ========== Linked List Management Functions Implementation ========== */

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

/* ========== Hash Table Management Functions Implementation ========== */

/**
 * @brief Create a new hash table
 * @param capacity Hash table capacity
 * @param hashFunc Hash function
 * @param probeFunc Probing function
 * @return Pointer to the created hash table, or NULL on failure
 */
HashTable* HashTable_Create(int capacity, HashFunc hashFunc)
{
    HashTable *ht = (HashTable*)malloc(sizeof(HashTable));
    if (!ht) return NULL;
    
    ht->capacity = capacity;
    ht->size = 0;
    ht->hashFunc = hashFunc;
    
    ht->values = (NodePtr*)malloc(capacity * sizeof(NodePtr));
    ht->searchLengths = (int*)malloc(capacity * sizeof(int));
    
    if (!ht->values || !ht->searchLengths) {
        if (ht->values) free(ht->values);
        if (ht->searchLengths) free(ht->searchLengths);
        free(ht);
        return NULL;
    }
    
    /* Initialize arrays */
    for (int i = 0; i < capacity; i++) {
        ht->values[i] = NewNode(DUMMY_SIGN);
        if(ht->values[i] == NULL)
        {
            HashTable_Destroy(ht);
            return NULL;
        }
        ht->searchLengths[i] = 0;
    }
    
    return ht;
}

/**
 * @brief Destroy a hash table
 * @param ht Pointer to the hash table
 */
void HashTable_Destroy(HashTable *ht)
{
    if (!ht) return;
    
    if (ht->values)
    {
        for(int i=0;i<ht->capacity;i++)List_Destroy(ht->values[i]);
        free(ht->values);
    }
    if (ht->searchLengths) free(ht->searchLengths);
    free(ht);
}

/**
 * @brief Clear the hash table (reset all elements without freeing memory)
 * @param ht Pointer to the hash table
 */
void HashTable_Clear(HashTable *ht)
{
    if (!ht) return;
    
    ht->size = 0;
    for (int i = 0; i < ht->capacity; i++) {
        List_Clear(ht->values[i]);
        ht->searchLengths[i] = 0;
    }
}

/* ========== Hash Table Operation Functions Implementation ========== */

/**
 * @brief Insert an element into the hash table
 * @param ht Pointer to the hash table
 * @param x Value to insert
 * @return 1 if successfully inserted (new element), 0 if element already exists
 */
int HashTable_Insert(HashTable *ht, DataType x)
{
    /* Find insertion position */
    int pos = ht->hashFunc(x, ht->capacity);
    
    /* Insert new element */
    if(List_Search(ht->values[pos], x, NULL, NULL))return 0;
    if(IsEmptyList(ht->values[pos]))ht->size++;
    List_Add(ht->values[pos], x);
    ht->searchLengths[pos]++;
    
    return 1;
}

/**
 * @brief Search for an element in the hash table
 * @param ht Pointer to the hash table
 * @param x Value to search for
 * @return 1 if found, 0 if not found
 */
int HashTable_Search(HashTable *ht, DataType x)
{
    int pos = ht->hashFunc(x, ht->capacity);

    if(List_Search(ht->values[pos], x, NULL, NULL))return 1;/* Found */
    return 0; /* Not found */
}

/**
 * @brief Delete an element from the hash table
 * @param ht Pointer to the hash table
 * @param x Value to delete
 * @return 1 if successfully deleted, 0 if element doesn't exist
 */
int HashTable_Delete(HashTable *ht, DataType x)
{
    int pos = ht->hashFunc(x, ht->capacity);
    
    if(List_Search(ht->values[pos], x, List_Delete, NULL))
    {
        ht->searchLengths[pos]--;
        return 1;/* Successfully deleted. */
    }
    return 0; /* Element doesn't exist */
}

/* ========== Built-in Hash Functions Implementation ========== */

/**
 * @brief Modulo hash function
 * @param x Value to hash
 * @param tableSize Table size
 * @return Hash value
 */
int HashFunc_Mod(DataType x, int tableSize)
{
    return (x % tableSize + tableSize) % tableSize;
}

/* ========== Utility Functions Implementation ========== */

/**
 * @brief Check hash table status and print statistics
 * @param ht Pointer to the hash table
 */
void HashTable_CheckStatus(HashTable *ht)
{
    if (!ht) return;
    
    int totalSearch = 0;
    int usedCount = 0;
    
    printf("Hash Table Status (Capacity: %d, Size: %d):\n", ht->capacity, ht->size);
    
    printf("Index:\n");
    for (int i = 0; i < ht->capacity; i++) {
        printf("%d\t", i);
    }
    printf("\n");
    
    printf("Search Max Lengths:\n");
    for (int i = 0; i < ht->capacity; i++) {
        if (IsEmptyList(ht->values[i])) {
            printf("NULL\t");
        } else {
            printf("%d\t", ht->searchLengths[i]);
            usedCount++;
            totalSearch += (ht->searchLengths[i] + 1) * ht->searchLengths[i] / 2;
        }
    }
    printf("\n");
    
    double loadFactor = (double)usedCount / (double)ht->capacity;
    double avgSearchLength = (usedCount > 0) ? (double)totalSearch / (double)usedCount : 0.0;
    
    printf("Load Factor: %lf\n", loadFactor);
    printf("Average Search Length for Successful Search (ASL): %lf\n", avgSearchLength);
}

/* ========== Example Usage ========== */
int main()
{
    /* Example 1: Using linear probing */
    printf("=== Example 1: Using Linear Probing ===\n");
    HashTable *ht1 = HashTable_Create(11, HashFunc_Mod);
    
    int data1[] = {15, 29, 18, 11, 20, 40, 26, 8, 51};
    int n1 = sizeof(data1) / sizeof(data1[0]);
    int inserted1 = 0;
    
    for (int i = 0; i < n1; i++) {
        inserted1 += HashTable_Insert(ht1, data1[i]);
    }
    
    printf("Number of elements inserted: %d\n", inserted1);
    HashTable_CheckStatus(ht1);
    HashTable_Destroy(ht1);
    printf("\n");
    
    /* Example 2: Using quadratic probing */
    printf("=== Example 2: Using Quadratic Probing ===\n");
    HashTable *ht2 = HashTable_Create(7, HashFunc_Mod);
    
    int data2[] = {10, 25, 17, 6, 24};
    int n2 = sizeof(data2) / sizeof(data2[0]);
    int inserted2 = 0;
    
    for (int i = 0; i < n2; i++) {
        inserted2 += HashTable_Insert(ht2, data2[i]);
    }
    
    printf("Number of elements inserted: %d\n", inserted2);
    HashTable_CheckStatus(ht2);
    
    /* Search test */
    int found = HashTable_Search(ht2, 17);
    printf("Search for 17: %s\n", found ? "Found" : "Not found");
    
    found = HashTable_Search(ht2, 100);
    printf("Search for 100: %s\n", found ? "Found" : "Not found");
    
    /* Delete test */
    int deleted = HashTable_Delete(ht2, 17);
    printf("Delete 17: %s\n", deleted ? "Success" : "Failed");
    
    found = HashTable_Search(ht2, 17);
    printf("Search for 17 again: %s\n", found ? "Found" : "Not found");
    
    HashTable_Destroy(ht2);
    
    return 0;
}

/**
 * Expected output:
 * === Example 1: Using Linear Probing ===
 * Number of elements inserted: 9
 * Hash Table Status (Capacity: 11, Size: 9):
 * Index:
 * 0       1       2       3       4       5       6       7       8       9       10
 * Values:
 * 11      8       51      NULL    15      26      NULL    29      18      20      40
 * Search Lengths:
 * 1       5       7       NULL    1       2       NULL    1       2       1       4
 * Load Factor: 0.818182
 * Average Search Length for Successful Search (ASL): 2.666667
 * 
 * === Example 2: Using Quadratic Probing ===
 * Number of elements inserted: 5
 * Hash Table Status (Capacity: 7, Size: 5):
 * Index:
 * 0       1       2       3       4       5       6
 * Values:
 * 24      NULL    17      10      25      NULL    6
 * Search Lengths:
 * 4       NULL    3       1       1       NULL    1
 * Load Factor: 0.714286
 * Average Search Length for Successful Search (ASL): 2.000000
 * Search for 17: Found, Probe count: 1
 * Search for 100: Not found, Probe count: 0
 * Delete 17: Success
 * Search for 17 again: Not found, Probe count: 1
 */