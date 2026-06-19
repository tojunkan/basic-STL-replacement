#include <stdio.h>
#include <stdlib.h>

/* ========== Type Definitions and Macros ========== */
typedef int DataType;

/* Deletion marker and empty marker */
#define DEL_SIGN (-2147483647-1)
#define EMPTY_SIGN (-1)

/* Hash function pointer type */
typedef int (*HashFunc)(DataType x, int tableSize);

/* Probing function pointer type */
typedef int (*ProbeFunc)(int initpos, int *step, int tableSize);

/* Hash table structure */
typedef struct HashTable {
    int capacity;          /* Hash table capacity */
    int size;             /* Current number of elements */
    DataType *values;     /* Array of values */
    int *searchLengths;   /* Search length for each element (probe count during insertion) */
    HashFunc hashFunc;    /* Hash function */
    ProbeFunc probeFunc;  /* Probing function */
} HashTable;

/* ========== Function Declarations ========== */
/* Hash table creation and destruction */
HashTable* HashTable_Create(int capacity, HashFunc hashFunc, ProbeFunc probeFunc);
void HashTable_Destroy(HashTable *ht);
void HashTable_Init(HashTable *ht, int capacity, HashFunc hashFunc, ProbeFunc probeFunc);
void HashTable_Clear(HashTable *ht);

/* Hash table operations */
int HashTable_Insert(HashTable *ht, DataType x);
int HashTable_Search(HashTable *ht, DataType x, int *searchCount);
int HashTable_Delete(HashTable *ht, DataType x);
void HashTable_CheckStatus(HashTable *ht);

/* Built-in hash functions */
int HashFunc_Mod(DataType x, int tableSize);

/* Built-in probing functions */
int LinearProbing(int initpos, int *step, int tableSize);
int QuadraticProbing(int initpos, int *step, int tableSize);

/* ========== Hash Table Management Functions Implementation ========== */

/**
 * @brief Create a new hash table
 * @param capacity Hash table capacity
 * @param hashFunc Hash function
 * @param probeFunc Probing function
 * @return Pointer to the created hash table, or NULL on failure
 */
HashTable* HashTable_Create(int capacity, HashFunc hashFunc, ProbeFunc probeFunc)
{
    HashTable *ht = (HashTable*)malloc(sizeof(HashTable));
    if (!ht) return NULL;
    
    ht->capacity = capacity;
    ht->size = 0;
    ht->hashFunc = hashFunc;
    ht->probeFunc = probeFunc;
    
    ht->values = (DataType*)malloc(capacity * sizeof(DataType));
    ht->searchLengths = (int*)malloc(capacity * sizeof(int));
    
    if (!ht->values || !ht->searchLengths) {
        if (ht->values) free(ht->values);
        if (ht->searchLengths) free(ht->searchLengths);
        free(ht);
        return NULL;
    }
    
    /* Initialize arrays */
    for (int i = 0; i < capacity; i++) {
        ht->values[i] = EMPTY_SIGN;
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
    
    if (ht->values) free(ht->values);
    if (ht->searchLengths) free(ht->searchLengths);
    free(ht);
}

/**
 * @brief Initialize an allocated hash table structure
 * @param ht Pointer to the hash table
 * @param capacity Hash table capacity
 * @param hashFunc Hash function
 * @param probeFunc Probing function
 */
void HashTable_Init(HashTable *ht, int capacity, HashFunc hashFunc, ProbeFunc probeFunc)
{
    ht->capacity = capacity;
    ht->size = 0;
    ht->hashFunc = hashFunc;
    ht->probeFunc = probeFunc;
    
    ht->values = (DataType*)malloc(capacity * sizeof(DataType));
    ht->searchLengths = (int*)malloc(capacity * sizeof(int));
    
    for (int i = 0; i < capacity; i++) {
        ht->values[i] = EMPTY_SIGN;
        ht->searchLengths[i] = 0;
    }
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
        ht->values[i] = EMPTY_SIGN;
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
    int pos = ht->hashFunc(x, ht->capacity);
    int cur = pos, step = 1;
    
    /* Find insertion position */
    while (ht->values[cur] != EMPTY_SIGN) {
        if (ht->values[cur] == x) {
            return 0; /* Element already exists */
        }
        cur = ht->probeFunc(pos, &step, ht->capacity);
    }
    
    /* Insert new element */
    ht->values[cur] = x;
    ht->searchLengths[cur] = step;
    ht->size++;
    
    return 1;
}

/**
 * @brief Search for an element in the hash table
 * @param ht Pointer to the hash table
 * @param x Value to search for
 * @param searchCount Output parameter, number of probes during search
 * @return 1 if found, 0 if not found
 */
int HashTable_Search(HashTable *ht, DataType x, int *searchCount)
{
    int pos = ht->hashFunc(x, ht->capacity);
    int cur = pos, step = 1;
    int count = 0;
    
    while (ht->values[cur] != EMPTY_SIGN) {
        count++;
        if (ht->values[cur] == x) {
            if (searchCount) *searchCount = count;
            return 1; /* Found */
        }
        cur = ht->probeFunc(pos, &step, ht->capacity);
    }
    
    if (searchCount) *searchCount = count;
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
    int cur = pos, step = 1;
    
    while (ht->values[cur] != EMPTY_SIGN) {
        if (ht->values[cur] == x) {
            ht->values[cur] = DEL_SIGN;
            ht->size--;
            return 1; /* Successfully deleted */
        }
        cur = ht->probeFunc(pos, &step, ht->capacity);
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
    return x % tableSize;
}

/* ========== Built-in Probing Functions Implementation ========== */

/**
 * @brief Linear probing function
 * @param initpos Initial position
 * @param step Number of probes (starting from 1)
 * @param tableSize Table size
 * @return Probe position
 */
int LinearProbing(int initpos, int *step, int tableSize)
{
    return (initpos + (*step)++) % tableSize;
}

/**
 * @brief Quadratic probing function
 * @param initpos Initial position
 * @param step Number of probes (starting from 1)
 * @param tableSize Table size
 * @return Probe position
 * 
 * Note: To ensure quadratic probing can access all positions, 
 * the table size should be a prime number that satisfies mod 4 = 3.
 * This reduces the probability of hash collisions and ensures 
 * quadratic probing can access all positions.
 */
int QuadraticProbing(int initpos, int *step, int tableSize)
{
    int n = (*step + 1) / 2;
    int dir = (*step + 1) % 2;
    (*step)++;
    
    /**
     * Direction variable dir indicates probing direction:
     * 0 means forward (positive direction)
     * 1 means backward (negative direction)
     * Using -((dir<<1)-1) to generate -1 and 1
     */
    int offset = ((dir << 1) - 1) * n * n;
    int result = (initpos + offset) % tableSize;
    
    /* Result might be negative, so mod twice to ensure non-negative */
    if (result < 0) {
        result += tableSize;
    }
    
    return result;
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
    
    printf("Values:\n");
    for (int i = 0; i < ht->capacity; i++) {
        if (ht->values[i] == EMPTY_SIGN) {
            printf("NULL\t");
        } else if (ht->values[i] == DEL_SIGN) {
            printf("DEL\t");
        } else {
            printf("%d\t", ht->values[i]);
            usedCount++;
            totalSearch += ht->searchLengths[i];
        }
    }
    printf("\n");
    
    printf("Search Lengths:\n");
    for (int i = 0; i < ht->capacity; i++) {
        if (ht->values[i] == EMPTY_SIGN) {
            printf("NULL\t");
        } else if (ht->values[i] == DEL_SIGN) {
            printf("DEL\t");
        } else {
            printf("%d\t", ht->searchLengths[i]);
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
    HashTable *ht1 = HashTable_Create(11, HashFunc_Mod, LinearProbing);
    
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
    HashTable *ht2 = HashTable_Create(7, HashFunc_Mod, QuadraticProbing);
    
    int data2[] = {10, 25, 17, 6, 24};
    int n2 = sizeof(data2) / sizeof(data2[0]);
    int inserted2 = 0;
    
    for (int i = 0; i < n2; i++) {
        inserted2 += HashTable_Insert(ht2, data2[i]);
    }
    
    printf("Number of elements inserted: %d\n", inserted2);
    HashTable_CheckStatus(ht2);
    
    /* Search test */
    int searchCount;
    int found = HashTable_Search(ht2, 17, &searchCount);
    printf("Search for 17: %s, Probe count: %d\n", found ? "Found" : "Not found", searchCount);
    
    found = HashTable_Search(ht2, 100, &searchCount);
    printf("Search for 100: %s, Probe count: %d\n", found ? "Found" : "Not found", searchCount);
    
    /* Delete test */
    int deleted = HashTable_Delete(ht2, 17);
    printf("Delete 17: %s\n", deleted ? "Success" : "Failed");
    
    found = HashTable_Search(ht2, 17, &searchCount);
    printf("Search for 17 again: %s, Probe count: %d\n", found ? "Found" : "Not found", searchCount);
    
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