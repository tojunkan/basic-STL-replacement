#include<stdio.h>
#include<stdlib.h>


int lowbit(int x){return x & -x;}

//return sum from 1 to x.
//if x == 0, then return 0;
int Get_Sum(int x, int *tree)
{
    int sum=0;
    while(x>0)
    {
        sum += tree[x];
        x -= lowbit(x);
    }
    return sum;
}

//change a[index] to val.
void Update_Data(int index, int val, int a[], int tree[],int length)
{
    int diff = val - a[index];
    a[index] += diff;
    for(int i=index;i<=length;i+=lowbit(i))tree[i]+=diff;
}

int *Generate_Fenwick_tree(int a[], int length)
{
    int *tree = (int *)malloc(sizeof(int) * (length + 1));
    //generally, we will not use the index 0.
    for(int i=1;i<=length;i++)tree[i] = a[i];
    int j;
    for(int i=1;i<=length;i++)
    {
        j=i + lowbit(i);
        // tree[i] = Get_Sum(i-1, tree) - Get_Sum(i-lowbit(i), tree) + a[i];
        // this kind of writing is not friendly to large amount of data.
        if(j <= length)tree[j] += tree[i];
        //add from child node.
        //printf("%d %d\n", i, tree[i]);
    }
    return tree;
}

//this function returns the sum of offset's numbers, 
//start counting from the variable "start".
//note that the Sum is counted on a ring, not a list.
int Get_Sum_Rotated(int start, int offset, int length, int *tree)
{
    int tot = Get_Sum(length, tree);
    int sum = tot * (offset / length);
    offset = offset % length;

    if (offset == 0) return sum;

    int R = start + offset - 1;
    if (R <= length) {
        return sum + Get_Sum(R, tree) - Get_Sum(start - 1, tree);
    } else {
        int part1 = Get_Sum(length, tree) - Get_Sum(start - 1, tree);
        int part2 = Get_Sum(R - length, tree);
        return sum + part1 + part2;
    }
}

int Find_Kth(int start, int k, int alive, int length, int *tree)
{
    int left = k;
    int right = length;
    int mid;
    int sum, ans;
    //because k = m % alive, so here means k < alive <= length.
    while(left <= right)
    {
        mid = (left + right) / 2;
        sum = Get_Sum_Rotated(start, mid, length, tree);
        if(sum >= k)
        {
            ans = mid;
            right = mid - 1;
            //writing like this will guarantee that the ans is the smallest offset.
        }
        else left = mid + 1;
    }

    //ans is the offset that satisfy the condition that sum >= k;
    //and the loop breaks only when left > right.
    return ans;
}

int main()
{
    int n, m, alive, num=1, k;
    int offset;
    int a[200004];
    scanf("%d%d", &n, &m);
    alive = n;
    for(int i=1;i<=n;i++)a[i]=1;
    int *fenwick = Generate_Fenwick_tree(a, n);
    while(alive >= 1)
    {
        k = m % alive;
        k = !k?alive:k;
        //m may be very big, even bigger than total number of people.
        offset = Find_Kth(num, k, alive, n, fenwick);
        num = (num + offset - 1) % n;
        num = !num?n:num;
        Update_Data(num, 0, a, fenwick, n);
        alive--;
        printf("%d ", num);
        offset = Find_Kth(num, 1, alive, n, fenwick);
        num = (num + offset - 1) % n;
        num = !num?n:num;
    }
    // int start, offset;
    // scanf("%d%d", &start, &offset);
    // while(start != 0 || offset != 0)
    // {
    //     printf("%d\n", Get_Sum_Rotated(offset, start, n, fenwick));
    //     scanf("%d%d", &start, &offset);
    // }
    free(fenwick);
    return 0;
}