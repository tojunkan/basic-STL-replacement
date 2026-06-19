#include<stdio.h>
#include<stdlib.h>
#include<string.h>
struct List{
    List *pre = NULL;
    List *next = NULL;
    char name[30];
    int level=0;
};
List inita;
List *heada = &inita;
List *currenta = &inita;
List initb;
List *headb = &initb;
List *currentb = &initb;
void printele(List *ele)
{
    if(ele == NULL){printf("%p", NULL);return;}
    printf("%p->%p->%p\n", ele->pre, ele, ele->next);
    printf("name: %s\nlevel: %d%c", ele->name, ele->level, ele->next==NULL?'\n':' ');
    printf("\n");
}

void printans(List *ele)
{
    if(ele == NULL){printf("%p", NULL);return;}
    printf("%s %d\n", ele->name, ele->level);
}

List *append(List *cur, char name[], int level)
{
    List *newnode = (List *)malloc(sizeof(List));
    if (newnode == NULL) return NULL;
    strcpy(newnode->name, name);
    newnode->level = level;
    newnode->pre = cur;
    newnode->next = NULL;
    //this value assignment is very necessary, since the malloc does not set the value to NULL.
    //insead, the OS will set it to 0xBAADF00D(bad food), which represents not used value.
    //printele(newnode);
    cur->next = newnode;
    return newnode;
    //link the new node to the next of the cur(here should be the tail of the list).
}

List *searchval(List *head, char name[])
{
    List *cur = head->next; // points to the first real node
    while(cur != NULL)
    {
        //printele(cur);
        if(strcmp(cur->name, name) == 0)
            return cur;
        cur = cur->next;
    }
    return NULL; // not found
}

//this function finds the largest node whose level val is smaller than the argument lev.
List *searchlev(List *head, int lev)
{
    List *cur = head->next; // points to the first real node.
    List *last = head; // keep track of the last node with level < lev
    //pointer last is always slower than cur by one node.
    while(cur != NULL)
    {
        if(cur->level >= lev)
            return last;
        last = cur;
        cur = cur->next;
    }
    return last; // if not found, return the last node (possibly the tail)
}

//note that the function name is delELE, not delete.
List *delele(List *cur)
{
    if(cur == NULL)return NULL;
    cur->pre->next = cur->next;
    if(cur->next)cur->next->pre = cur->pre;
    List *tmp = cur->pre;
    free(cur);
    return tmp;
    //here returns the node before the deleted node.
    //due to the init node, for every seccessful deletion, 
    //there always has a explainable variable to be returned.
}


//this function inserts ele between cur and cur->next .
void insele(List *cur, List *ele)
{
    ele->next = cur->next;
    ele->pre = cur;
    cur->next = ele;
    if(ele->next != NULL)ele->next->pre = ele;
    //note that cur may be the tail node, which means cur->next is NULL.
}

bool IsEmpty(List *head){return head->next==NULL;}

void memfree(List *head)
{
    //printele(head);
    List *pos = head->next; //points to first real node
    List *temp = NULL;
    while (pos != NULL)
    {
        //printele(pos);
        temp = pos->next;
        free(pos); // free the memory allocated by malloc
        pos = temp;
    }
}

void printlist(List *head, void printfunc(List *))
{
    // if(IsEmpty(head))
    // {
    //     printf("全军覆没。\n");
    //     return;
    // }
    List *cur = head->next;
    while(cur != NULL)
    {
        printfunc(cur);
        cur = cur->next;
    }
    //printf("\n");
}

List *NewNode(char name[], int lev)
{
    List *newnode = (List *)malloc(sizeof(List));
    strcpy(newnode->name, name);
    newnode->level = lev;
    newnode->pre = NULL;
    newnode->next = NULL;
    return newnode;
}

//merge a into b, while keeping ascending order
//this function will generate a copy of a 
//and insert the copy version of a into b.
void merge(List *heada, List *headb)
{
    List *pa = heada->next;
    List *pb = headb->next;
    List *tmp;
    if(pb == NULL)
    {
        pb = headb;
        //printf("1\n");
        while(pa)
        {
            tmp = NewNode(pa->name, pa->level);
            insele(pb, tmp);
            pa = pa->next;
            pb = pb->next;
        }
        return;
    }
    while(pa)
    {
        if(pa->level < pb->level)
        {
            tmp = NewNode(pa->name, pa->level);
            insele(pb->pre, tmp);
            pa = pa->next;
        }
        else if(pa->level == pb->level)
        {
            tmp = NewNode(pa->name, pa->level);
            insele(pb->pre, tmp);
            pa = pa->next;
        }
        else if(pb->next == NULL)
        {
            tmp = NewNode(pa->name, pa->level);
            insele(pb, tmp);
            pa = pa->next;
        }
        else pb = pb->next;
    }
}

int main()
{
    //printele(NULL);
    int a, b, tmplev;
    char tmp[30];
    List *tmpnode;
    List *pos;
    scanf("%d%d", &a, &b);
    for(int i=0;i<a;i++)
    {
        scanf("%s%d", tmp, &tmplev);
        currenta = append(currenta, tmp, tmplev);
    }
    List *wolf = searchval(heada, "dulang");
    if(wolf != NULL)delele(wolf);
    for(int i=0;i<b;i++)
    {
        scanf("%s%d", tmp, &tmplev);
        currentb = append(currentb, tmp, tmplev);
    }
    //printlist(heada);
    //printlist(headb);
    
    merge(heada, headb);
    int n;
    scanf("%d", &n);
    while(n--)
    {
        scanf("%s%d", tmp, &tmplev);
        tmpnode = NewNode(tmp, tmplev);
        pos = searchlev(headb, tmplev);
        insele(pos, tmpnode);
    }


    //printf("%d\n", IsEmpty(heada));
    //printf("%d\n", IsEmpty(headb));
    
    printlist(headb, printans);
    memfree(heada);
    memfree(headb);
    return 0;
}
/* 
5 5
狐狸
1
云雀
7
鼹鼠
9
飞鹰
10
杜鹃
11
雪松
2
郁金香
4
茉莉
5
冷杉
6
丁香
8
3
白鲨
0
米兰
3
青梅
13
*/