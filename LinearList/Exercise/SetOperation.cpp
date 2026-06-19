#include<stdio.h>

int main()
{
    int la, lb, i=0, j=0;
    int a[50], b[50];
    scanf("%d", &la);
    for(int i=0;i<la;i++)scanf("%d", &a[i]);
    scanf("%d", &lb);
    for(int i=0;i<lb;i++)scanf("%d", &b[i]);

    while(i<la && j<lb)
    {
        if(a[i]==b[j])i++, j++;
        else if(a[i]<b[j])printf("%d ", a[i++]);
        else printf("%d ", b[j++]);
    }
    while(i<la)printf("%d ", a[i++]);
    while(j<lb)printf("%d ", b[j++]);
    return 0;
}
/*
8 1 3 5 6 8 10 12 30
3 1 3 7
*/