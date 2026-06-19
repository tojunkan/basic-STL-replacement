#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

/* ========== Type Definitions and Macros ========== */
#ifndef ELEMENT_TYPE
#define ELEMENT_TYPE int
#endif

#ifndef ELEMENT_FORMAT
#define ELEMENT_FORMAT "%d"
#endif

#ifndef INPUT_FORMAT
#define INPUT_FORMAT "%d"
#endif

#ifndef ELEMENT_NULL_MARK
#define ELEMENT_NULL_MARK -1
#endif

#ifndef TREE_NULL_SYMBOL
#define TREE_NULL_SYMBOL '@'
#endif

typedef ELEMENT_TYPE TreeDataType;

/* Node structure of the tree */
typedef struct TreeNode {
    TreeDataType data;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;
typedef TreeNode *TreeNodePtr;

/* Tree type structure */
typedef struct Tree {
    TreeNodePtr root;
    int count;  /* Number of nodes in the tree */
} Tree;

/* Visit function interface definitions */
typedef void (*VisitFunc)(TreeNodePtr node, void *ctx);
typedef void (*DepthVisitFunc)(TreeNodePtr node, int depth, void *ctx);
typedef void (*PathVisitFunc)(TreeNodePtr node, int *path, int depth, void *ctx);

/* Queue Node (for Level-Order Traversal) Realized by Linked List. */
typedef struct QueueNode {
    TreeNodePtr treeNode;
    struct QueueNode* next;
} QueueNode;

typedef struct {
    QueueNode* front;
    QueueNode* rear;
    int size;
} Queue;

/* ========== Function Declarations ========== */
Queue *createQueue();
void enqueue(Queue *q, TreeNode *node);
TreeNode *dequeue(Queue* q);
int isQueueEmpty(Queue *q);
void freeQueue(Queue *q);

/* ========== Queue Management Functions Implementation ========== */

/**
 * @brief Create a new queue
 * @return Pointer to the created queue, or NULL on failure
 */
Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = q->rear = NULL;
    q->size = 0;
    return q;
}

/**
 * @brief Enqueue a new element to the rear of the queue
 * @param q Pointer to the queue
 * @param node Tree node to be enqueued
 */
void enqueue(Queue* q, TreeNodePtr node) {
    QueueNode* newNode = (QueueNode*)malloc(sizeof(QueueNode));
    if(!newNode) return;
    newNode->treeNode = node;
    newNode->next = NULL;
    
    if (q->rear == NULL) {
        q->front = q->rear = newNode;
    } else {
        q->rear->next = newNode;
        q->rear = newNode;
    }
    q->size++;
}

/**
 * @brief Dequeue an element from the front of the queue
 * @param q Pointer to the queue
 * @return The dequeued tree node, or NULL if queue is empty
 */
TreeNodePtr dequeue(Queue* q) {
    if (q->front == NULL) return NULL;
    
    QueueNode* temp = q->front;
    TreeNodePtr node = temp->treeNode;
    q->front = q->front->next;
    
    if (q->front == NULL) q->rear = NULL;
    
    free(temp);
    q->size--;
    return node;
}

/**
 * @brief Check if the queue is empty
 * @param q Pointer to the queue
 * @return 1 if empty, 0 otherwise
 */
int isQueueEmpty(Queue* q) {
    return q->front == NULL;
}

/**
 * @brief Destroy the queue and free all memory
 * @param q Pointer to the queue
 */
void freeQueue(Queue* q) {
    while (!isQueueEmpty(q)) dequeue(q);
    free(q);
}

/* ========== Tree Management Functions Implementation ========== */

/**
 * @brief Create a new tree node with given data
 * @param data Data to be stored in the node
 * @return Pointer to the created tree node
 */
TreeNodePtr createTreeNode(TreeDataType data) {
    TreeNodePtr node = (TreeNodePtr)malloc(sizeof(TreeNode));
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

/**
 * @brief Create a new empty tree
 * @return Pointer to the created tree
 */
Tree* createTree() {
    Tree* tree = (Tree*)malloc(sizeof(Tree));
    tree->root = NULL;
    tree->count = 0;
    return tree;
}

/**
 * @brief Destroy a subtree and free all memory
 * @param root Root of the subtree to be destroyed
 */
void destroySubtree(TreeNodePtr root) {
    if (root == NULL) return;
    destroySubtree(root->left);
    destroySubtree(root->right);
    free(root);
}

/**
 * @brief Destroy a tree and free all memory
 * @param tree Pointer to the tree
 */
void destroyTree(Tree* tree) {
    if (tree == NULL) return;
    destroySubtree(tree->root);
    free(tree);
}

/** 
 * @brief Get the height of a tree/subtree
 * @param root Root of the tree/subtree
 * @return Height of the tree (height of single node is 1, empty tree is 0)
 */
int getHeight(TreeNodePtr root) {
    if (root == NULL) return 0;
    int leftHeight = getHeight(root->left);
    int rightHeight = getHeight(root->right);
    return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}

/**
 * @brief Count the number of nodes in a subtree
 * @param root Root of the subtree
 * @return Number of nodes in the subtree
 */
int countNodes(TreeNodePtr root) {
    if (root == NULL) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

/* ========== Tree Traversal Functions ========== */

/**
 * @brief Pre-order traversal of the tree
 * @param root Root of the tree/subtree
 * @param func Visit function to be called for each node
 * @param ctx Context pointer passed to the visit function
 */
void preOrder(TreeNodePtr root, VisitFunc func, void *ctx) {
    if (root == NULL) return;
    if(func) func(root, ctx);
    preOrder(root->left, func, ctx);
    preOrder(root->right, func, ctx);
}

/**
 * @brief In-order traversal of the tree
 * @param root Root of the tree/subtree
 * @param func Visit function to be called for each node
 * @param ctx Context pointer passed to the visit function
 */
void inOrder(TreeNodePtr root, VisitFunc func, void *ctx) {
    if (root == NULL) return;
    inOrder(root->left, func, ctx);
    if(func) func(root, ctx);
    inOrder(root->right, func, ctx);
}

/**
 * @brief Post-order traversal of the tree
 * @param root Root of the tree/subtree
 * @param func Visit function to be called for each node
 * @param ctx Context pointer passed to the visit function
 */
void postOrder(TreeNodePtr root, VisitFunc func, void *ctx) {
    if (root == NULL) return;
    postOrder(root->left, func, ctx);
    postOrder(root->right, func, ctx);
    if(func) func(root, ctx);
}

/**
 * @brief Level-order (BFS) traversal of the tree
 * @param root Root of the tree/subtree
 * @param func Visit function to be called for each node
 * @param ctx Context pointer passed to the visit function
 */
void levelOrder(TreeNodePtr root, VisitFunc func, void *ctx) {
    if (root == NULL) return;
    
    Queue* q = createQueue();
    enqueue(q, root);
    
    while (!isQueueEmpty(q)) {
        TreeNodePtr current = dequeue(q);
        if(func) func(current, ctx);
        
        if (current->left != NULL) enqueue(q, current->left);
        if (current->right != NULL) enqueue(q, current->right);
    }
    
    freeQueue(q);
}

/* ========== Tree Traversal Functions with Depth Information ========== */

/**
 * @brief Pre-order traversal with depth information
 * @param root Root of the tree/subtree
 * @param func Visit function to be called for each node
 * @param depth Current depth (root depth is typically 0)
 * @param ctx Context pointer passed to the visit function
 */
void preOrder_Depth(TreeNodePtr root, DepthVisitFunc func, int depth, void *ctx) {
    if (root == NULL) return;
    if(func) func(root, depth, ctx);
    preOrder_Depth(root->left, func, depth+1, ctx);
    preOrder_Depth(root->right, func, depth+1, ctx);
}

/**
 * @brief In-order traversal with depth information
 * @param root Root of the tree/subtree
 * @param func Visit function to be called for each node
 * @param depth Current depth (root depth is typically 0)
 * @param ctx Context pointer passed to the visit function
 */
void inOrder_Depth(TreeNodePtr root, DepthVisitFunc func, int depth, void *ctx) {
    if (root == NULL) return;
    inOrder_Depth(root->left, func, depth+1, ctx);
    if(func) func(root, depth, ctx);
    inOrder_Depth(root->right, func, depth+1, ctx);
}

/**
 * @brief Post-order traversal with depth information
 * @param root Root of the tree/subtree
 * @param func Visit function to be called for each node
 * @param depth Current depth (root depth is typically 0)
 * @param ctx Context pointer passed to the visit function
 */
void postOrder_Depth(TreeNodePtr root, DepthVisitFunc func, int depth, void *ctx) {
    if (root == NULL) return;
    postOrder_Depth(root->left, func, depth, ctx);
    postOrder_Depth(root->right, func, depth+1, ctx);
    if(func) func(root, depth+1, ctx);
}

/* ========== Tree Construction Functions ========== */

/**
 * @brief Find the index of a value in inorder array
 * @param arr Inorder array
 * @param start Start index of the search range
 * @param end End index of the search range
 * @param value Value to find
 * @return Index of the value, or -1 if not found
 */
int findIndex(TreeDataType arr[], int start, int end, TreeDataType value) {
    for (int i = start; i <= end; i++) {
        if (arr[i] == value) return i;
    }
    return -1;
}

/**
 * @brief Build a subtree from preorder and inorder arrays
 * @param preorder Preorder array
 * @param inorder Inorder array
 * @param preStart Start index in preorder array
 * @param inStart Start index in inorder array
 * @param inEnd End index in inorder array
 * @return Root of the constructed subtree
 */
TreeNodePtr buildSubtreeFromPreIn(TreeDataType preorder[], TreeDataType inorder[], 
                             int preStart, int inStart, int inEnd) {
    if (inStart > inEnd) return NULL;
    
    static int preIndex = 0;  /* Static variable to track preorder index */
    TreeNodePtr root = createTreeNode(preorder[preStart]);
    
    int inIndex = findIndex(inorder, inStart, inEnd, preorder[preStart]);
    
    /* Recursively construct left and right subtrees */
    root->left = buildSubtreeFromPreIn(preorder, inorder, 
                                    preStart + 1, inStart, inIndex - 1);
    root->right = buildSubtreeFromPreIn(preorder, inorder, 
                                     preStart + (inIndex - inStart) + 1, 
                                     inIndex + 1, inEnd);
    return root;
}

/**
 * @brief Build a tree from preorder and inorder arrays
 * @param preorder Preorder array
 * @param inorder Inorder array
 * @param n Number of nodes
 * @return Pointer to the constructed tree
 */
Tree* createTreeFromPreIn(TreeDataType preorder[], TreeDataType inorder[], int n) {
    Tree* tree = createTree();
    tree->root = buildSubtreeFromPreIn(preorder, inorder, 0, 0, n - 1);
    return tree;
}

/**
 * @brief Build a subtree from postorder and inorder arrays
 * @param postorder Postorder array
 * @param inorder Inorder array
 * @param postStart Start index in postorder array
 * @param postEnd End index in postorder array
 * @param inStart Start index in inorder array
 * @param inEnd End index in inorder array
 * @return Root of the constructed subtree
 */
TreeNodePtr buildSubtreeFromPostIn(TreeDataType postorder[], TreeDataType inorder[],
                             int postStart, int postEnd, int inStart, int inEnd) {
    if (inStart > inEnd) return NULL;
    
    TreeNodePtr root = createTreeNode(postorder[postEnd]);
    
    int inIndex = findIndex(inorder, inStart, inEnd, postorder[postEnd]);
    int leftTreeSize = inIndex - inStart;
    
    /* Recursively construct left and right subtrees */
    root->left = buildSubtreeFromPostIn(postorder, inorder,
                                     postStart, postStart + leftTreeSize - 1,
                                     inStart, inIndex - 1);
    root->right = buildSubtreeFromPostIn(postorder, inorder,
                                      postStart + leftTreeSize, postEnd - 1,
                                      inIndex + 1, inEnd);
    return root;
}

/**
 * @brief Build a tree from postorder and inorder arrays
 * @param postorder Postorder array
 * @param inorder Inorder array
 * @param n Number of nodes
 * @return Pointer to the constructed tree
 */
Tree* createTreeFromPostIn(TreeDataType postorder[], TreeDataType inorder[], int n) {
    Tree* tree = createTree();
    tree->root = buildSubtreeFromPostIn(postorder, inorder, 0, n - 1, 0, n - 1);
    return tree;
}

/**
 * @brief Helper function for building tree from extended string representation
 * @param str Extended string representation
 * @param index Current index in the string
 * @param count Pointer to counter for number of nodes created
 * @return Root of the constructed subtree
 */
TreeNodePtr buildTreeFromExtendedHelper(char* str, int* index, int *count) {
    if (str[*index] == '\0' || str[*index] == TREE_NULL_SYMBOL) {
        (*index)++;
        return NULL;
    }
    
    /* Skip spaces */
    while (str[*index] == ' ') (*index)++;

    if(str[*index] == TREE_NULL_SYMBOL)
    {
        (*index)++;
        return NULL;
    }
    
    /* Read data from string */
    TreeDataType data;
    sscanf(&str[*index], INPUT_FORMAT, &data);

    printf("found " ELEMENT_FORMAT " at index %d;\n", data, *index);

    TreeNodePtr root = createTreeNode(data);
    (*count)++;
    while(!isspace(str[*index]) && str[*index] != '\0')(*index)++;
    
    /* Recursively construct left and right subtrees */
    root->left = buildTreeFromExtendedHelper(str, index, count);
    root->right = buildTreeFromExtendedHelper(str, index, count);
    
    return root;
}

/**
 * @brief Build a tree from extended string representation
 * @param str Extended string representation (using '@' for null nodes)
 * @return Pointer to the constructed tree
 */
Tree* createTreeFromExtended(char* str) {
    Tree* tree = createTree();
    int index = 0, count = 0;
    tree->root = buildTreeFromExtendedHelper(str, &index, &count);
    tree->count = count;
    return tree;
}

/**
 * @brief Build a tree from level-order array representation
 * @param arr Level-order array
 * @param n Number of elements in array
 * @return Pointer to the constructed tree
 */
Tree* createTreeFromArray(TreeDataType arr[], int n) {
    if (n == 0) return createTree();
    
    Tree* tree = createTree();
    Queue* q = createQueue();
    
    tree->root = createTreeNode(arr[0]);
    enqueue(q, tree->root);
    
    int i = 1;
    while (i < n && !isQueueEmpty(q)) {
        TreeNodePtr current = dequeue(q);
        
        /* Add left child */
        if (i < n && arr[i] != ELEMENT_NULL_MARK) {
            current->left = createTreeNode(arr[i]);
            enqueue(q, current->left);
        }
        i++;
        
        /* Add right child */
        if (i < n && arr[i] != ELEMENT_NULL_MARK) {
            current->right = createTreeNode(arr[i]);
            enqueue(q, current->right);
        }
        i++;
    }
    
    freeQueue(q);
    return tree;
}


/* ========== Enhanced Tree Construction Functions ========== */

/**
 * @brief Comparison function type for TreeDataType
 */
typedef int (*TreeDataCompare)(TreeDataType a, TreeDataType b);

/**
 * @brief Simple comparison function for int-like types
 * @param a First value
 * @param b Second value
 * @return 0 if equal, non-zero otherwise
 */
static int compareTreeData(TreeDataType a, TreeDataType b) {
    if (sizeof(TreeDataType) == sizeof(int)) {
        int int_a = *(int*)&a;
        int int_b = *(int*)&b;
        return int_a - int_b;
    }
    
    /* Generic memory comparison */
    return memcmp(&a, &b, sizeof(TreeDataType));
}

/**
 * @brief Build a tree from parent-child relationship triplets
 * @param triplets Array of triplets, each containing (parent, left_child, right_child)
 * @param n Number of nodes (should equal number of triplets)
 * @param null_val Value representing null/empty child
 * @param compare Comparison function for TreeDataType (can be NULL for default)
 * @return Pointer to the constructed tree, or NULL on failure
 * 
 * @note Each triplet contains: (parent_data, left_child_data, right_child_data)
 * @note null_val indicates no child (e.g., -1 for int, NULL for pointers)
 * @note Root is the parent in the first triplet
 */
Tree* createTreeFromTriplets(TreeDataType (*triplets)[3], int n, 
                             TreeDataType null_val, 
                             TreeDataCompare compare) {
    /* Validate input parameters */
    if (n <= 0 || triplets == NULL) {
        fprintf(stderr, "Error: Invalid parameters for tree construction\n");
        return NULL;
    }
    
    /* Use provided compare function or default */
    TreeDataCompare comp_func = compare;
    if (comp_func == NULL) {
        comp_func = compareTreeData;
    }
    
    /* Create the tree structure */
    Tree* tree = createTree();
    if (tree == NULL) {
        fprintf(stderr, "Error: Failed to create tree structure\n");
        return NULL;
    }
    
    /* Create arrays for child relationships and node data */
    int* lchild = (int*)malloc(sizeof(int) * n);
    int* rchild = (int*)malloc(sizeof(int) * n);
    TreeDataType* node_data = (TreeDataType*)malloc(sizeof(TreeDataType) * n);
    int* parent_count = (int*)calloc(n, sizeof(int)); /* Track parent-child relationships */
    
    if (lchild == NULL || rchild == NULL || node_data == NULL || parent_count == NULL) {
        fprintf(stderr, "Error: Memory allocation failed for arrays\n");
        if (lchild) free(lchild);
        if (rchild) free(rchild);
        if (node_data) free(node_data);
        if (parent_count) free(parent_count);
        destroyTree(tree);
        return NULL;
    }
    
    /* Initialize all child indices to -1 */
    for (int i = 0; i < n; i++) {
        lchild[i] = -1;
        rchild[i] = -1;
    }
    
    /* First, collect all unique node data */
    int unique_count = 0;
    
    for (int i = 0; i < n; i++) {
        TreeDataType parent = triplets[i][0];
        TreeDataType left = triplets[i][1];
        TreeDataType right = triplets[i][2];
        
        /* Check if parent already exists in node_data */
        int parent_index = -1;
        for (int j = 0; j < unique_count; j++) {
            if (comp_func(parent, node_data[j]) == 0) {
                parent_index = j;
                break;
            }
        }
        
        /* If not found, add to node_data */
        if (parent_index == -1) {
            if (unique_count >= n) {
                fprintf(stderr, "Error: More unique nodes than expected\n");
                free(lchild);
                free(rchild);
                free(node_data);
                free(parent_count);
                destroyTree(tree);
                return NULL;
            }
            parent_index = unique_count;
            node_data[unique_count++] = parent;
        }
        
        /* Process left child */
        if (comp_func(left, null_val) != 0) {
            int left_index = -1;
            
            /* Find or add left child */
            for (int j = 0; j < unique_count; j++) {
                if (comp_func(left, node_data[j]) == 0) {
                    left_index = j;
                    break;
                }
            }
            
            if (left_index == -1) {
                if (unique_count >= n) {
                    fprintf(stderr, "Error: More unique nodes than expected\n");
                    free(lchild);
                    free(rchild);
                    free(node_data);
                    free(parent_count);
                    destroyTree(tree);
                    return NULL;
                }
                left_index = unique_count;
                node_data[unique_count++] = left;
            }
            
            lchild[parent_index] = left_index;
            parent_count[left_index]++;
        }
        
        /* Process right child */
        if (comp_func(right, null_val) != 0) {
            int right_index = -1;
            
            /* Find or add right child */
            for (int j = 0; j < unique_count; j++) {
                if (comp_func(right, node_data[j]) == 0) {
                    right_index = j;
                    break;
                }
            }
            
            if (right_index == -1) {
                if (unique_count >= n) {
                    fprintf(stderr, "Error: More unique nodes than expected\n");
                    free(lchild);
                    free(rchild);
                    free(node_data);
                    free(parent_count);
                    destroyTree(tree);
                    return NULL;
                }
                right_index = unique_count;
                node_data[unique_count++] = right;
            }
            
            rchild[parent_index] = right_index;
            parent_count[right_index]++;
        }
    }
    
    /* Validate tree structure */
    int root_count = 0;
    int root_index = -1;
    
    for (int i = 0; i < unique_count; i++) {
        if (parent_count[i] == 0) {
            root_count++;
            root_index = i;
        } else if (parent_count[i] > 1) {
            fprintf(stderr, "Error: Node %d has multiple parents\n", i);
            free(lchild);
            free(rchild);
            free(node_data);
            free(parent_count);
            destroyTree(tree);
            return NULL;
        }
    }
    
    if (root_count != 1) {
        fprintf(stderr, "Error: Tree should have exactly one root, found %d\n", root_count);
        free(lchild);
        free(rchild);
        free(node_data);
        free(parent_count);
        destroyTree(tree);
        return NULL;
    }
    
    /* Create tree nodes */
    TreeNodePtr* node_arr = (TreeNodePtr*)malloc(sizeof(TreeNodePtr) * unique_count);
    if (node_arr == NULL) {
        fprintf(stderr, "Error: Memory allocation failed for node array\n");
        free(lchild);
        free(rchild);
        free(node_data);
        free(parent_count);
        destroyTree(tree);
        return NULL;
    }
    
    for (int i = 0; i < unique_count; i++) {
        node_arr[i] = createTreeNode(node_data[i]);
        if (node_arr[i] == NULL) {
            fprintf(stderr, "Error: Failed to create node %d\n", i);
            for (int j = 0; j < i; j++) {
                free(node_arr[j]);
            }
            free(node_arr);
            free(lchild);
            free(rchild);
            free(node_data);
            free(parent_count);
            destroyTree(tree);
            return NULL;
        }
    }
    
    /* Connect nodes */
    for (int i = 0; i < unique_count; i++) {
        if (lchild[i] != -1) {
            if (lchild[i] < 0 || lchild[i] >= unique_count) {
                fprintf(stderr, "Error: Invalid left child index %d\n", lchild[i]);
                for (int j = 0; j < unique_count; j++) {
                    free(node_arr[j]);
                }
                free(node_arr);
                free(lchild);
                free(rchild);
                free(node_data);
                free(parent_count);
                destroyTree(tree);
                return NULL;
            }
            node_arr[i]->left = node_arr[lchild[i]];
        }
        
        if (rchild[i] != -1) {
            if (rchild[i] < 0 || rchild[i] >= unique_count) {
                fprintf(stderr, "Error: Invalid right child index %d\n", rchild[i]);
                for (int j = 0; j < unique_count; j++) {
                    free(node_arr[j]);
                }
                free(node_arr);
                free(lchild);
                free(rchild);
                free(node_data);
                free(parent_count);
                destroyTree(tree);
                return NULL;
            }
            node_arr[i]->right = node_arr[rchild[i]];
        }
    }
    
    /* Set root and count */
    tree->root = node_arr[root_index];
    tree->count = unique_count;
    
    /* Free temporary arrays */
    free(lchild);
    free(rchild);
    free(node_data);
    free(parent_count);
    free(node_arr);
    
    return tree;
}

/* ========== Alternative Simplified Version ========== */

/**
 * @brief Simplified version for building tree from int-like data
 * @param triplets Array of triplets (parent, left, right) as integers
 * @param n Number of nodes
 * @param null_mark Integer value representing null child
 * @return Pointer to the constructed tree, or NULL on failure
 * 
 * @note This version assumes TreeDataType is int-like
 * @note For more complex types, use createTreeFromTriplets with custom compare
 */
Tree* createTreeFromIntTriplets(int (*triplets)[3], int n, int null_mark) {
    if (n <= 0 || triplets == NULL) {
        fprintf(stderr, "Error: Invalid parameters\n");
        return NULL;
    }
    
    /* Convert int triplets to TreeDataType triplets */
    TreeDataType (*typed_triplets)[3] = (TreeDataType (*)[3])malloc(sizeof(TreeDataType) * 3 * n);
    if (typed_triplets == NULL) {
        fprintf(stderr, "Error: Memory allocation failed\n");
        return NULL;
    }
    
    for (int i = 0; i < n; i++) {
        typed_triplets[i][0] = (TreeDataType)triplets[i][0];
        typed_triplets[i][1] = (triplets[i][1] == null_mark) ? 
                               (TreeDataType)ELEMENT_NULL_MARK : (TreeDataType)triplets[i][1];
        typed_triplets[i][2] = (triplets[i][2] == null_mark) ? 
                               (TreeDataType)ELEMENT_NULL_MARK : (TreeDataType)triplets[i][2];
    }
    
    TreeDataType null_val = (TreeDataType)ELEMENT_NULL_MARK;
    Tree* result = createTreeFromTriplets(typed_triplets, n, null_val, NULL);
    
    free(typed_triplets);
    return result;
}

/* ========== Tree Printing Functions ========== */

/* Configuration structure for tree printing */
typedef struct{
    int indent;           /* Number of spaces for indentation */
    char L_sign;          /* Character for left child indicator */
    char R_sign;          /* Character for right child indicator */
    char wait_sign;       /* Character for continuation line */
    char leaf_sign;       /* Character for leaf connection */
} PrintCtx;

/**
 * @brief Print connection lines based on the given code
 * @param code Line type code
 * @param config Printing configuration
 */
void print_lines(int code, PrintCtx *config)
{
    switch (code)
    {
    case 0: printf("%c", ' '); break;
    case 1: printf("%c", config->wait_sign); break;
    case 2: printf("%c", config->L_sign); break;
    case 3: printf("%c", config->R_sign); break;
    default: break;
    }
    for(int i=1;i<config->indent;i++) printf("%c", (code>1) ? config->leaf_sign : ' ');
}

/**
 * @brief In-order traversal that records the path (left/right choices)
 * @param root Root of the tree/subtree
 * @param func Visit function to be called for each node
 * @param path Array storing the path (0 for left, 1 for right)
 * @param depth Current depth
 * @param ctx Context pointer passed to the visit function
 */
void inOrder_Path(TreeNodePtr root, PathVisitFunc func, int *path, int depth, void *ctx) {
    if (root == NULL) return;
    path[depth] = 0;
    inOrder_Path(root->left, func, path, depth+1, ctx);
    if(func) func(root, path, depth, ctx);
    path[depth] = 1;
    inOrder_Path(root->right, func, path, depth+1, ctx);
}

/**
 * @brief Visit function for printing a tree node with graphical representation
 * @param node Node to be printed
 * @param path Array storing the path to this node
 * @param depth Depth of the node
 * @param ctx Context pointer (PrintCtx configuration)
 */
void printTreeNodeGraphical(TreeNodePtr node, int *path, int depth, void *ctx)
{
    PrintCtx *cfg = (PrintCtx *)ctx;
    if(!path || depth<0) return;
    for(int i=0;i<depth-1;i++)
    {
        if(path[i+1] == path[i]) print_lines(0, cfg);
        else print_lines(1, cfg);
    }
    if(depth > 0) print_lines(2 + path[depth-1], cfg);
    /* 0 means Left child, 1 means Right child */
    printf(ELEMENT_FORMAT "\n", node->data);
}

/**
 * @brief Print the tree structure graphically
 * @param tree Pointer to the tree
 * @param ctx Printing configuration
 */
void printTree(Tree *tree, PrintCtx *ctx)
{
    int depth = getHeight(tree->root);
    int *path_arr = (int*)malloc(sizeof(int) * depth);
    inOrder_Path(tree->root, printTreeNodeGraphical, path_arr, 0, (void *)ctx);
    free(path_arr);
}

/**
 * @brief Simple visit function for printing node data
 * @param node Node to be printed
 * @param ctx Context pointer (unused)
 */
void printTreeNode(TreeNodePtr node, void *ctx)
{
    (void)ctx;
    printf(ELEMENT_FORMAT " ", node->data);
}

/* ========== Global Variables and Configuration ========== */

/* Default printing configuration */
PrintCtx printconfig = {4, 'L', 'R', '|', '-'};

/* 示例使用函数 */
void demoTreeOperations() {
    printf("=== 二叉树数据结构演示 ===\n\n");

    /* 示例1：从数组构建树 */
    printf("1. 从数组构建树（层次遍历）:\n");
    int arr[] = {1, 2, 3, 4, 5, 6, 7};
    Tree* tree1 = createTreeFromArray(arr, 7);

    
    printf("前序遍历: "); preOrder(tree1->root, printTreeNode, NULL); printf("\n");
    printf("中序遍历: "); inOrder(tree1->root, printTreeNode, NULL); printf("\n");
    printf("后序遍历: "); postOrder(tree1->root, printTreeNode, NULL); printf("\n");
    printf("广度优先遍历: "); levelOrder(tree1->root, printTreeNode, NULL); printf("\n");
    
    printf("\n树形结构:\n");
    printTree(tree1, &printconfig);
    
    /* 示例2：从前序和中序构建树 */
    printf("\n2. 从前序和中序构建树:\n");
    int preorder[] = {3, 9, 20, 15, 7};
    int inorder[] = {9, 3, 15, 20, 7};
    Tree* tree2 = createTreeFromPreIn(preorder, inorder, 5);
    printTree(tree2, &printconfig);
    
    printf("前序遍历验证: "); preOrder(tree2->root, printTreeNode, NULL); printf("\n");
    
    /* 示例3：从扩充二叉树构建 */
    printf("\n3. 从扩充二叉树构建（使用'@'表示空节点）:\n");
    printf("   示例输入: \"1 2 4 @ @ 5 @ @ 3 @ 6 @ @\"\n");
    const char* extendedStr = "1 2 4 @ @ 5 @ @ 3 @ 6 @ @";
    Tree* tree3 = createTreeFromExtended((char *)extendedStr);

    printTree(tree3, &printconfig);
    
    printf("前序遍历结果: "); preOrder(tree3->root, printTreeNode, NULL); printf("\n");
    
    /* 示例4：从后序和中序构建树 */
    printf("\n4. 从后序和中序构建树:\n");
    int postorder[] = {9, 15, 7, 20, 3};
    Tree* tree4 = createTreeFromPostIn(postorder, inorder, 5);
    printTree(tree4, &printconfig);
    printf("后序遍历验证: "); postOrder(tree4->root, printTreeNode, NULL); printf("\n");
    
    /* 清理资源 */
    destroyTree(tree1);
    destroyTree(tree2);
    destroyTree(tree3);
    destroyTree(tree4);
}

/* 增强的演示函数 */
void demoEnhancedTreePrinting() {
    printf("=== 增强的树形打印演示 ===\n\n");
    
    // 构建测试树
    int arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
    Tree* tree = createTreeFromArray(arr, 15);
    

    printTree(tree, &printconfig);
    printf("树的基本信息:\n");
    printf("节点总数: %d\n", countNodes(tree->root));
    printf("树的高度: %d\n\n", getHeight(tree->root));
    
    destroyTree(tree);
}


/* ========== Test Functions for Tree Construction ========== */

/**
 * @brief Create a simple tree for testing
 * @return Pointer to the test tree
 */
Tree* createTestTree1() {
    printf("Test 1: Normal binary tree (3 nodes)\n");
    
    int triplets[3][3] = {
        {10, 20, 30},  /* Node 10 with children 20 and 30 */
        {20, -1, -1},  /* Node 20 is a leaf */
        {30, -1, -1}   /* Node 30 is a leaf */
    };
    
    int n = 3;
    int null_mark = -1;
    
    Tree* tree = createTreeFromIntTriplets(triplets, n, null_mark);
    
    if (tree) {
        printf("Tree created successfully\n");
        printf("Expected structure: 10 is root, with left child 20, right child 30\n");
    } else {
        printf("Failed to create tree\n");
    }
    
    return tree;
}

/**
 * @brief Create a deeper tree for testing
 * @return Pointer to the test tree
 */
Tree* createTestTree2() {
    printf("\nTest 2: Deeper binary tree (7 nodes, complete tree)\n");
    
    int triplets[7][3] = {
        {1, 2, 3},     /* Node 1: children 2, 3 */
        {2, 4, 5},     /* Node 2: children 4, 5 */
        {3, 6, 7},     /* Node 3: children 6, 7 */
        {4, -1, -1},   /* Leaves */
        {5, -1, -1},
        {6, -1, -1},
        {7, -1, -1}
    };
    
    int n = 7;
    int null_mark = -1;
    
    Tree* tree = createTreeFromIntTriplets(triplets, n, null_mark);
    
    if (tree) {
        printf("Tree created successfully\n");
        printf("Expected: Complete binary tree of height 3\n");
    } else {
        printf("Failed to create tree\n");
    }
    
    return tree;
}

/**
 * @brief Create a left-skewed tree
 * @return Pointer to the test tree
 */
Tree* createTestTree3() {
    printf("\nTest 3: Left-skewed tree (5 nodes, all left children)\n");
    
    int triplets[5][3] = {
        {100, 90, -1},  /* Only left child */
        {90, 80, -1},
        {80, 70, -1},
        {70, 60, -1},
        {60, -1, -1}
    };
    
    int n = 5;
    int null_mark = -1;
    
    Tree* tree = createTreeFromIntTriplets(triplets, n, null_mark);
    
    if (tree) {
        printf("Tree created successfully\n");
        printf("Expected: Linear chain to the left\n");
    } else {
        printf("Failed to create tree\n");
    }
    
    return tree;
}

/**
 * @brief Test with invalid null mark (using 0 instead of -1)
 * @return Pointer to the test tree
 */
Tree* createTestTree4() {
    printf("\nTest 4: Different null mark (0 instead of -1)\n");
    
    int triplets[3][3] = {
        {5, 3, 8},
        {3, 0, 0},  /* 0 as null mark */
        {8, 0, 0}
    };
    
    int n = 3;
    int null_mark = 0;  /* Different null mark */
    
    Tree* tree = createTreeFromIntTriplets(triplets, n, null_mark);
    
    if (tree) {
        printf("Tree created successfully with null mark = 0\n");
    } else {
        printf("Failed to create tree (expected, as ELEMENT_NULL_MARK is -1)\n");
    }
    
    return tree;
}

/**
 * @brief Test with duplicate parent definitions
 * @return Pointer to the test tree
 */
Tree* createTestTree5() {
    printf("\nTest 5: Tree with duplicate parent entries\n");
    
    int triplets[4][3] = {
        {1, 2, 3},     /* First definition of node 1 */
        {1, 4, 5},     /* Second definition of node 1 (should overwrite?) */
        {2, -1, -1},
        {3, -1, -1}
    };
    
    int n = 4;
    int null_mark = -1;
    
    Tree* tree = createTreeFromIntTriplets(triplets, n, null_mark);
    
    if (tree) {
        printf("Tree created (behavior depends on implementation)\n");
    } else {
        printf("Failed to create tree (might reject duplicates)\n");
    }
    
    return tree;
}

/**
 * @brief Test with empty tree (n = 0)
 * @return Pointer to the test tree
 */
Tree* createTestTree6() {
    printf("\nTest 6: Empty tree (n = 0)\n");
    
    int (*triplets)[3] = NULL;
    int n = 0;
    int null_mark = -1;
    
    Tree* tree = createTreeFromIntTriplets(triplets, n, null_mark);
    
    if (tree) {
        printf("Tree created (should be empty)\n");
    } else {
        printf("Failed to create tree (expected for n=0)\n");
    }
    
    return tree;
}

/**
 * @brief Test with invalid child index
 * @return Pointer to the test tree
 */
Tree* createTestTree7() {
    printf("\nTest 7: Tree with invalid child index (out of bounds)\n");
    
    int triplets[3][3] = {
        {1, 2, 3},     /* Node 1 has children 2 and 3 */
        {2, -1, -1},
        /* Missing node 3 definition */
    };
    
    int n = 2;  /* Only defined 2 nodes, but node 1 references node 3 */
    int null_mark = -1;
    
    Tree* tree = createTreeFromIntTriplets(triplets, n, null_mark);
    
    if (tree) {
        printf("Tree created (implementation may handle missing nodes)\n");
    } else {
        printf("Failed to create tree (expected due to missing node 3)\n");
    }
    
    return tree;
}

/**
 * @brief Test with circular reference
 * @return Pointer to the test tree
 */
Tree* createTestTree8() {
    printf("\nTest 8: Tree with circular reference (1->2->1)\n");
    
    int triplets[2][3] = {
        {1, 2, -1},    /* Node 1's left child is 2 */
        {2, 1, -1}     /* Node 2's left child is 1 (circular) */
    };
    
    int n = 2;
    int null_mark = -1;
    
    Tree* tree = createTreeFromIntTriplets(triplets, n, null_mark);
    
    if (tree) {
        printf("Tree created (circular reference not detected)\n");
    } else {
        printf("Failed to create tree (may detect circular reference)\n");
    }
    
    return tree;
}

/**
 * @brief Test with generic TreeDataType triplets
 * @return Pointer to the test tree
 */
Tree* createTestTree9() {
    printf("\nTest 9: Using createTreeFromTriplets with TreeDataType\n");
    
    /* Create triplets with TreeDataType */
    TreeDataType triplets[3][3] = {
        {100, 50, 150},
        {50, 25, 75},
        {150, 125, 175}
    };
    
    int n = 3;
    TreeDataType null_val = (TreeDataType)-1;  /* Using -1 as null */
    
    Tree* tree = createTreeFromTriplets(triplets, n, null_val, NULL);
    
    if (tree) {
        printf("Tree created successfully with generic function\n");
    } else {
        printf("Failed to create tree\n");
    }
    
    return tree;
}

/**
 * @brief Run all test cases
 */
void runAllTreeTests() {
    printf("=== Running Tree Construction Tests ===\n\n");
    
    /* Test configuration for printing */
    PrintCtx config = {4, 'L', 'R', '|', '-'};
    
    /* Test 1: Normal binary tree */
    Tree* tree1 = createTestTree1();
    if (tree1) {
        printTree(tree1, &config);
        
        /* Verify with traversals */
        printf("Pre-order: ");
        preOrder(tree1->root, printTreeNode, NULL);
        printf("\n");
        
        printf("In-order: ");
        inOrder(tree1->root, printTreeNode, NULL);
        printf("\n");
        
        printf("Post-order: ");
        postOrder(tree1->root, printTreeNode, NULL);
        printf("\n");
        
        printf("Level-order: ");
        levelOrder(tree1->root, printTreeNode, NULL);
        printf("\n");
        
        destroyTree(tree1);
    }
    
    /* Test 2: Deeper tree */
    Tree* tree2 = createTestTree2();
    if (tree2) {
        printf("\nTree structure:\n");
        printTree(tree2, &config);
        
        printf("Height: %d\n", getHeight(tree2->root));
        printf("Node count: %d\n", countNodes(tree2->root));
        
        destroyTree(tree2);
    }
    
    /* Test 3: Left-skewed tree */
    Tree* tree3 = createTestTree3();
    if (tree3) {
        printf("\nTree structure:\n");
        printTree(tree3, &config);
        
        printf("Height: %d\n", getHeight(tree3->root));
        printf("Is this a left-skewed tree? %s\n", 
               (tree3->root->right == NULL) ? "Yes" : "No");
        
        destroyTree(tree3);
    }
    
    /* Test 4: Different null mark */
    Tree* tree4 = createTestTree4();
    if (tree4) {
        printf("\nTree structure:\n");
        printTree(tree4, &config);
        destroyTree(tree4);
    }
    
    /* Test 5: Duplicate parent */
    Tree* tree5 = createTestTree5();
    if (tree5) {
        printf("\nTree structure:\n");
        printTree(tree5, &config);
        destroyTree(tree5);
    }
    
    /* Test 6: Empty tree */
    Tree* tree6 = createTestTree6();
    if (tree6) {
        printf("\nTree structure (should be empty):\n");
        printTree(tree6, &config);
        destroyTree(tree6);
    }
    
    /* Test 7: Invalid child index */
    Tree* tree7 = createTestTree7();
    if (tree7) {
        printf("\nTree structure:\n");
        printTree(tree7, &config);
        destroyTree(tree7);
    }
    
    /* Test 8: Circular reference */
    Tree* tree8 = createTestTree8();
    if (tree8) {
        printf("\nTree structure (circular):\n");
        printTree(tree8, &config);
        
        /* Try to traverse (might infinite loop if circular) */
        printf("Pre-order (first 10 nodes): ");
        int count = 0;
        Queue* q = createQueue();
        enqueue(q, tree8->root);
        
        while (!isQueueEmpty(q) && count < 10) {
            TreeNodePtr current = dequeue(q);
            printf("%d ", current->data);
            count++;
            
            if (current->left) enqueue(q, current->left);
            if (current->right) enqueue(q, current->right);
        }
        freeQueue(q);
        printf("\n");
        
        destroyTree(tree8);
    }
    
    /* Test 9: Generic function */
    Tree* tree9 = createTestTree9();
    if (tree9) {
        printf("\nTree structure:\n");
        printTree(tree9, &config);
        
        printf("BST verification (should be in order): ");
        inOrder(tree9->root, printTreeNode, NULL);
        printf("\n");
        
        destroyTree(tree9);
    }
    
    printf("\n=== All Tests Completed ===\n");
}

/* ========== Test Edge Cases with Custom Configuration ========== */

/**
 * @brief Test tree printing with different configurations
 */
void testTreePrintingConfigs() {
    printf("\n=== Testing Different Print Configurations ===\n");
    
    /* Create a test tree */
    int triplets[5][3] = {
        {5, 3, 8},
        {3, 2, 4},
        {8, 7, 9},
        {2, -1, -1},
        {4, -1, -1}
    };
    
    Tree* tree = createTreeFromIntTriplets(triplets, 5, -1);
    if (!tree) {
        printf("Failed to create test tree\n");
        return;
    }
    
    /* Test 1: Default configuration */
    printf("\n1. Default configuration:\n");
    PrintCtx config1 = {4, 'L', 'R', '|', '-'};
    printTree(tree, &config1);
    
    /* Test 2: Compact configuration */
    printf("\n2. Compact configuration (indent=2):\n");
    PrintCtx config2 = {2, 'l', 'r', '|', ' '};
    printTree(tree, &config2);
    
    /* Test 3: Fancy Unicode characters */
    // printf("\n3. Unicode configuration:\n");
    // PrintCtx config3 = {4, '└', '┌', '│', '─'}; /* └, ┌, │, ─ */
    /* Note: Might not display correctly on all terminals */
    
    /* Test 4: ASCII only */
    printf("\n4. ASCII-only configuration:\n");
    PrintCtx config4 = {4, '<', '>', '|', '-'};
    printTree(tree, &config4);
    
    destroyTree(tree);
}

/* 主函数 - 测试 */
int main() {
    demoTreeOperations();
        
    // 新的增强打印演示
    demoEnhancedTreePrinting();

    runAllTreeTests();

    testTreePrintingConfigs();
    return 0;
}
