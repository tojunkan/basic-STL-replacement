#include<stdio.h>

int match(char *pattern, char *text)
{
    int i=0, j=0;
    int fallback = 0;
    int staridx = -1;
    while(text[j] != '\0')
    {
        // printf("now checking char %c at index %d in text if matches with char %c at index %d\n", text[j], j, pattern[i], i);

        if(pattern[i] == text [j] || pattern[i] == '?')i++, j++;
        else if(pattern[i] == '*')staridx = i++, fallback = j;
        else if(staridx != -1)i = staridx + 1, j = ++fallback;
        else return 0;
    }
    while(pattern[i] == '*')i++;
    if(pattern[i] == '\0' && text[j] == '\0')return 1;
    return 0;
}

int main()
{
    char s[100], p[100];
    int n;
    scanf("%d", &n);
    while(n--)
    {
        scanf("%s%s", s, p);
        if(match(p, s) == 1)printf("yes\n");
        else printf("no\n");
    }
    return 0;
}