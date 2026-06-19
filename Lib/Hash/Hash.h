#ifndef HASH_H
#define HASH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

/* ========================================================================
   Hash Common Layer — Type Definitions & Built-in Functions

   This is the shared foundation for all hash table variants in Lib/Hash/.
   It defines the function pointer types, the key-value pair struct, and
   a library of ready-to-use hash / compare / probe functions.

   Strategy-specific headers (OAHash.h, ChainHash.h, BSTHash.h) include
   this file and build on these types with their own structs and APIs.
   ======================================================================== */

/* ========== Function Pointer Types ========== */

/** Hash function: maps a key pointer to an unsigned 32-bit hash code */
typedef unsigned int (*HashFunc)(const void *key);

/** Key comparison: returns 0 when keys are equal, non-zero otherwise */
typedef int (*KeyCompare)(const void *a, const void *b);

/**
 * Probe function for open addressing.
 * @param hash       Initial hash value (hashFunc(key) mod tableSize)
 * @param step       Current step number (0, 1, 2, ...)
 * @param tableSize  Size of the hash table
 * @return           Next probe position (always in [0, tableSize))
 */
typedef int (*ProbeFunc)(int hash, int step, int tableSize);

/* ========== Common Structures ========== */

/** A single key-value pair stored in any hash table variant */
typedef struct {
    const void *key;
    void       *value;
} HashPair;

/* ========== Prime Utility ========== */

/** Return the smallest prime >= n (useful for table sizing). Minimum result: 7. */
int hashNextPrime(int n);

/* ========== Built-in Hash Functions ========== */

unsigned int hashInt(const void *key);       /* *(const int*)key      */
unsigned int hashString(const void *key);    /* djb2 algorithm         */
unsigned int hashPointer(const void *key);   /* (uintptr_t)key        */

/* ========== Built-in Key Comparisons ========== */

int hashCompareInt(const void *a, const void *b);       /* *(const int*)a - *(const int*)b */
int hashCompareString(const void *a, const void *b);    /* strcmp(a, b)                    */
int hashComparePointer(const void *a, const void *b);   /* pointer ordering                */

/* ========== Built-in Probe Functions (for Open Addressing) ========== */

int linearProbe(int hash, int step, int tableSize);
int quadraticProbe(int hash, int step, int tableSize);
int doubleHashProbe(int hash, int step, int tableSize);

#endif /* HASH_H */
