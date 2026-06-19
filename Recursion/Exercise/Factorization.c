#include<stdio.h>

int is_prime[40005];
int factors[40005];
int prime[4005], plen=0;
void get_prime(int n)
{
    is_prime[0] = is_prime[1] = 1;
    for(int i=2;i<=n;i++)
    {
        // printf("checking number %d..", i);
        if(is_prime[i] == 0)
        {
            prime[plen++] = i;
            // printf("\tnumber %d is a prime number!", i);        
            for(int j=0;j < plen && prime[j] <= i && i * prime[j] <= n;j++)
            {
                // printf("\n%d", prime[j]);
                is_prime[i * prime[j]] = 1;
            }
        }
        else
        {
            for(int j=0;j<plen && i * prime[j] <= n;j++)
            {
                // printf("\n number %d has biggest factor %d", i * prime[j], i);
                is_prime[i * prime[j]] = 1;
                if(i % prime[j] == 0)break;
            }
        }
        // printf("\n");
    }
}

int get_factors(int n, int min)
{
    // printf("searching factors of %d, minimum should be %d.\n", n, min);
    if(n == 1)return 1;
    int ans = 0;
    for(int i=min; i*i <= n;i++)
    {
        if(n % i == 0)
        {
            // printf("found factor %d\n", i);
            ans += get_factors(n/i, i);
            // printf("updated answer to :%d\n", ans);
        }
    }
    return ans + 1;
}

int main()
{
    int m, n;
    get_prime(32767);
    scanf("%d", &m);
    while(m--)
    {
        scanf("%d", &n);
        printf("%d\n", get_factors(n, 2));
        // for(int i=0;i<plen && prime[i] < n;i++)printf("%d ", prime[i]);
    }
    return 0;
}
/*
2
10
12

 */