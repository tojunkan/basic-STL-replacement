#include<stdio.h>

void swap(int *a, int *b)
{
    *a = *a ^ *b;
    *b = *a ^ *b;
    *a = *a ^ *b;
}
void reverse(int a[],int left, int right)
{
    for(;left < right;left++,right--)swap(&a[left], &a[right]);
}
int main()
{
    int n, m;
    scanf("%d%d", &n, &m);
    int a[105];
    for(int i=0;i<n;i++)scanf("%d", &a[i]);
    m = m % n;
    reverse(a, 0, n-1);
    reverse(a, 0, m-1);
    reverse(a, m, n-1);
    for(int i=0;i<n;i++)printf("%d ", a[i]);
    return 0;
}