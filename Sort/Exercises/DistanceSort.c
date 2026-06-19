#include<stdio.h>
#include<math.h>

typedef struct {
    int x, y, z;
    int order;
} Point;

typedef struct {
    Point a, b;
    double d;
} PointPair;

inline double dist(Point a, Point b)
{
    int x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    return sqrt(x * x + y * y + z * z);
}

int cmp(PointPair a, PointPair b)
{
    if(a.d < b.d) return -1;//descending distance
    if(a.d > b.d) return 1;
    if(a.a.order < b.a.order) return 1;//ascending order
    if(a.a.order > b.a.order) return -1;
    if(a.b.order < b.b.order) return 1;
    if(a.b.order > b.b.order) return -1;
    printf("something went wrong.\nthe program is not supposed to reach here./n");
    return 0;
}

void merge(PointPair a[], PointPair tmp[], int l1, int r1, int l2, int r2)
{
    int l = l1>l2?l2:l1, r = r1>r2?r1:r2;
    int cpyl = l;
    while(l1 < r1 && l2 < r2)
    {
        if(cmp(a[l1], a[l2]) < 0)tmp[l++] = a[l2++];//descending
        else tmp[l++] = a[l1++];
    }
    while(l1 < r1)tmp[l++] = a[l1++];
    while(l2 < r2)tmp[l++] = a[l2++];
    for(;cpyl < r;cpyl++)a[cpyl] = tmp[cpyl];
}

void mergesort(PointPair a[], PointPair tmp[], int l, int r)
{
    if(r - l <= 1)return;
    int mid = (l + r) / 2;
    mergesort(a, tmp, l, mid);
    mergesort(a, tmp, mid, r);
    merge(a, tmp, l, mid, mid, r);
}

int main()
{
    int n;
    Point pnt[15];
    PointPair pairs[105], tmp[105];
    int len=0;
    scanf("%d", &n);
    for(int i=0;i<n;i++)
    {
        scanf("%d%d%d", &pnt[i].x, &pnt[i].y, &pnt[i].z);
        pnt[i].order = i+1;
        for(int j=0;j<i;j++)
        {
            pairs[len].a = pnt[j];
            pairs[len].b = pnt[i];
            pairs[len].d = dist(pairs[len].a, pairs[len].b);
            len++;
        }
    }
    // for(int i=0;i<len;i++)printf("(%d,%d,%d)-(%d,%d,%d)=%.2lf\n", pairs[i].a.x, pairs[i].a.y, pairs[i].a.z, pairs[i].b.x, pairs[i].b.y, pairs[i].b.z, pairs[i].d);
    // printf("\n");
    mergesort(pairs, tmp, 0, len);
    for(int i=0;i<len;i++)printf("(%d,%d,%d)-(%d,%d,%d)=%.2lf\n", pairs[i].a.x, pairs[i].a.y, pairs[i].a.z, pairs[i].b.x, pairs[i].b.y, pairs[i].b.z, pairs[i].d);
    return 0;
}