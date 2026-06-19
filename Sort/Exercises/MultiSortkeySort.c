#include<stdio.h>

typedef struct{
    char name[1005];
    int audiences;
    int score;
} Movie;

int cmp(Movie a, Movie b)
{
    //if a > b return 1;
    //if a < b return -1;
    //if a == b return 0;
    if(a.score > b.score)return 1;
    else if(a.score < b.score)return -1;
    if(a.audiences > b.audiences)return 1;
    else if(a.audiences < b.audiences)return -1;
    return 0;
}

void swap(Movie *a, Movie *b)
{
    Movie t = *a;
    *a = *b;
    *b = t;
}

void qsort(Movie a[], int l, int r)
{
    if(r - l <= 1)return;
    Movie pivot = a[l];
    int mid = l+1;
    for(int i=l+1;i<r;i++)if(cmp(pivot, a[i]) < 0)swap(&a[i], &a[mid++]);
    mid--;
    swap(&a[l], &a[mid]);
    qsort(a, l, mid);
    qsort(a, mid+1, r);
}

Movie a[10005];
int main()
{
    int n;
    scanf("%d", &n);
    for(int i=0;i<n;i++)scanf("%s%d%d", a[i].name, &a[i].score, &a[i].audiences);
    qsort(a, 0, n);
    for(int i=0;i<n;i++)printf("%s\n", a[i].name);
    return 0;
}