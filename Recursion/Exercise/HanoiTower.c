#include<stdio.h>

void hanoi(int level, char from, char to, char temp)
{
    if(level == 1)
    {
        printf("%c->%c\n", from, to);
        return;
    }
    hanoi(level-1, from, temp, to);
    printf("%c->%c\n", from, to);
    hanoi(level-1, temp, to, from);
}

int main()
{
    int n;
    scanf("%d", &n);
    hanoi(n, 'A', 'C', 'B');
    return 0;
}