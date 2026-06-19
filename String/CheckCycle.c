#include<stdio.h>
#include<stdlib.h>
#include<string.h>

const int MAXN = 10005;
char str[MAXN * 2], rot_str[MAXN];

int *get_next(char *s)
{
    int len = strlen(s), j;
    if(len == 0)return NULL;
    int *next = (int *)malloc(sizeof(int) * len);
    if(next == NULL)return NULL;
    next[0] = 0;
    for(int i=1;i<len;i++)
    {
        j = next[i-1];
        while(j>0 && s[i] != s[j])j = next[j-1];
        if(s[i] == s[j])j++;
        next[i] = j;
    }
    return next;
}

int KMP(char *text, char *pattern)
{
    int lent = strlen(text), lenp = strlen(pattern);
    if(lenp > lent || lenp == 0)return -1;
    int *next = get_next(pattern);
    if(next == NULL)return NULL;
    int i=0, j=0;
    while(i<lent)
    {
        if(text[i] == pattern[j])
        {
            i++, j++;
            if(j == lenp)
            {
                free(next);
                return i - lenp + 1;
            }
        }
        else
        {
            if(j>0)j = next[j-1];
            else i++;
        }
    }
    free(next);
    return -1;
}

int is_rotation(char *str, char *rot_str)
{
    int lens = strlen(str), lenr = strlen(rot_str);
    if(lens != lenr)return 0;
    for(int i=0;i<lens;i++)str[i+lens] = str[i];
    str[lens + lens] = '\0';
    if(KMP(str, rot_str) != -1)return 1;
    return 0;
}

int main()
{
    scanf("%s%s", str, rot_str);
    if(is_rotation(str, rot_str))printf("Yes\n");
    else printf("No\n");
    return 0;
}