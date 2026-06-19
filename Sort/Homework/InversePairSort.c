#include<stdio.h>
#include<string.h>

typedef struct {
    char str[55], tmp[55], backup[55];
    int len, InvPair;
}string;

int merge(char *a, char *tmp, int l1, int r1, int l2, int r2)
{
    int i = l1, j = l2, len1 = r1 - l1, len2 = r2 - l2, ans=0, idx=l1;
    while(i < r1 && j < r2)
    {
        if(a[i] <= a[j])tmp[idx++] = a[i++];
        else 
        {
            ans += r1 - i;
            // printf("found InversePairs %d %d %d\n", i, j, r1);
            tmp[idx++] = a[j++];
        }
    }
    while(i < r1)tmp[idx++] = a[i++];
    while(j < r2)tmp[idx++] = a[j++];
    // tmp[r2] = '\0';
    // printf("merge completed:%s\n", tmp+l1);
    for(int i=l1;i<r2;i++)a[i] = tmp[i];
    return ans;
}

void merge_str(string *a, string *tmp, int l1, int r1, int l2, int r2)
{
    int i = l1, j = l2, len1 = r1 - l1, len2 = r2 - l2, ans=0, idx=l1;
    while(i < r1 && j < r2)
    {
        if(a[i].InvPair <= a[j].InvPair)tmp[idx++] = a[i++];
        else tmp[idx++] = a[j++];
    }
    while(i < r1)tmp[idx++] = a[i++];
    while(j < r2)tmp[idx++] = a[j++];
    // tmp[r2] = '\0';
    // printf("merge completed:%s\n", tmp+l1);
    for(int i=l1;i<r2;i++)a[i] = tmp[i];
}

int mergesort(char a[], char tmp[], int l, int r)
{
    if(r - l <= 1)return 0;
    int mid = (l + r)/2, InvPair = 0;
    InvPair += mergesort(a, tmp, l, mid);
    // printf("completed range from %d, to %d, InvPairs:%d\n", l, mid, InvPair);
    InvPair += mergesort(a, tmp, mid, r);
    // printf("completed range from %d, to %d, InvPairs:%d\n", mid, r, InvPair);
    InvPair += merge(a, tmp, l, mid, mid, r);
    return InvPair;
}

void mergesort_str(string a[], string tmp[], int l, int r)
{
    if(r - l <= 1)return;
    int mid = (l + r)/2;
    mergesort_str(a, tmp, l, mid);
    // printf("completed range from %d, to %d, InvPairs:%d\n", l, mid, InvPair);
    mergesort_str(a, tmp, mid, r);
    // printf("completed range from %d, to %d, InvPairs:%d\n", mid, r, InvPair);
    merge_str(a, tmp, l, mid, mid, r);
}

void get_str(string *s)
{
    scanf("%s", s->str);
    strcpy(s->backup, s->str);
    s->InvPair = 0;
    s->len = strlen(s->str);
    s->InvPair = mergesort(s->backup, s->tmp, 0, s->len);
}

inline void print_str(string s){printf("len:%d\nstring:\t\t%s\nsorted string:\t%s\nInversePairs:%d\n", s.len, s.str, s.backup, s.InvPair);}

int main()
{
    string a[105], tmp[105];
    int n;
    scanf("%d", &n);
    for(int i=0;i<n;i++)get_str(a+i);
    // for(int i=0;i<n;i++)print_str(a[i]);
    mergesort_str(a, tmp, 0, n);
    // for(int i=0;i<n;i++)print_str(a[i]);
    for(int i=0;i<n;i++)printf("%s\n", a[i].str);
    return 0;
}