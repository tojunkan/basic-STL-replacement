#include<stdio.h>
#include<string.h>
#include<ctype.h>

void swap(char **a, char **b)
{
    char *t = *a;
    *a = *b;
    *b = t;
}

int cmp(char *a, char *b, int dir, int ign_cap)
{
    //if dir == 1, then cmp returns 1 if a>b;
    //if dir == -1, then cmp returns 1 if a<b.
    // printf("%s\n%s\n\n", a, b);
    char cha=*a, chb=*b;
    while(cha != '\0' && chb != '\0')
    {
        if(ign_cap)
        {
            if(cha >='A' && cha<='Z')cha = cha - 'A' + 'a';
            if(chb >='A' && chb<='Z')chb = chb - 'A' + 'a';
        }
        // printf("%c %c\n", cha, chb);
        if(cha < chb)return -1 * dir;
        else if(cha > chb)return 1 * dir;
        else a++, b++;
        cha=*a, chb=*b;
    }
    if(*a != '\0')return 1 * dir;
    else if(*b != '\0')return -1 * dir;
    return 0;
}

int get_line(char buff[], int maxn)
{
    int idx, i=0, ch;
    while(isspace((ch = getchar())))
    {
        if(ch == '\n')
        {
            buff[0] = '\0';
            return 0;
        }
    }
    buff[i++] = ch;
    while((ch = getchar()) != EOF && ch != '\n' && i < maxn)buff[i++] = ch;
    for(idx = i;idx > 0 && isspace(buff[idx-1]);idx--);
    buff[idx] = '\0';
    // printf("%d\n", idx);
    return idx;
}

void qsort(char *a[], int l, int r, int dir, int ign_cap)
{
    // printf("%d %d %d\n",a[l], l, r);
    if(r-l <= 1)return;
    char *pivot = a[l];
    int i=l+1, mid = l+1;
    for(i=l+1;i<r;i++)if(cmp(a[i], pivot, dir, ign_cap) == -1)swap(&a[mid++], &a[i]);
    mid--;
    swap(&a[l], &a[mid]);
    qsort(a, l, mid, dir, ign_cap);
    qsort(a, mid+1, r, dir, ign_cap);
}

const int MAXN = 105;
const int MAXLEN = 10005;
int main()
{
    int n, flag = 0;
    char pattern[10], a[MAXN][MAXLEN];
    char *parr[MAXN];
    scanf("%s", pattern);
    scanf("%d", &n);
    getchar();
    for(int i=0;i<n;i++)get_line(a[i], 10000);
    if(pattern[0] == 'n')flag += 2;

    for(int i=0;i<n;i++)parr[i] = a[i];
    if(pattern[flag] == 'i')qsort(parr, 0, n, 1, flag);
    else if(pattern[flag] == 'd')qsort(parr, 0, n, -1, flag);
    for(int i=0;i<n;i++)printf("%s\n", parr[i]);
    return 0;
}