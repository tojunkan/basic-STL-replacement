#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ========== 可配置的数据类型定义 ========== */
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

/* 数据类型的别名 */
typedef ELEMENT_TYPE TreeDataType;

/* 树节点结构体 */
typedef struct TreeNode {
    TreeDataType data;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

/* 树结构体（封装根节点） */
typedef struct Tree {
    TreeNode* root;
    int count;  // 节点计数
} Tree;

/* 队列节点（用于广度优先遍历） */
typedef struct QueueNode {
    TreeNode* treeNode;
    struct QueueNode* next;
} QueueNode;

typedef struct {
    QueueNode* front;
    QueueNode* rear;
    int size;
} Queue;

/* ========== 队列操作函数 ========== */
Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = q->rear = NULL;
    q->size = 0;
    return q;
}

void enqueue(Queue* q, TreeNode* node) {
    QueueNode* newNode = (QueueNode*)malloc(sizeof(QueueNode));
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

TreeNode* dequeue(Queue* q) {
    if (q->front == NULL) return NULL;
    
    QueueNode* temp = q->front;
    TreeNode* node = temp->treeNode;
    q->front = q->front->next;
    
    if (q->front == NULL) q->rear = NULL;
    
    free(temp);
    q->size--;
    return node;
}

int isQueueEmpty(Queue* q) {
    return q->front == NULL;
}

void freeQueue(Queue* q) {
    while (!isQueueEmpty(q)) dequeue(q);
    free(q);
}

/* ========== 树的基本操作函数 ========== */

/* 创建新节点 */
TreeNode* createTreeNode(TreeDataType data) {
    TreeNode* node = (TreeNode*)malloc(sizeof(TreeNode));
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

/* 创建空树 */
Tree* createTree() {
    Tree* tree = (Tree*)malloc(sizeof(Tree));
    tree->root = NULL;
    tree->count = 0;
    return tree;
}

/* 销毁树 */
void destroySubtree(TreeNode* root) {
    if (root == NULL) return;
    destroySubtree(root->left);
    destroySubtree(root->right);
    free(root);
}

void destroyTree(Tree* tree) {
    if (tree == NULL) return;
    destroySubtree(tree->root);
    free(tree);
}

/* 获取树的高度 */
int getHeight(TreeNode* root) {
    if (root == NULL) return 0;
    int leftHeight = getHeight(root->left);
    int rightHeight = getHeight(root->right);
    return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}

inline int isEmptyTree(Tree* tree) {return tree->root == NULL;}

/* ========== 遍历函数 ========== */

inline void print_TreeNodeDetail(TreeNode* node, int end) {
    printf(ELEMENT_FORMAT " " , node->data);
    printf("\nleft: %p\nright: %p%c", node->left, node->right, end?'\0':'\n');
}
inline void print_TreeNodeVal(TreeNode* node, int end) {
    printf(ELEMENT_FORMAT "%c" , node->data, end?'\0':' ');
}
inline void print_TreeNode(TreeNode* node, int end, void printfunc(TreeNode* node, int end)) {
    // printf("!!!====!!!!\n");
    printfunc(node, end);
}

/* 前序遍历 */
void preorderTraversal(TreeNode* root) {
    if (root == NULL) return;
    printf(ELEMENT_FORMAT " ", root->data);
    preorderTraversal(root->left);
    preorderTraversal(root->right);
}

/* 中序遍历 */
void inorderTraversal(TreeNode* root) {
    if (root == NULL) return;
    inorderTraversal(root->left);
    printf(ELEMENT_FORMAT " ", root->data);
    inorderTraversal(root->right);
}

/* 后序遍历 */
void postorderTraversal(TreeNode* root) {
    if (root == NULL) return;
    postorderTraversal(root->left);
    postorderTraversal(root->right);
    printf(ELEMENT_FORMAT " ", root->data);
}

/* 广度优先遍历（层序遍历） */
void levelOrderTraversal(TreeNode* root) {
    if (root == NULL) return;
    
    Queue* q = createQueue();
    enqueue(q, root);
    int flag = 0;
    while (!isQueueEmpty(q)) {
        TreeNode* current = dequeue(q);
        if (current->left != NULL) enqueue(q, current->left);
        if (current->right != NULL) enqueue(q, current->right);
        
        if(flag)printf(" ");
        flag = 1;
        printf(ELEMENT_FORMAT, current->data);
    }
    
    freeQueue(q);
}

void push_search_tree(Tree *tree, TreeDataType val)
{
    // printf("pushing number:" ELEMENT_FORMAT "\n", val);
    if(!tree)return;
    TreeNode* tmp = (TreeNode *)malloc(sizeof(TreeNode));
    if(!tmp)return;
    tmp->data = val;
    tmp->left = NULL;
    tmp->right = NULL;
    if(isEmptyTree(tree))tree->root = tmp, tree->count = 1;
    else
    {
        TreeNode *cur = tree->root, *prev = tree->root;
        while(cur != NULL)
        {
            if(val < cur->data)prev = cur, cur = cur->left;
            //if equal, put it to the left.
            else if(val > cur->data)prev = cur, cur = cur->right;
            else 
            {
                free(tmp);
                return;
            }
            // printf("to next level.\n");
        }
        if(val <= prev->data)prev->left = tmp;
        else prev->right = tmp;
    }
    tree->count++;
}

int main()
{
    int tmp;
    Tree *root = createTree();
    while(scanf("%d", &tmp) == 1)
    {
        push_search_tree(root, tmp);
    }
    levelOrderTraversal(root->root);
    return 0;
}

/*
51 45 59 86 45 4 15 76 60 20 61 77 62 30 2 37 13 82 19 74 2 79 79 97 33 90 11 7 29 14 50 1 96 59 91 39 34 6 72 7
*/