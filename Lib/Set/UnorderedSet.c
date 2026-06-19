#include "UnorderedSet.h"

UnorderedSet* uset_create(int capacity, HashFunc hf, KeyCompare cmp) {
    return chainCreate(capacity, hf, cmp);
}

void uset_destroy(UnorderedSet *s) { chainDestroy(s); }

int uset_insert(UnorderedSet *s, const void *key) {
    return chainInsert(s, key, NULL);  /* Set: no value needed */
}

int uset_erase(UnorderedSet *s, const void *key)   { return chainDelete(s, key); }
int uset_count(const UnorderedSet *s, const void *key) { return chainContains(s, key) ? 1 : 0; }
int uset_contains(const UnorderedSet *s, const void *key) { return chainContains(s, key); }
int uset_size(const UnorderedSet *s)     { return chainSize(s); }
int uset_empty(const UnorderedSet *s)    { return chainSize(s) == 0; }
void uset_clear(UnorderedSet *s)         { chainClear(s); }
double uset_load_factor(const UnorderedSet *s) { return chainLoadFactor(s); }

void uset_rehash(UnorderedSet *s, int buckets) {
    (void)s; (void)buckets;
    /* chainRehash is static — rehash happens automatically on insert */
}

void uset_swap(UnorderedSet *a, UnorderedSet *b) {
    UnorderedSet t = *a; *a = *b; *b = t;
}
