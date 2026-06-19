#include<stdio.h>
#include<stdlib.h>

int *CheckVisit(int n, int row, int *queens)
{
    int *vis = (int*)malloc(sizeof(int) * n);
    int Diag;
    for(int i=0;i<n;i++)vis[i] = 1;
    for(int i=0;i<row;i++)
    {
        // if(queens[i] == -1)break;
        vis[queens[i]] = 0;
        Diag = queens[i] - row + i;
        if(Diag >= 0 && Diag < n)vis[Diag] = 0;
        Diag = queens[i] + row - i;
        if(Diag >= 0 && Diag < n)vis[Diag] = 0;
    }
    return vis;
}

void QueenPrint(int n, int *queens)
{
    // printf("\n");
    for(int i=0;i<n;i++)printf("%d ", queens[i]+1);
    printf("\n");
    // for(int i=0;i<n;i++)
    // {
    //     for(int j=0;j<n;j++)
    //     {
    //         if(j == queens[i])printf("# ");
    //         else printf(". ");
    //     }
    //     printf("\n");
    // }
}

/**
 * @param row row is the row where the current queen should be placed,
 *                and is the number of the queen that has been on the chessboard.
 */
void DFS(int n, int row, int *queens, int *ans)
{
    if(row == n)
    {
        if(*ans<3)QueenPrint(n, queens);
        (*ans)++;
    }
    int *vis = CheckVisit(n, row, queens);
    for(int i=0;i<n;i++)
    {
        if(vis[i] == 1)
        {
            queens[row] = i;
            DFS(n, row+1, queens, ans);
            queens[row] = -1;
        }
    }
    free(vis);
}

int main()
{
    int n, row=1;
    scanf("%d", &n);
    int *queens = (int*)malloc(sizeof(int) * n);
    int ans = 0;
    DFS(n, 0, queens, &ans);
    printf("%d\n", ans);
    // scanf("%d", &row);
    // while(row != 0)
    // {
    //     for(int i=0;i<row;i++)scanf("%d", &queens[i]);
    //     for(int i=0;i<row;i++)queens[i]--;
    //     vis = CheckVisit(n, row, queens, vis);
    //     for(int i=0;i<n;i++)printf("%d ", vis[i]);
    //     printf("\n");
    //     scanf("%d", &row);
    // }
    return 0;
}