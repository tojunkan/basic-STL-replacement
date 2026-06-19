#include<stdio.h>
#include<stdlib.h>

int fetch_num(int *a, int i, int j, int n){return a[i * n + j];}
void store_num(int *a, int i, int j, int n, int x){a[i * n + j] = x;}
void print_matrix(int *a, int n)
{
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<n;j++)printf("%d ", fetch_num(a, i, j, n));
        printf("\n");
    }
    printf("\n");
}

int *snake_matrix(int n)
{
    int *arr = (int *)malloc(sizeof(int) * n * n);
    int flag = 3, i=0, j=0, num = 1;
    int dx[4] = {0, -1, 0, 1};
    int dy[4] = {1, 0, -1, 0};
    for(int k=0;k<n-1;k++)
    {
        // store_num(arr, i, j, num, n);
        // print_matrix(arr, n);
        printf("%d\t%d\n", i, j);
        num++, i += dx[flag], j += dy[flag];
    }
    printf("\n");
    n--;
    flag = (flag + 1) % 4;
    while(n != 0)
    {
        for(int k=0;k<n;k++)
        {
            // store_num(arr, i, j, num, n);
            // print_matrix(arr, n);
            printf("%d\t%d\n", i, j);
            num++, i += dx[flag], j += dy[flag];
        }
        printf("\n");
        flag = (flag + 1) % 4;
        if(flag % 2 == 0)n--;
    }
    return arr;
}

int main()
{
    int *a = NULL;
    int n;
    scanf("%d", &n);
    a = snake_matrix(n);
    free(a);
    return 0;
}