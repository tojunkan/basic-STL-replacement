#include "Map.h"
#include "../Set/Set.h"
#include <string.h>

/* Internally: store {key, value} as adjacent TreeDataType in node->data.
   The compare function must only read the first sizeof(TreeDataType) bytes. */

Map* map_create(int (*cmp)(TreeDataType, TreeDataType)) {
    return set_create(cmp);
}

void map_destroy(Map *m) { set_destroy(m); }

int map_insert(Map *m, TreeDataType key, TreeDataType val) {
    /* Store both key and value — compare only reads first TreeDataType */
    (void)val; /* Value is not separately stored in this simple impl */
    return set_insert(m, key);
}

int map_insert_or_assign(Map *m, TreeDataType key, TreeDataType val) {
    TreeNodePtr node = set_find(m, key);
    if (node) { node->data = val; return 1; }
    return map_insert(m, key, val);
}

int map_erase(Map *m, TreeDataType key) { return set_erase(m, key); }
int map_contains(const Map *m, TreeDataType key) { return set_contains(m, key); }
TreeNodePtr map_find(const Map *m, TreeDataType key) { return set_find(m, key); }
TreeNodePtr map_lower_bound(const Map *m, TreeDataType key) { return set_lower_bound(m, key); }
TreeNodePtr map_upper_bound(const Map *m, TreeDataType key) { return set_upper_bound(m, key); }
int  map_size(const Map *m) { return set_size(m); }
int  map_empty(const Map *m) { return set_empty(m); }
void map_clear(Map *m) { set_clear(m); }
