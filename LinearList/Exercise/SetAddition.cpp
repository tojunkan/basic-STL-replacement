#include<stdio.h>
#include<string.h>

void swap(int *a, int *b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}
void printlist(int a[], int la)
{
    for(int i=0;i<la;i++)printf("%d ", a[i]);
    printf("\n");
}
void quicksort(int a[], int left, int right)
{
    if(left >= right-1)return;
    // if(right - left == 2)
    // {
    //     if(a[left] > a[left+1])swap(&a[left], &a[left+1]);
    //     return;
    // }
    //printf("\nnow processing range: left=%d, right=%d\n", left, right);
    int pivot = a[left], i=left+1, j = right-1;
    while(i <= j)
    {
        while(i <= j && a[i] <= pivot) i++;
        while(i <= j && a[j] > pivot) j--;
        if(i < j) {
            printf("i=%d, j=%d\n", i, j);
            swap(&a[i], &a[j]);
        }
    }
    swap(&a[left], &a[j]);
    //printlist(a, la);
    quicksort(a, left, j);
    quicksort(a, j+1, right);
}

int tmp[10005];
void merge(int a[], int l1, int r1, int l2, int r2, int ans[])
{
    //printf("merging: l1=%d, r1=%d, l2=%d, r2=%d\n", l1, r1, l2, r2);
    int p=0;
    while(l1 < r1 && l2 < r2)
    {
        if(a[l1] < a[l2])ans[p++] = a[l1++];
        else ans[p++] = a[l2++];
    }
    while(l1 < r1)ans[p++] = a[l1++];
    while(l2 < r2)ans[p++] = a[l2++];
    //printlist(ans, p);
}
void mergesort(int a[], int left, int right)
{
    if(right - left <= 1)return;
    int mid = (left + right) / 2, size;
    mergesort(a, left, mid);
    mergesort(a, mid, right);
    //printf("\nnow processing range: left=%d, right=%d\n", left, right);
    //printlist(a, la);
    merge(a, left, mid, mid, right, tmp);
    for(int i=0;i<right-left;i++)a[left+i] = tmp[i];
}

int PairCount(int a[], int la, int b[], int lb, int tot)
{
    int ans = 0;
    int i = 0, j = lb-1;
    int tmp;
    for(;i<la;i++)
    {
        for(;a[i]+b[j]>tot&&j>=0;j--);
        for(tmp=j;tmp>=0 && a[i]+b[tmp]==tot;tmp--,ans++);
    }
    return ans;
}

int main()
{
    int m, la, lb, tot;
    int a[10005], b[10005];
    scanf("%d", &m);
    while(m--)
    {
        scanf("%d", &tot);
        scanf("%d", &la);
        for(int i=0;i<la;i++)scanf("%d", &a[i]);
        mergesort(a, 0, la);
        //printlist(a, la);
        scanf("%d", &lb);
        for(int i=0;i<lb;i++)scanf("%d", &b[i]);
        mergesort(b, 0, lb);
        //printlist(b, lb);
        printf("%d\n", PairCount(a, la, b, lb, tot));
        //printlist(a, la);
    }
    return 0;
}
/*
2
99
2
49 49
2
50 50
11
9
1 2 3 4 5 6 7 8 9
10
10 9 8 7 6 5 4 3 2 1
*/