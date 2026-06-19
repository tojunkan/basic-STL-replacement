#include<stdio.h>
#include<string.h>

int findmax(char *ch)
{
    int max = -1000, maxidx=-1;
    for(int i=0;ch[i];i++)if(ch[i]>max)max=ch[i], maxidx=i;
    return maxidx;
}

void strins(char *dest, int pos, char *src)
{
    int lend, lens;
    for(lend=0;dest[lend];lend++);
    for(lens=0;src[lens];lens++);
    // printf("%d %d\n", lend, lens);
    int i;
    for(i=lend-1;i>pos;i--)dest[i+lens] = dest[i];
    for(int i=0;i<lens;i++)dest[i+pos+1] = src[i];
    dest[lens+lend]='\0';
}

int main()
{
    char str[15], substr[5];
    int k;
    k = scanf("%s%s", str, substr);
    while(k == 2)
    {    
        int i = findmax(str);
        // printf("%d\n", i);
        strins(str, i, substr);
        printf("%s\n", str);
        k = scanf("%s%s", str, substr);
    }
    return 0;
}