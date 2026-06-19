#include<stdio.h>

typedef struct {
    int len;
    char word[20];
} Dict;

Dict vocab[10005], match[10005];

int get_len(char *ch)
{
    int len;
    for(len=0;ch[len];len++);
    return len;
}

int is_similar(Dict a, Dict b)
{
    if(a.len < b.len)
    {
        Dict tmp = b;
        b = a;
        a = tmp;
    }
    int i=0, j=0, err=0;
    if(a.len - b.len > 1)return 0;
    //printf("at least the length seems similar.\n");
    if(a.len - b.len == 1)
    {
        for(;i<a.len && j < b.len;)
        {
            if(a.word[i] != b.word[j])i++, err++;
            else i++, j++;
        }
        if(err <= 1)return 1;
        return 0;
    }
    for(;i<a.len;i++)if(a.word[i] != b.word[i])err++;
    if(err == 1)return 1;
    else if(err == 0)return 2;
    //returns 2 when perfectly matched.
    return 0;
}

int main()
{
    // Dict a, b;
    // scanf("%s%s", a.word, b.word);
    // a.len = get_len(a.word);
    // b.len = get_len(b.word);
    // printf("%d %d\n", a.len, b.len);
    // int ans = is_similar(a, b);
    // if(ans == 0)printf("Not even similar.\n");
    // else if(ans == 1)printf("%s and %s are similar.\n", a.word, b.word);
    // else printf("%s and %s are all the same.");
///////////////////////////////////////////////////////
    Dict req;
    int dictlen=0, m = 0, flag, i;
    while(1)
    {
        scanf("%s", req.word);
        req.len = get_len(req.word);
        if(req.word[0] == '#')break;
        vocab[dictlen++] = req;
    }
    while(1)
    {
        m=0;
        scanf("%s", req.word);
        req.len = get_len(req.word);
        if(req.word[0] == '#')break;
        for(i=0;i<dictlen;i++)
        {
            flag = is_similar(req, vocab[i]);
            if(flag == 1)match[m++] = vocab[i];
            else if(flag == 2)break;
        }
        if(flag == 2)
        {
            printf("%s is correct\n", req.word);
            continue;
        }
        printf("%s:", req.word);
        for(i=0;i<m;i++)printf(" %s", match[i].word);//, i==m-1?'\n':' ');
        printf("\n");
    }
    return 0;
}