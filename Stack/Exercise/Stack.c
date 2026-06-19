#include<stdio.h>
#include<string.h>
#include<stdlib.h>

typedef int Type;


int is_empty(Type stack[], int *top){return *top == 0;}
Type pop(Type stack[], int *top)
{
    if(!is_empty(stack, top))return stack[--(*top)];
    //first decrement, then fetch value
    //that's because top always points to the next empty place.
    else return 0x80000000;
}
void push(Type stack[], int *top, Type x){stack[(*top)++] = x;}

//direction accepts two value:
//1 means from the bottom to the top;
//-1 means from the top to the bottom.
void print_stack(Type stack[], int *top, int direction)
{
    if (is_empty(stack, top)) {
        printf("\n");
        return;
    }

    if (direction == 1) 
    {
        for (int i = 0; i < *top; ++i)printf("%d ", stack[i]);
    } else 
    {
        for (int i = *top - 1; i >= 0; --i)printf("%d ", stack[i]);
    }

    printf("\n");
}

int main()
{
    Type stk[200];//= {1, 2, 3, 4, 5};
    int top = 0;
    char input[100];
    int m, n, x;
    int flag = 0;
    scanf("%d", &m);
    while(m--)
    {
        scanf("%d", &n);
        top = 0;
        flag = 0;
        while(n--)
        {
            scanf("%s", input);
            if(strcmp(input, "push") == 0)
            {
                scanf("%d", &x);
                push(stk, &top, x);
            }
            else if(strcmp(input, "pop") == 0)
            {
                if(is_empty(stk, &top))flag = 1;
                else pop(stk, &top);
            }
        }
        if(!flag)print_stack(stk, &top, 1);
        else printf("error\n");
    }
    return 0;
}