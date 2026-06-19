#include<stdio.h>
#include<string.h>

int input(char *buffer, int max)
{
    int i=0;
    char tmp;
    while(i < max &&(tmp = getchar()) != EOF && tmp != '\n')
    {
        buffer[i++] = tmp;
    }
    buffer[i] = '\0';
    return i;
}

//NOTE: the pointer a and b can not points to the same memory!!!
void swap(char *a, char *b)
{
    *a = *a ^ *b;
    *b = *a ^ *b;
    *a = *a ^ *b;
}

//this function flips the string slice with range [left, right).
void flip(char *str, int left, int right)
{
    for(right--;left<right;left++,right--)
        swap(str+left, str+right);
}

void wordflip(char *str, int len)
{
    int start = -1;
    for(int i=0;i<=len;i++)
    //including the ending character '\0' to ensure the last word can be fliped.
    {
        if(start == -1 && str[i] != ' ')start = i;
        else if((str[i] == ' ' || str[i] == '\0') && start != -1)
        {
            flip(str, start, i);
            start = -1;
        }
    }
}
int main()
{
    char str[505];
    int len = input(str, sizeof(str) / sizeof(char) - 1);
    wordflip(str, len);
    printf("%s\n", str);
    return 0;
}