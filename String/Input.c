#include<stdio.h>
#include<string.h>

//this function gets  one line from the iostream.
//argument maxn means the accepted max string length,
//not the size of the buffer (should have more than 1 byte to store '\0').
//note that '\n' will be readed from the stream.
int input(char *buff, int maxn)
{
    if(buff == NULL || maxn < 0)return -1;
    int i=0;
    int ch;
    //type char may be signed or unsigned either, so int is better.
    while((ch = getchar()) != EOF && ch != '\n' && i<maxn)buff[i++] = ch;
    buff[i] = '\0';
    return i;
}

// int main()
// {
//     char str[1005];
//     input(str, 1004);
//     printf("%s", str);
//     return 0;
// }