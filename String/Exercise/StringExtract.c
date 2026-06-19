#include<stdio.h>
#include<string.h>
#include<stdlib.h>

int log(int x)
{
    x = (x & 0x80000000)?-x:x;
    //bug: if x == INT_MIN, then -x = x = INT_MIN.
    //but seems that the following calculation can yeild correct answer.
    if(x==0)return 0x80000000;
    x |= x>>1;
    x |= x>>2;
    x |= x>>4;
    x |= x>>8;
    x |= x>>16;
    x -= (x>>1);
    x -= 1;
    //printf("%d\n", x);

    //unsigned ux = (unsigned)x;
    x = (x & 0x55555555) + ((x>>1) & 0x55555555);
    x = (x & 0x33333333) + ((x>>2) & 0x33333333);
    x = (x & 0x0F0F0F0F) + ((x>>4) & 0x0F0F0F0F);
    x = (x & 0x00FF00FF) + ((x>>8) & 0x00FF00FF);
    x = (x & 0x0000FFFF) + ((x>>16) & 0x0000FFFF);
    return x;
}

char *extraction(char * str)
{
    int len = strlen(str);
    int pswdlen = log(len);
    // printf("%d\n", pswdlen);
    char *password = (char *)malloc(sizeof(char) * (pswdlen+2));
    int idx=0, sgn=1;
    for(int i=pswdlen;i>=0;i--, sgn*=-1)
    {
        // printf("%d\n", idx);
        password[pswdlen-i] = str[(1<<idx) - 1];
        idx += (sgn * i);
    }
    password[pswdlen+1] = '\0';
    return password;
}


int main()
{
    char string[100005];
    int x;
    scanf("%s", &string);
    char *password = extraction(string);
    printf("%s", password);
    free(password);
    return 0;
}