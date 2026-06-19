#include<stdio.h>
#include<string.h>

int next(int n, bool alive[], int start)
{
    for(start=(start+1)%n;alive[start];start = (start+1)%n);//printf("%d\n", start+1);
    //printf("next monkey is:%d\n", start+1);
    return start;
}
int main()
{
    int n, m, alive, number;
    bool living[305];
    scanf("%d%d", &n, &m);
    while(n!=0 || m!=0)
    {
        memset(living, 0, sizeof(living));
        
        //printf("total %d monkeys\n", n);
        alive = n;
        number = 0;//note that here number starts from 0, not 1
        while(alive > 1)
        {
            for(int i=1;i<m;i++)number = next(n, living, number);
            living[number] = 1;
            //printf("the number %d monkey is out.\n", number+1);
            alive--;
            number = next(n, living, number);
        }
        printf("%d\n", number + 1);
        scanf("%d %d", &n, &m);
    }

    return 0;
}
/*
6 2
12 4
8 3
0 0
*/