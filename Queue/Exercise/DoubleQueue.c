#include<stdio.h>

typedef int Type;

int is_empty(Type dqueue[], int *front, int *rear){return ((*rear) - (*front) == 0);}
void push_back(Type dqueue[], int *front, int *rear, Type x){dqueue[(*rear)++] = x;}

Type pop_back(Type dqueue[], int *front, int *rear){return (!is_empty(dqueue, front, rear))?dqueue[--(*rear)]:0x80000000;}
Type pop_front(Type dqueue[], int *front, int *rear){return (!is_empty(dqueue, front, rear))?dqueue[(*front)++]:0x80000000;}

void print_dqueue(Type dqueue[], int *front, int *rear)
{
    //printf("the dqueue is:\n");
    
    if(is_empty(dqueue, front, rear))
    {
        printf("NULL\n");
        return;
    }
    for(int i = *front; i < *rear; i++)printf("%d ", dqueue[i]);
    printf("\n");
}

int main()
{
    Type dq[1005];
    int front = 0, rear = 0;
    int n, x, c, m;
    scanf("%d", &n);
    while(n--)
    {
        front = rear = 0;
        scanf("%d", &m);
        while(m--)
        {
            scanf("%d%d", &c, &x);
            if(c == 1)push_back(dq, &front, &rear, x);
            else if(c == 2)
            {
                if(x == 1)pop_back(dq, &front, &rear);
                else if(x == 0)pop_front(dq, &front, &rear);
            }
            // print_dqueue(dq, &front, &rear);
        }
        // printf("%d %d\n", front, rear);
        print_dqueue(dq, &front, &rear);
    }
}

/*
2
5
1 2
1 3
1 4
2 0
2 1
6
1 1
1 2
1 3
2 0
2 1
2 0
 */