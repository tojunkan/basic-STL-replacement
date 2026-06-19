#include<stdio.h>
#include<stdlib.h>

typedef struct List {
    struct List *next;
    int num;
} List;

typedef List *PList;

void printele(PList ele);
void printans(PList ele);
void printlist(PList head, void printfunc(PList));
PList NewNode(int num);
PList append(PList cur, int num);
PList searchpos(PList head, int num);
PList merge(PList heada, PList headb);
void delele(PList cur, PList pre);
void insele(PList cur, PList ele);
int IsEmpty(PList head);
void memfree(PList head);
PList InitList();

void printele(PList ele)
{
    if(!ele)return;
    printf("%p->%p\n", ele, ele->next);
    printf("num: %d\n", ele->num);
}

void printans(PList ele)
{
    if(!ele)return;
    printf("%d%c", ele->num, ele->next?' ':' ');
}

void printlist(PList head, void printfunc(PList ))
{
    for(PList cur = head->next;cur;cur = cur->next)printfunc(cur);
    printf("\n");
}

PList NewNode(int num)
{
    PList newnode = (PList )malloc(sizeof(List));
    newnode->next = NULL;
    newnode->num = num;
    return newnode;
}

PList append(PList cur, int num)
{
    PList newnode = NewNode(num);
    cur->next = newnode;
    return newnode;
}

//note that this function returns the node before the node that 
//actually equals the num.
PList searchpos(PList head, int num)
{
    PList prev = head;
    //if(head->next == NULL)return NULL;
    //if the list is empty, return NULL.
    for(PList cur = head->next; cur; cur = cur->next, prev = prev->next)
        if(cur->num == num) return prev;
    return NULL;
}

void insele(PList cur, PList ele)
{
    ele->next = cur->next;
    cur->next = ele;    
}

//returns the pre node. you can continue deletion by calling function in a loop.
void delele(PList cur, PList pre)
{
    pre->next = cur->next;
    free(cur);
}

PList InitList()
{
    return NewNode(0);
}

void memfree(PList head)
{
    PList tmp;
    for(PList cur = head;cur;cur = tmp)
    {
        tmp = cur->next;
        free(cur);
    }
    head = NULL;
}

int main()
{
    int n, c, p;
    PList inita, currenta, heada;
    scanf("%d", &n);

    heada = InitList();
    currenta = heada;

    for(int i=0;i<n;i++)
    {
        scanf("%d", &c);
        currenta = append(currenta, c);
    }
    scanf("%d", &p);
    
    //printlist(heada, printele);
    for(currenta = heada;currenta;)
    {
        currenta = searchpos(currenta, p);
        //printele(currenta);
        //if(currenta)printele(currenta->next);
        //printf("\n");
        if(currenta)delele(currenta->next, currenta);
    }
    printlist(heada, printans);
    memfree(heada);
    return 0;
}
/*
20
1 3 3 0 -3 5 6 8 3 10 22 -1 3 5 11 20 100 3 9 3
3
*/