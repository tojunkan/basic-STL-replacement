#include<stdio.h>
#include<stdlib.h>
#include<limits.h>

#define MAXN 200005
int m, n;
int left[MAXN], right[MAXN];
int weight[MAXN], value[MAXN];
long long cnt[MAXN], valcnt[MAXN];

long long CheckResult(int W)
{
    cnt[0] = valcnt[0] = 0;
    for(int i=1;i<=n;i++)
    {
        if(weight[i] >= W)cnt[i] = cnt[i-1]+1, valcnt[i] = valcnt[i-1] + value[i];
        else cnt[i] = cnt[i-1], valcnt[i] = valcnt[i-1];
    }
    long long ans = 0;
    for(int i=0;i<m;i++)
    {
        ans += (cnt[right[i]] - cnt[left[i] - 1]) * (valcnt[right[i]] - valcnt[left[i] - 1]);
    }
    return ans;
}

int main()
{
    long long s, diff, res;
    int maxw = -1;
    scanf("%d%d%lld", &n, &m, &s);
    for(int i=1;i<=n;i++)
    {
        scanf("%d%d", &weight[i], &value[i]);
        if(weight[i] > maxw)maxw = weight[i];
    }
    for(int i=0;i<m;i++)scanf("%d%d", &left[i], &right[i]);
    diff = LLONG_MAX;
    int l=0, r=maxw+1, mid;
    while(l<=r)
    {
        mid = (l + r)/2;
        res = CheckResult(mid);
        long long newdiff = (res >= s)?res - s :s - res;
        if(newdiff < diff)diff = newdiff;
        if(res > s)l = mid+1;
        else if(res < s)r = mid-1;
        else break;
    }
    printf("%lld", diff);
    return 0;
}
