#include<stdio.h>
#include<stdlib.h>

typedef struct List {
    struct List *next;
    int coeff;
    int pow;
} List;

typedef List *PList;

void printele(PList ele);
void printans(PList ele);
void printlist(PList head, void printfunc(PList));
PList NewNode(int coeff, int pow);
PList append(PList cur, int coeff, int pow);
PList searchpos(PList head, int coeff, int pow);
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
    printf("coeff: %d\tpow: %d\n", ele->coeff, ele->pow);
}

void printans(PList ele)
{
    if(!ele)return;
    if(ele->coeff)printf("[ %d %d ]%c", ele->coeff, ele->pow, ele->next?' ':' ');
}

void printlist(PList head, void printfunc(PList ))
{
    for(PList cur = head->next;cur;cur = cur->next)printfunc(cur);
    printf("\n");
}

PList NewNode(int coeff, int pow)
{
    PList newnode = (PList )malloc(sizeof(List));
    newnode->next = NULL;
    newnode->coeff = coeff;
    newnode->pow = pow;
    return newnode;
}

PList append(PList cur, int coeff, int pow)
{
    PList newnode = NewNode(coeff, pow);
    cur->next = newnode;
    return newnode;
}

PList searchpos(PList head, int coeff, int pow)
{
    PList prev = head;
    for(PList cur = head->next; cur; cur = cur->next, prev = prev->next)
        if(cur->pow < pow) return prev;
    return prev;
}

void insele(PList cur, PList ele)
{
    ele->next = cur->next;
    cur->next = ele;    
}

PList merge(PList heada, PList headb)
{
    PList head = InitList();
    PList current = head;
    PList pos = NULL;
    PList cpy = NULL;
    for(PList cur = heada->next;cur;cur = cur->next)
    {
        pos = searchpos(head, cur->coeff, cur->pow);
        if(pos == head || pos->pow != cur->pow)
        {
            cpy = NewNode(cur->coeff, cur->pow);
            insele(pos, cpy);
        }
        else 
        {
            pos->coeff += cur->coeff;
        }
    }
    for(PList cur = headb->next;cur;cur = cur->next)
    {
        pos = searchpos(head, cur->coeff, cur->pow);
        if(pos == head || pos->pow != cur->pow)
        {
            cpy = NewNode(cur->coeff, cur->pow);
            insele(pos, cpy);
        }
        else
        {
            pos->coeff += cur->coeff;
        }
    }
    return head;
}

PList InitList()
{
    return NewNode(0, 0);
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
    PList inita, initb, currenta, currentb, heada, headb;
    PList ans;
    scanf("%d", &n);
    while(n--)
    {
        heada = InitList();
        currenta = heada;
        headb = InitList();
        currentb = headb;

        scanf("%d%d", &c, &p);
        while(p >= 0)
        {
            currenta = append(currenta, c, p);
            scanf("%d%d", &c, &p);
        }
        //printlist(heada, printele);
        scanf("%d%d", &c, &p);
        while(p >= 0)
        {
            currentb = append(currentb, c, p);
            scanf("%d%d", &c, &p);
        }
        //printlist(headb, printele);
        ans = merge(heada, headb);
        printlist(ans, printans);
        memfree(heada);
        memfree(headb);
        memfree(ans);
    }
}
/*
2
-1 17 2 20 5 9 -7 7 10 4 22 2 -15 0 16 5 0 -1
2 19 7 7 3 17 4 4 15 10 -10 5 13 2 -7 0 8 -8
-1 17 2 23 22 2 6 8 -4 7 -18 0 1 5 21 4 0 -1
12 7 -7 5 3 17 23 4 15 10 -10 5 13 5 2 19 9 -7
*/