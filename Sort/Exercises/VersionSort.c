#include<stdio.h>

int getnum(char *a, char **ptr)
{
    if(ptr == NULL || *a == '\0')return -1;
    int ans = 0, flag = 0;
    while(*a != '\0' && *a != '.')flag = 1, ans = ans * 10 + *a - '0', a++;
    if(flag == 0)return -1;
    else *ptr = a;
    return ans;
}

int cmp(char *a, char *b)
{
    int numa, numb;
    while(*a != '\0' && *b != '\0')
    {
        numa = getnum(a, &a);
        numb = getnum(b, &b);
        // printf("%s\t%s\n", a, b);
        if(numa < numb)return -1;
        else if(numa > numb)return 1;
        if((*a != '\0' && *b != '\0'))a++, b++;
    }
    if(*a != '\0')return 1;
    else if(*b != '\0')return -1;
    return 0;
}

void swap(char **a, char **b)
{
    char *t = *a;
    *a = *b;
    *b = t;
}

void qsort(char *a[], int l, int r)
{
    if(r - l <= 1)return;
    char *pivot = a[l];
    int mid = l+1;
    for(int i=l+1;i<r;i++)if(cmp(a[i], pivot) == -1)swap(&a[i], &a[mid++]);
    mid--;
    swap(&a[mid], &a[l]);
    qsort(a, l, mid);
    qsort(a, mid+1, r);
}

int main()
{
    // char versiona[105], versionb[105];
    // while(scanf("%s%s", versiona, versionb) == 2)
    // {
    //     printf("%d\n", cmp(versiona, versionb));
    // }
    int n;
    scanf("%d", &n);
    char a[105][105];
    char *pa[105];
    for(int i=0;i<n;i++)scanf("%s", a[i]);
    for(int i=0;i<n;i++)pa[i] = a[i];
    qsort(pa, 0, n);
    // printf("\n");
    for(int i=0;i<n;i++)printf("%s\n", pa[i]);
    return 0;
}