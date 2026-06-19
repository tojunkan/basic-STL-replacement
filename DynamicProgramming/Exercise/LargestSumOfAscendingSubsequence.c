#include<stdio.h>

const int N = 1005;
int find_max(int a[], int pivot, int dp[], int left, int right)
{
    int max = 0;
    for(int i=left;i<right;i++)if(a[i]<pivot && dp[i]>max)max = dp[i];
    return max;
}

int main()
{
    int a[N], dp[N];
    int n, ans = 0;
    scanf("%d", &n);
    for(int i=0;i<n;i++)scanf("%d", a+i);
    // dp[0] = a[0];
    //that's because every element in a is positive.
    //otherwise, dp[0] should be a[0]>0?a[0]:0;
    //and assume that sum of the empty subsequence is zero.
    for(int i=0;i<n;i++)
    {
        dp[i] = a[i] + find_max(a, a[i], dp, 0, i);
        if(ans < dp[i])ans = dp[i];
    }
    printf("%d\n", ans);
    return 0;
}