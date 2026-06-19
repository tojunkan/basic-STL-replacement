#include<stdio.h>

int base[10005];

void sort(int a[], int base[], int n)
{
    for(int i=0;i<n;i++)base[a[i]]++;
}

int main()
{
    int n, a[100005];
    scanf("%d", &n);
    for(int i=0;i<n;i++)scanf("%d", &a[i]);
    sort(a, base, n);
    for(int i=0;i<10005;i++)if(base[i])printf("%d ", i);
    return 0;
}