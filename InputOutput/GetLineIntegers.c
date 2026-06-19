#include<stdio.h>
#include<stdlib.h>

/**
 * @brief read all integers in one line(reading stops when reaching '\n' or End Of File)
 * @param cap max reading numbers, or capability.
 * @param outCnt the number of integers read.
 * @return the array called by malloc, which has a length of cap.
 */
int* readLine(int cap, int* outCnt)
{
    *outCnt = 0;
    if (cap <= 0 || outCnt == NULL)return NULL;
    int* arr = (int*)malloc(sizeof(int) * cap);
    if (arr == NULL)return NULL;

    int c;
    while (1)
    {
        c = getchar();
        if (c == '\n' || c == EOF)break;
        if (c == ' ' || c == '\t' || c == '\r')continue;

        int sign = 1;
        if (c == '-')
        {
            sign = -1;
            c = getchar();
            if (c < '0' || c > '9')continue;
        }

        if (c >= '0' && c <= '9')
        {
            int num = 0;
            do
            {
                num = num * 10 + (c - '0');
                c = getchar();
            } while (c >= '0' && c <= '9');
            ungetc(c, stdin);

            num *= sign;
            if (*outCnt < cap)
            {
                arr[*outCnt] = num;
                (*outCnt)++;
            }
        }
    }
    return arr;
}

int main()
{
    int *arr, n;
    arr = readLine(100005, &n);
    for(int i=0;i<n;i++)printf("%d ", arr[i]);
    free(arr);
    return 0;
}