#include<stdio.h>

int plan(int n)
{
    if(n == 1 || n == 0)return 1;
    else if(n == 2)return 2;//1+1 or 2
    else if(n == 3)return 4;//1+1+1 or 1+2 or 2+1 or 3
    return plan(n-3) + plan(n-2) + plan(n-1);
}

int main()
{
    int m, n;
    scanf("%d", &m);
    while(m--)
    {
        scanf("%d", &n);
        printf("%d\n", plan(n));
    }
    return 0;
}