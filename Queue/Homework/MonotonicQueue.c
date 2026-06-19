#include<stdio.h>
#include<stdlib.h>

typedef int Type;

int is_empty(Type deque[], int *front, int *rear){return ((*rear) - (*front) == 0);}
void push_back(Type deque[], int *front, int *rear, Type x){deque[(*rear)++] = x;}

Type pop_back(Type deque[], int *front, int *rear){return (!is_empty(deque, front, rear))?deque[--(*rear)]:0x80000000;}
Type pop_front(Type deque[], int *front, int *rear){return (!is_empty(deque, front, rear))?deque[(*front)++]:0x80000000;}

Type get_back(Type deque[], int *front, int *rear){return (!is_empty(deque, front, rear))?deque[(*rear)-1]:0x80000000;}
Type get_front(Type deque[], int *front, int *rear){return (!is_empty(deque, front, rear))?deque[(*front)]:0x80000000;}

void print_queue(Type deque[], int *front, int *rear)
{
    for(int i=*front; i<*rear; i++)printf("%d ", deque[i]);
    printf("\n");
}

int* maxSlidingWindow(int* nums, int n, int k) 
{
    int* res = (int*)malloc((n - k + 1) * sizeof(int));
    
    const int MAX_DEQUE=100005;
    Type *dq = (Type *)malloc(n * sizeof(Type));
    //this deque stores indexes, not value.
    //by keeping the deque descending, we can simply grab the largest number
    //by accessing the front of the deque.
    int front = 0, rear = 0;
    
    for (int i = 0; i < n; ++i) {
        while (!is_empty(dq, &front, &rear) && get_front(dq, &front, &rear) <= i - k) {
            pop_front(dq, &front, &rear);
        }//if the index is out of the window, then get out.
        
        while (!is_empty(dq, &front, &rear) && nums[get_back(dq, &front, &rear)] <= nums[i]) {
            pop_back(dq, &front, &rear);
        }// make sure that the deque is descending. if got larger number, then pop it out.
        //the popped number is neither the largest number nor the smallest.
        
        push_back(dq, &front, &rear, i);
        //push the new value into the deque.
        
        if (i >= k - 1) {
            res[i - k + 1] = nums[get_front(dq, &front, &rear)];
            //update the results.
        }
        // print_queue(dq, &front, &rear);
    }
    free(dq);
    return res;
}

int nums[1000005];
int main() 
{
    int n, m, k;
    int *res;
    scanf("%d", &m);
    while(m--)
    {
        scanf("%d%d", &n, &k);
        for(int i=0;i<n;i++)scanf("%d", &nums[i]);
        res = maxSlidingWindow(nums, n, k);
        for (int i = 0; i < n - k + 1; ++i)printf("%d ", res[i]);
        printf("\n");
        free(res);
    }
    return 0;
}
/*
3
8 3
1 3 -1 -3 5 3 6 7
1 1
1
4 3
9 -1 5 4
*/