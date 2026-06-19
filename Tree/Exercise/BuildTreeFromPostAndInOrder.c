#include<stdio.h>
#include<stdlib.h>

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

typedef int TreeDataType;

typedef struct TreeNode{
    TreeDataType val;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;
typedef TreeNode *TreeNodePtr;

typedef struct Tree{
    TreeNodePtr root;
    int count;
}Tree;
typedef Tree *TreePtr;

typedef struct QueueNode {
    TreeNode* treeNode;
    struct QueueNode* next;
} QueueNode;

typedef struct {
    QueueNode* front;
    QueueNode* rear;
    int size;
} Queue;

typedef void (*VisitFunc)(TreeNode* node);
//the VisitFunction interface.

/* ========================Queue Functions=====================================*/

Queue* createQueue();
void enqueue(Queue*, TreeNodePtr);
TreeNodePtr dequeue(Queue*);
int isQueueEmpty(Queue*);
void destroyQueue(Queue*);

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

void destroyQueue(Queue* q) {
    while (!isQueueEmpty(q)) dequeue(q);
    free(q);
}

/* =====================Tree Functions================================== */

TreePtr createTree();
TreeNodePtr createTreeNode(TreeDataType);
void destroySubTree(TreeNodePtr);
void destroyTree(TreePtr);
void preOrder(TreeNodePtr, VisitFunc);
void inOrder(TreeNodePtr, VisitFunc);
void postOrder(TreeNodePtr, VisitFunc);
void levelOrder(TreeNodePtr, VisitFunc);
void printval(TreeNodePtr );
void printdetail(TreeNodePtr );
TreePtr buildTreeFromPostInOrder(TreeDataType* , TreeDataType* , int, int);
TreeNodePtr buildSubtreeFromPostInOrder(TreeDataType* , TreeDataType* , int* , int, int, int, int);

TreePtr createTree()
{
    TreePtr tree = (TreePtr )malloc(sizeof(Tree));
    if(!tree)return tree;
    tree->count = 0;
    return tree;
}

TreeNodePtr createTreeNode(TreeDataType val)
{
    TreeNodePtr node = (TreeNodePtr )malloc(sizeof(TreeNode));
    if(!node)return node;
    node->val = val;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void destroySubTree(TreeNodePtr root)
{
    if(!root)return;
    if(root->left)destroySubTree(root->left);
    if(root->right)destroySubTree(root->right);
    free(root);
}

void destroyTree(TreePtr tree)
{
    if(!tree)return;
    destroySubTree(tree->root);
    free(tree);
}

void preOrder(TreeNodePtr root, VisitFunc visit)
{
    if(!root) return;
    visit(root);          // 访问当前节点
    preOrder(root->left, visit);
    preOrder(root->right, visit);
}

void inOrder(TreeNodePtr root, VisitFunc visit)
{
    if(!root) return;
    inOrder(root->left, visit);
    visit(root);
    inOrder(root->right, visit);
}

void postOrder(TreeNodePtr root, VisitFunc visit)
{
    if(!root) return;
    postOrder(root->left, visit);
    postOrder(root->right, visit);
    visit(root);
}

void levelOrder(TreeNodePtr root, VisitFunc visit)
{
    if(!root) return;
    Queue* q = createQueue();
    TreeNodePtr cur;
    enqueue(q, root);
    while(!isQueueEmpty(q))
    {
        cur = dequeue(q);
        visit(cur);
        if(cur->left)enqueue(q, cur->left);
        if(cur->right)enqueue(q, cur->right);
    }
    destroyQueue(q);
}

//the real type of the TreeDataType must be integer, and the val must fall in the range of 0 to n-1.
TreePtr buildTreeFromPostInOrder(TreeDataType* post, TreeDataType* in, int n, int maxn)
{
    if(!post || !in || n<=0)return NULL;
    TreePtr tree = createTree();
    tree->count = n;
    int *idxbucket = (int* )malloc(sizeof(int) * maxn);
    if(!idxbucket)return NULL;
    for(int i=0;i<n;i++)idxbucket[in[i]] = i;
    tree->root = buildSubtreeFromPostInOrder(post, in, idxbucket, 0, n, 0, n);//left-closed, right-open range.
    free(idxbucket);
    return tree;
}

TreeNodePtr buildSubtreeFromPostInOrder(TreeDataType* post, TreeDataType* in, int* idx, int inL, int inR, int postL, int postR)
{
    TreeDataType root = post[postR-1];
    int rtidx = idx[root], lftcnt = rtidx - inL, rghtcnt = (inR - inL) - lftcnt - 1;
    TreeNodePtr newnode = createTreeNode(root);
    
    if(lftcnt > 0)newnode->left = buildSubtreeFromPostInOrder(post, in, idx, inL, inL+lftcnt, postL, postL+lftcnt);
    if(rghtcnt > 0)newnode->right = buildSubtreeFromPostInOrder(post, in, idx, inL+lftcnt+1, inR, postL+lftcnt, postR-1);
    return newnode;
}

void printval(TreeNodePtr node)
{
    printf(ELEMENT_FORMAT " ", node->val);
}

void printdetail(TreeNodePtr node)
{
    printf("\t" ELEMENT_FORMAT "\n", node->val);
    printf("\t%p\n", node->left);
    printf("\t%p\n", node->right);
}

/**
 * @brief 读取输入第一行所有整数，纯getchar实现
 * @param cap 调用方给定最大容纳个数，函数内不扩容、不realloc
 * @param outCnt 传出参数：实际读到的数字个数
 * @return 动态malloc分配的int数组，调用方用完必须free
 */
int* readLineGetchar(int cap, int* outCnt)
{
    *outCnt = 0;
    if (cap <= 0 || outCnt == NULL)return NULL;
    int* arr = (int*)malloc(sizeof(int) * cap);
    if (arr == NULL)return NULL;

    int c;
    while (1)
    {
        c = getchar();
        if (c == '\n' || c == EOF)break;
        if (c == ' ' || c == '\t' || c == '\r')continue;

        int sign = 1;
        if (c == '-')
        {
            sign = -1;
            c = getchar();
            if (c < '0' || c > '9')continue;
        }

        if (c >= '0' && c <= '9')
        {
            int num = 0;
            do
            {
                num = num * 10 + (c - '0');
                c = getchar();
            } while (c >= '0' && c <= '9');
            ungetc(c, stdin);

            num *= sign;
            if (*outCnt < cap)
            {
                arr[*outCnt] = num;
                (*outCnt)++;
            }
        }
    }
    return arr;
}

int main()
{
    int *inorder, inn;
    int *postorder, postn;
    inorder = readLineGetchar(65536, &inn);
    postorder = readLineGetchar(65536, &postn);
    if(inn != postn)return 0;

    TreePtr tree = buildTreeFromPostInOrder(postorder, inorder, inn, 65536);

    preOrder(tree->root, printval);
    destroyTree(tree);
    free(inorder);
    free(postorder);
    return 0;
}

/**
9 5 32 67
9 32 67 5
 */