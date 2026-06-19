#include<stdio.h>
#include<stdlib.h>
#include<string.h>
struct List{
    List *next = NULL;
    char name[30] = "\0";
    double x=0, y=0;
};
List inita;
List *heada = &inita;
List *currenta = &inita;

void printele(List *ele)
{
    if(ele == NULL){printf("%p", NULL);return;}
    printf("%p->%p\n", ele, ele->next);
    printf("x: %.4lf\t y: %.4lf%c", ele->x, ele->y, ele->next==NULL?'\n':' ');
    printf("\n");
}

void printans(List *ele)
{
    if(ele == NULL){printf("%p", NULL);return;}
    printf("%.8lf %.8lf\n", ele->x, ele->y);
}

List *append(List *cur, char name[], double x, double y)
{
    List *newnode = (List *)malloc(sizeof(List));
    if (newnode == NULL) return NULL;
    strcpy(newnode->name, name);
    newnode->x = x;
    newnode->y = y;
    newnode->next = NULL;
    //this value assignment is very necessary, since the malloc does not set the value to NULL.
    //insead, the OS will set it to 0xBAADF00D(bad food), which represents not used value.
    //printele(newnode);
    cur->next = newnode;
    return newnode;
    //link the new node to the next of the cur(here should be the tail of the list).
}

List *searchname(List *head, char name[])
{
    List *cur = head->next; // points to the first real node
    for(;cur;cur = cur->next)if(strcmp(cur->name, name) == 0)return cur;
    return cur;
}

//this function finds node which matches with the position given by arguments x and y.
List *searchpos(List *head, double x, double y)
{
    List *cur = head->next; // points to the first real node.
    for(;cur;cur=cur->next)if(cur->x == x && cur -> y == y)return cur;
    return cur; // if not found, return NULL
}

//note that the function name is delELE, not delete.
void delele(List *cur, List *pre)
{
    pre->next = cur->next;
    free(cur);
}


//this function inserts ele after cur.
void insele(List *cur, List *ele)
{
    ele->next = cur->next;
    cur->next = ele;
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

List *NewNode(char name[], double x, double y)
{
    List *newnode = (List *)malloc(sizeof(List));
    strcpy(newnode->name, name);
    newnode->x = x;
    newnode->y = y;
    newnode->next = NULL;
    return newnode;
}


int main()
{
    //printele(NULL);
    int n, m;
    double x, y;
    char tmp[30];
    scanf("%d", &n);
    for(int i=0;i<n;i++)
    {
        scanf("%s%lf%lf", tmp, &x, &y);
        currenta = append(currenta, tmp, x, y);
    }
    List *ans;
    scanf("%d", &m);
    while(m--)
    {
        scanf("%s", tmp);
        ans = searchname(heada, tmp);
        printf("%.1f %.1f\n", ans->x, ans->y);
    }
    memfree(heada);
    return 0;
}
/* 
10
小明的家
40.2 35.1
当代商城
73.6 151.5
西二旗城铁站
80.2 40.5
奥林匹克公园
160.8 150.5
海淀剧院
101.6 102.8
上地实验中学
142.2 103.7
美廉美超市
42.4 51.6
北大附小
20.8 30.5
家乐福超市
120.8 30.5
西直门城铁站
122.8 172.2
10
美廉美超市
家乐福超市
西直门城铁站
北大附小
当代商城
海淀剧院
上地实验中学
西二旗城铁站
小明的家
奥林匹克公园
*/