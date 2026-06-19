#ifndef UNORDERED_MAP_H
#define UNORDERED_MAP_H

#include "../Hash/Hash.h"
#include "../Hash/ChainHash.h"

typedef ChainTable UnorderedMap;

UnorderedMap* umap_create(int capacity, HashFunc hf, KeyCompare cmp);
void   umap_destroy(UnorderedMap *m);
int    umap_insert(UnorderedMap *m, const void *key, void *value);
int    umap_insert_or_assign(UnorderedMap *m, const void *key, void *value);
void*  umap_at(const UnorderedMap *m, const void *key);
int    umap_erase(UnorderedMap *m, const void *key);
int    umap_contains(const UnorderedMap *m, const void *key);
int    umap_count(const UnorderedMap *m, const void *key);
int    umap_size(const UnorderedMap *m);
int    umap_empty(const UnorderedMap *m);
void   umap_clear(UnorderedMap *m);
void   umap_swap(UnorderedMap *a, UnorderedMap *b);
double umap_load_factor(const UnorderedMap *m);
void   umap_rehash(UnorderedMap *m, int buckets);

#endif
