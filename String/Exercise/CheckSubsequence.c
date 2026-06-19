#include<stdio.h>
#include<string.h>
#include<stdlib.h>

int is_subsequence(char *pattern, char *text)
{
    int lenp = strlen(pattern), lent = strlen(text);
    int i=0, j=0;
    for(;i<lent;i++)
    {
        if(text[i] == pattern[j])j++;
    }
    if(j == lenp)return 1;
    return 0;
}

int main()
{
    char s[100005], t[100005];
    while(scanf("%s%s", s, t) == 2)
    {
        if(is_subsequence(s, t))printf("Yes\n");
        else printf("No\n");
    }
    return 0;
}