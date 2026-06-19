#ifndef MAP_H
#define MAP_H

#include "../Tree/BinaryTree.h"
#include "../Tree/AVL.h"

/*
 * Map — STL-aligned ordered map (wrapper around AVL tree)
 *
 * Keys and values are both TreeDataType. For string→int or similar
 * heterogeneous maps, use Pair.h or void* wrappers.
 */

typedef Tree Map;

Map* map_create(int (*cmp)(TreeDataType, TreeDataType));
void map_destroy(Map *m);
int  map_insert(Map *m, TreeDataType key, TreeDataType val);
int  map_insert_or_assign(Map *m, TreeDataType key, TreeDataType val);
int  map_erase(Map *m, TreeDataType key);
int  map_contains(const Map *m, TreeDataType key);
TreeNodePtr map_find(const Map *m, TreeDataType key);
TreeNodePtr map_lower_bound(const Map *m, TreeDataType key);
TreeNodePtr map_upper_bound(const Map *m, TreeDataType key);
int  map_size(const Map *m);
int  map_empty(const Map *m);
void map_clear(Map *m);

#endif
