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
void destroySubtree(TreeNodePtr root) {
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
int getHeight(TreeNodePtr root) {
    if (root == NULL) return 0;
    int leftHeight = getHeight(root->left);
    int rightHeight = getHeight(root->right);
    return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}

inline int isEmptyTree(Tree* tree) {return tree->root == NULL;}

/* ========== 遍历函数 ========== */

inline void print_TreeNodeDetail(TreeNodePtr node, int end) {
    printf(ELEMENT_FORMAT " " , node->data);
    printf("\nleft: %p\nright: %p%c", node->left, node->right, end?'\0':'\n');
}

inline void print_TreeNodeVal(TreeNodePtr node, int end) {
    printf(ELEMENT_FORMAT "%c" , node->data, end?'\0':' ');
}

inline void print_TreeNode(TreeNodePtr node, int end, void printfunc(TreeNodePtr node, int end)) {
    // printf("!!!====!!!!\n");
    printfunc(node, end);
}

/* 前序遍历 */
void preorderTraversal(TreeNodePtr root) {
    if (root == NULL) return;
    printf(ELEMENT_FORMAT " ", root->data);
    preorderTraversal(root->left);
    preorderTraversal(root->right);
}

/* 中序遍历 */
void inorderTraversal(TreeNodePtr root) {
    if (root == NULL) return;
    inorderTraversal(root->left);
    printf(ELEMENT_FORMAT " ", root->data);
    inorderTraversal(root->right);
}

/* 后序遍历 */
void postorderTraversal(TreeNodePtr root) {
    if (root == NULL) return;
    postorderTraversal(root->left);
    postorderTraversal(root->right);
    printf(ELEMENT_FORMAT " ", root->data);
}

/* 广度优先遍历（层序遍历） */
void levelOrderTraversal(TreeNodePtr root) {
    if (root == NULL) return;
    
    Queue* q = createQueue();
    enqueue(q, root);
    int flag = 0;
    while (!isQueueEmpty(q)) {
        TreeNodePtr current = dequeue(q);
        if (current->left != NULL) enqueue(q, current->left);
        if (current->right != NULL) enqueue(q, current->right);
        
        print_TreeNode(current, 0, print_TreeNodeDetail);
    }
    
    freeQueue(q);
}

TreeNodePtr FindMostLeftChild(TreeNodePtr root) {
    if(!root)return NULL;
    if(!root->left)return root;
    while(root->left)root = root->left;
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
        if (current->left != NULL)
        {
            enqueue(q, current->left);
            if(current->left->data == val)
            {
                freeQueue(q);
                return current->left;
            }
        }
        if (current->right != NULL)
        {
            if(current->right->data == val)
            {
                freeQueue(q);
                return current->right;
            }
            enqueue(q, current->right);
        }
    }
    
    freeQueue(q);
    return NULL;
}

TreeNodePtr FindParent(TreeNodePtr root, TreeDataType val)
{
    if (root == NULL) return NULL;
    
    Queue* q = createQueue();
    enqueue(q, root);
    while (!isQueueEmpty(q)) {
        TreeNodePtr current = dequeue(q);
        if (current->left != NULL)
        {
            enqueue(q, current->left);
            if(current->left->data == val)
            {
                freeQueue(q);
                return current;
            }
        }
        if (current->right != NULL)
        {
            enqueue(q, current->right);
            if(current->right->data == val)
            {
                freeQueue(q);
                return current;
            }
        }
    }
    
    freeQueue(q);
    return NULL;
}

TreeNodePtr* GetChildAdress(TreeNodePtr parent, TreeDataType val) 
{
    if(parent->left && parent->left->data == val)return &parent->left;
    if(parent->right && parent->right->data == val)return &parent->right;
    return NULL;
}

void SwapNode(TreeNodePtr root, TreeDataType a, TreeDataType b)
{
    TreeNodePtr para, parb;
    para = FindParent(root, a);
    parb = FindParent(root, b);
    if(!para || !parb)return;
    TreeNodePtr tmp;
    TreeNodePtr* pointera;
    TreeNodePtr* pointerb;
    pointera = GetChildAdress(para, a);
    pointerb = GetChildAdress(parb, b);
    if(!pointera || !pointerb)return;

    tmp = *pointera;
    *pointera = *pointerb;
    *pointerb = tmp;
}

/*
Provided a method to build a tree from lchild and rchild info.
the root should be 0.
the node number should range within 0 to n-1.
*/
Tree* Build_Tree(int n)
{
    Tree* tree = (Tree*)malloc(sizeof(Tree));
    tree->count = n;

    TreeNodePtr* node_arr = (TreeNodePtr*)malloc(sizeof(TreeNodePtr) * n);
    TreeNodePtr tmp;
    for(int i=0;i<n;i++)
    {
        tmp = (TreeNodePtr)malloc(sizeof(TreeNode));
        tmp->data = i;
        tmp->left = NULL;
        tmp->right = NULL;
        node_arr[i] = tmp;
    }
    tree->root = node_arr[0];
    int x, y, z;
    for(int i=0;i<n;i++)
    {
        scanf("%d%d%d", &x, &y, &z);

        if(y != -1)node_arr[x]->left = node_arr[y];
        if(z != -1)node_arr[x]->right = node_arr[z];
        //should guarantee that node number constrained with in 0 to n-1.
    }
    free(node_arr);
    return tree;
}

int main()
{
    int n, m, op;
    TreeDataType a, b;
    int t;
    scanf("%d", &t);
    while(t--)
    {
        scanf("%d%d", &n, &m);
        Tree* tree = Build_Tree(n);

        TreeNodePtr tmp;
        // levelOrderTraversal(tree->root);
        for(int i=0;i<m;i++)
        {
            scanf("%d", &op);
            if(op == 1)
            {
                scanf(INPUT_FORMAT INPUT_FORMAT, &a, &b);
                SwapNode(tree->root, a, b);
            }
            else if(op == 2)
            {
                scanf(INPUT_FORMAT, &a);
                tmp = FindNode(tree->root, a);
                tmp = FindMostLeftChild(tmp);
                printf(ELEMENT_FORMAT "\n", tmp->data);
            }
        }
        destroyTree(tree);
    }
    return 0;
}