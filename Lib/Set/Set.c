#include "Set.h"

Set* set_create(int (*cmp)(TreeDataType, TreeDataType)) {
    Set *s = createTree();
    if (!s) return NULL;
    s->compare = cmp;
    return s;
}

void set_destroy(Set *s) { destroyTree(s); }

int set_insert(Set *s, TreeDataType key) { return avlInsert(s, key); }

int set_erase(Set *s, TreeDataType key) { return avlDelete(s, key); }

int set_count(const Set *s, TreeDataType key) {
    return set_contains(s, key) ? 1 : 0;
}

int set_contains(const Set *s, TreeDataType key) {
    return avlSearch(s, key) != NULL;
}

TreeNodePtr set_find(const Set *s, TreeDataType key) {
    return avlSearch(s, key);
}

TreeNodePtr set_lower_bound(const Set *s, TreeDataType key) {
    /* Walk the tree: find the first node with data >= key */
    if (!s || !s->root) return NULL;
    TreeNodePtr cur = s->root, result = NULL;
    while (cur) {
        int c = s->compare(cur->data, key);
        if (c >= 0) { result = cur; cur = cur->left; }
        else cur = cur->right;
    }
    return result;
}

TreeNodePtr set_upper_bound(const Set *s, TreeDataType key) {
    /* Walk the tree: find the first node with data > key */
    if (!s || !s->root) return NULL;
    TreeNodePtr cur = s->root, result = NULL;
    while (cur) {
        int c = s->compare(cur->data, key);
        if (c > 0) { result = cur; cur = cur->left; }
        else cur = cur->right;
    }
    return result;
}

int  set_size(const Set *s)  { return s ? s->count : 0; }
int  set_empty(const Set *s) { return !s || !s->root; }
void set_clear(Set *s)       { if (s) { destroySubtree(s->root); s->root = NULL; s->count = 0; } }
