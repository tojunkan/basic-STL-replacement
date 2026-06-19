#ifndef UNORDERED_SET_H
#define UNORDERED_SET_H

#include "../Hash/Hash.h"
#include "../Hash/ChainHash.h"

/*
 * UnorderedSet — STL-aligned unordered set (wrapper around ChainHash)
 *
 * Uses void* keys. Caller provides HashFunc + KeyCompare.
 */

typedef ChainTable UnorderedSet;

UnorderedSet* uset_create(int capacity, HashFunc hf, KeyCompare cmp);
void  uset_destroy(UnorderedSet *s);
int   uset_insert(UnorderedSet *s, const void *key);
int   uset_erase(UnorderedSet *s, const void *key);
int   uset_count(const UnorderedSet *s, const void *key);
int   uset_contains(const UnorderedSet *s, const void *key);
int   uset_size(const UnorderedSet *s);
int   uset_empty(const UnorderedSet *s);
void  uset_clear(UnorderedSet *s);
void  uset_swap(UnorderedSet *a, UnorderedSet *b);
double uset_load_factor(const UnorderedSet *s);
void  uset_rehash(UnorderedSet *s, int buckets);

#endif
