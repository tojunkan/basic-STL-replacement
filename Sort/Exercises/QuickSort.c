#include<stdio.h>

void swap(int *a, int *b)
{
    int t = *a;
    *a = *b;
    *b = t;
}

void qsort(int a[], int l, int r)
{
    // printf("%d %d %d\n",a[l], l, r);
    if(r-l <= 1)return;
    int pivot = a[l], i=l+1, mid = l+1;
    for(i=l+1;i<r;i++)if(a[i] < pivot)swap(&a[mid++], &a[i]);
    mid--;
    swap(&a[l], &a[mid]);
    qsort(a, l, mid);
    qsort(a, mid+1, r);
}

int main()
{
    int n, a[10005];
    scanf("%d", &n);
    for(int i=0;i<n;i++)scanf("%d", &a[i]);
    qsort(a, 0, n);
    for(int i=0;i<n;i++)printf("%d ", a[i]);
    return 0;
}