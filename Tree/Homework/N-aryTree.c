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
    struct TreeNode* child;
    struct TreeNode* siblings;
} TreeNode;

typedef TreeNode *TreeNodePtr;

/* 树结构体（封装根节点） */
typedef struct Tree {
    TreeNodePtr root;
    int count;  // 节点计数
} Tree;

/* 队列节点（用于广度优先遍历） */
typedef struct QueueNode {
    TreeNodePtr treeNode;
    struct QueueNode* next;
} QueueNode;

typedef struct {
    QueueNode* front;
    QueueNode* rear;
    int size;
} Queue;

typedef struct {
    TreeNodePtr *data;
    int capacity;
    int top;
}Stack;

void destroy_stack(Stack *s)
{
    free(s->data);
    free(s);
    s = NULL;
}

Stack *build_stack(int capacity)
{
    Stack *s = (Stack *)malloc(sizeof(Stack));
    if(!s)return NULL;
    s->data = (TreeNodePtr *)malloc(sizeof(TreeNodePtr) * capacity);
    if(!s->data)
    {
        destroy_stack(s);
        return NULL;
    }
    s->capacity = capacity;
    s->top = 0;
    return s;
}

inline int empty_stack(Stack *s){return s->top <= 0;}
inline int full_stack(Stack *s){return s->top >= s->capacity;}
int push_stack(Stack *s, TreeNodePtr x)
{
    if(full_stack(s))return 0;
    s->data[s->top++] = x;
    return 1;
}

TreeNodePtr pop_stack(Stack *s)
{
    if(empty_stack(s))return NULL;
    return s->data[--s->top];
}

TreeNodePtr stack_top(Stack *s){return !empty_stack(s)?s->data[s->top - 1]:NULL;}
/* ========== 队列操作函数 ========== */
Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = q->rear = NULL;
    q->size = 0;
    return q;
}

void enqueue(Queue* q, TreeNodePtr node) {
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

int isQueueEmpty(Queue* q) {
    return q->front == NULL;
}

void freeQueue(Queue* q) {
    while (!isQueueEmpty(q)) dequeue(q);
    free(q);
}

/* ========== 树的基本操作函数 ========== */

/* 创建新节点 */
TreeNodePtr createTreeNode(TreeDataType data) {
    TreeNodePtr node = (TreeNodePtr)malloc(sizeof(TreeNode));
    node->data = data;
    node->child = NULL;
    node->siblings = NULL;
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
void destroySubtree(TreeNodePtr root) {
    if (root == NULL) return;
    destroySubtree(root->child);
    destroySubtree(root->siblings);
    free(root);
}

void destroyTree(Tree* tree) {
    if (tree == NULL) return;
    destroySubtree(tree->root);
    free(tree);
}

/* 获取树的高度 */
int getHeight_as_Binary(TreeNodePtr root) {
    if (root == NULL) return -1;
    int leftHeight = getHeight_as_Binary(root->child);
    int rightHeight = getHeight_as_Binary(root->siblings);
    return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}

inline int isEmptyTree(Tree* tree) {return tree->root == NULL;}

/* ========== 遍历函数 ========== */

inline void print_TreeNodeDetail(TreeNodePtr node, int end) {
    printf(ELEMENT_FORMAT " " , node->data);
    printf("\nchild: %p\nsiblings: %p%c", node->child, node->siblings, end?'\0':'\n');
}

inline void print_TreeNodeVal(TreeNodePtr node, int end) {
    printf(ELEMENT_FORMAT "%c" , node->data, end?'\0':' ');
}

inline void print_TreeNode(TreeNodePtr node, int end, void printfunc(TreeNodePtr node, int end)) {
    // printf("!!!====!!!!\n");
    printfunc(node, end);
}

/* 广度优先遍历（层序遍历） */
void levelOrderTraversal(TreeNodePtr root) {
    if (root == NULL) return;
    
    Queue* q = createQueue();
    enqueue(q, root);
    int flag = 0;
    while (!isQueueEmpty(q)) {
        TreeNodePtr current = dequeue(q);
        if (current->child != NULL) enqueue(q, current->child);
        if (current->siblings != NULL) enqueue(q, current->siblings);
        
        print_TreeNode(current, 0, print_TreeNodeDetail);
    }
    
    freeQueue(q);
}

TreeNodePtr FindMostchildChild(TreeNodePtr root) {
    if(!root)return NULL;
    if(!root->child)return root;
    while(root->child)root = root->child;
    return root;
}

TreeNodePtr FindNode(TreeNodePtr root, TreeDataType val)
{
    if (root == NULL) return NULL;
    if (root->data == val)return root;
    Queue* q = createQueue();
    enqueue(q, root);
    while (!isQueueEmpty(q)) {
        TreeNodePtr current = dequeue(q);
        if (current->child != NULL)
        {
            enqueue(q, current->child);
            if(current->child->data == val)
            {
                freeQueue(q);
                return current->child;
            }
        }
        if (current->siblings != NULL)
        {
            if(current->siblings->data == val)
            {
                freeQueue(q);
                return current->siblings;
            }
            enqueue(q, current->siblings);
        }
    }
    
    freeQueue(q);
    return NULL;
}

TreeNodePtr add_TreeNode(TreeNodePtr parent, TreeDataType val)
{
    if(!parent)return NULL;
    TreeNodePtr newnode = createTreeNode(val);
    if(parent->child == NULL)parent->child = newnode;
    else
    {
        parent = parent->child;
        while(parent->siblings != NULL)parent = parent->siblings;
        parent->siblings = newnode;
    }
    return newnode;
}

Tree* BuildTree(char *string, int *depth)
{
    int slen = strlen(string) / 2;
    Stack* stk = build_stack(slen);
    Tree* tree = createTree();
    TreeNodePtr root = createTreeNode(0), tmp=NULL;
    tree->root = root;
    push_stack(stk, root);
    int cnt = 1, cur_depth = 0;
    *depth = 0;
    for(int i=0;i<slen * 2;i++)
    {
        if(string[i] == 'd')
        {
            tmp = stack_top(stk);
            // printf("case node %d:\nnow the parent should be:" ELEMENT_FORMAT "\n", cnt, tmp->data);
            tmp = add_TreeNode(tmp, cnt++);
            push_stack(stk, tmp);
            cur_depth++;
            if(cur_depth > *depth)*depth = cur_depth;
        }
        else if(string[i] == 'u')
        {
            pop_stack(stk);
            cur_depth--;
        }
    }
    destroy_stack(stk);
    return tree;
}

int main()
{
    char str[20005];
    int cnt = 1, depth, bin_depth;
    Tree* tree;
    while(1)
    {
        scanf("%s", str);
        if(str[0] == '#')break;
        tree = BuildTree(str, &depth);
        bin_depth = getHeight_as_Binary(tree->root);
        printf("Tree %d: %d => %d\n", cnt, depth, bin_depth);
        // levelOrderTraversal(tree->root);
        cnt++;
        destroyTree(tree);
    }
    return 0;
}

/*
dudduduudu
#
*/