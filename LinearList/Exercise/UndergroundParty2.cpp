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
    printf("%s%c", ele->name, ele->next == NULL?'\n':' ');
}

void append(List *cur, char name[], int level)
{
    List *newnode = (List *)malloc(sizeof(List));
    if (newnode == NULL) return;
    strcpy(newnode->name, name);
    newnode->level = level;
    newnode->pre = cur;
    newnode->next = NULL;
    //printele(newnode);
    cur->next = newnode;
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

List *delele(List *cur)
{
    if(cur == NULL)return NULL;
    cur->pre->next = cur->next;
    cur->next->pre = cur->pre;
    free(cur);
    cur = cur->pre;
    return cur;
}

bool IsEmpty(List *head){return head->next==NULL;}

void memfree(List *head)
{
    List *pos = head->next; //points to init
    List *temp = NULL;
    while (pos != NULL)
    {
        temp = pos->next;
        free(pos); // free the memory allocated by malloc
        pos = temp;
    }
}

void printlist(List *head, void printfunc(List *))
{
    if(IsEmpty(head))
    {
        printf("全军覆没。\n");
        return;
    }
    List *cur = head->next;
    while(cur != NULL)
    {
        printfunc(cur);
        cur = cur->next;
    }
    //printf("\n");
}

int main()
{
    //printele(NULL);
    int a, b, tmplev;
    char tmp[30];
    scanf("%d%d", &a, &b);
    for(int i=0;i<a;i++)
    {
        scanf("%s%d", tmp, &tmplev);
        append(currenta, tmp, tmplev);
        currenta = currenta->next;
    }
    for(int i=0;i<b;i++)
    {
        scanf("%s%d", tmp, &tmplev);
        append(currentb, tmp, tmplev);
        currentb = currentb->next;
    }
    //printlist(heada);
    //printlist(headb);
    char op;
    int n;
    scanf("%d", &n);
    while(n--)
    {
        getchar();
        scanf("%c", &op);
        scanf("%s", tmp);
        if(op == 'A')
        {
            currenta = searchval(heada, tmp);
            currenta = delele(currenta);
            //if(currenta)printf("success.\n");
            //else printf("error.");//note that after delete
        }
        if(op == 'B')
        {
            currentb = searchval(headb, tmp);
            currentb = delele(currentb);
            //if(currentb)printf("success.\n");
            //else printf("error.");//note that after delete
        }
    }
    printlist(heada, printans);
    printlist(headb, printans);
    memfree(heada);
    memfree(headb);
    return 0;
}
/* 
6 5
狐狸
1
独狼
2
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
4
A 独狼
A 云雀
B 郁金香
B 冷杉
*/