#ifndef SET_H
#define SET_H

#include "../Tree/BinaryTree.h"
#include "../Tree/AVL.h"

/*
 * Set — STL-aligned ordered set (wrapper around AVL tree)
 *
 * Usage:
 *   #define ELEMENT_TYPE int
 *   #define ELEMENT_FORMAT "%d"
 *   #include "Set.h"
 */

typedef Tree Set;

Set* set_create(int (*cmp)(TreeDataType, TreeDataType));
void set_destroy(Set *s);
int  set_insert(Set *s, TreeDataType key);
int  set_erase(Set *s, TreeDataType key);
int  set_count(const Set *s, TreeDataType key);
int  set_contains(const Set *s, TreeDataType key);
TreeNodePtr set_find(const Set *s, TreeDataType key);
TreeNodePtr set_lower_bound(const Set *s, TreeDataType key);
TreeNodePtr set_upper_bound(const Set *s, TreeDataType key);
int  set_size(const Set *s);
int  set_empty(const Set *s);
void set_clear(Set *s);

#endif
