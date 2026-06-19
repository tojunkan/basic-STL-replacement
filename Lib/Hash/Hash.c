#include "Hash.h"

/* ========================================================================
   Hash Common Layer — Implementations

   Contains the built-in hash functions, comparison functions, probe
   functions, and the prime-number utility. These are strategy-agnostic:
   every hash table variant in Lib/Hash/ can use them.
   ======================================================================== */

/* ========================================================================
   Prime Number Utility
   ======================================================================== */

static int isPrime(int n) {
    if (n <= 1) return 0;
    if (n <= 3) return 1;
    if (n % 2 == 0 || n % 3 == 0) return 0;
    for (int i = 5; i * i <= n; i += 6)
        if (n % i == 0 || n % (i + 2) == 0) return 0;
    return 1;
}

int hashNextPrime(int n) {
    if (n < 7) return 7;
    while (!isPrime(n)) n++;
    return n;
}

/* ========================================================================
   Built-in Hash Functions
   ======================================================================== */

unsigned int hashInt(const void *key) {
    return (unsigned int)(*(const int*)key);
}

unsigned int hashString(const void *key) {
    /* djb2: simple, fast, good distribution */
    const unsigned char *str = (const unsigned char*)key;
    unsigned long hash = 5381;
    int c;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + c;  /* hash * 33 + c */
    return (unsigned int)hash;
}

unsigned int hashPointer(const void *key) {
    return (unsigned int)((uintptr_t)key);
}

/* ========================================================================
   Built-in Key Comparisons
   ======================================================================== */

int hashCompareInt(const void *a, const void *b) {
    int ia = *(const int*)a;
    int ib = *(const int*)b;
    return ia - ib;
}

int hashCompareString(const void *a, const void *b) {
    return strcmp((const char*)a, (const char*)b);
}

int hashComparePointer(const void *a, const void *b) {
    if (a == b) return 0;
    return (a < b) ? -1 : 1;
}

/* ========================================================================
   Built-in Probe Functions
   ======================================================================== */

int linearProbe(int hash, int step, int tableSize) {
    return (hash + step) % tableSize;
}

int quadraticProbe(int hash, int step, int tableSize) {
    int offset = step * step;
    return (hash + offset) % tableSize;
}

int doubleHashProbe(int hash, int step, int tableSize) {
    /*
     * Secondary hash: 1 + (hash % (tableSize - 1))
     * This ensures the step size is always coprime to tableSize
     * (which is prime), guaranteeing we probe all slots.
     */
    int hash2 = 1 + (hash % (tableSize - 1));
    return (hash + step * hash2) % tableSize;
}
