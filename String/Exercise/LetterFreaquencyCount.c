#include<stdio.h>
#include<string.h>

void swap(int *a, int *b)
{
    int t = *a;
    *a = *b;
    *b = t;
}

int partion(int a[], int l, int r)
{
    int pivot = a[r-1];
    int i = l - 1;
    for(int j=l; j<r-1; j++)if(a[j]>pivot)swap(&a[++i], &a[j]);
    i++;
    swap(&a[i], &a[r-1]);
    return i;
}

void quicksort(int a[], int l, int r)
{
    if(r-l > 1)
    {
        int p = partion(a, l, r);
        quicksort(a, l, p);
        quicksort(a, p+1, r);
    }
}

int main()
{
    char a[105], b[105];
    int freqa[26], freqb[26];
    memset(freqa, 0, sizeof(freqa));
    memset(freqb, 0, sizeof(freqb));
    scanf("%s%s", a, b);
    if(strlen(a) != strlen(b))
    {
        printf("NO\n");
        return 0;
    }
    for(int i=0;a[i] != '\0';i++)freqa[a[i] - 'A']++, freqb[b[i] - 'A']++;

    quicksort(freqa, 0, 26);
    quicksort(freqb, 0, 26);
    for(int i=0;i<26;i++)
    {
        if(freqa[i] != freqb[i])
        {
            printf("NO\n");
            return 0;
        }
    }
    printf("YES");
    return 0;
}