#include<stdio.h>
#include<stdlib.h>

int get_len(char *ch)
{
    int len;
    for(len=0;ch[len];len++);
    return len;
}

int *generate_prefix(char *str, int len)
{
    int *pi = (int *)malloc(sizeof(int) * len);
    int j=0;
    pi[0] = 0;
    for(int i=1;i<len;i++)
    {
        j=pi[i-1];
        while(j != 0 && str[i] != str[j])
        {
            //printf("%c %c %d\n", str[i], str[pi[j-1]], j);
            j = pi[j-1];
        }
        //printf("%d\n", j);
        if(str[i] == str[j])j++;
        pi[i] = j;
    }
    return pi;
}

int main()
{
    char ch[100005];
    int n;
    scanf("%s", ch);
    n = get_len(ch);
    int *pi = generate_prefix(ch, n);
    // for(int i = 0;i<n;i++)printf("%d ", pi[i]);
    // printf("\n");
    int i = pi[n-1];
    while(1)
    {
        printf("%d ", n-i);
        if(i == 0)break;
        i = pi[i-1];
    }
    free(pi);
    return 0;
}