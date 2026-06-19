#include<stdio.h>

int map[105][105];
int dx[] = {1, 1, 1, 0, 0, -1, -1, -1};
int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};

inline int validate(int x, int y, int m, int n)
//always remenber that n represents rows, while m represents columns.
{
    return (x>=0 && x<n && y>=0 && y<m && !map[x][y]);
}

void fill_field(int x, int y, int m, int n)
{
    if(map[x][y] == 1)return;
    map[x][y]=1;
    int nx, ny;
    for(int i=0;i<8;i++)
    {
        nx = x + dx[i], ny = y + dy[i];
        if(validate(nx, ny, m, n))fill_field(nx, ny, m, n);
    }
}

int count(int m, int n)
{
    int ans = 0;
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<m;j++)
        {
            if(map[i][j])continue;
            fill_field(i, j, m ,n);
            ans++;
        }
    }
    return ans;
}

int main()
{
    int n, m;
    char tmp = 'a';
    scanf("%d%d", &n, &m);
    while(m != 0 && n != 0)
    {
        getchar();
        for(int i=0;i<n;i++)
        {
            for(int j=0;j<m;j++)
            {
                scanf("%c", &tmp);
                // printf("%c", tmp);
                if(tmp == '@')map[i][j] = 0;
                else if(tmp == '*')map[i][j] = 1;
            }
            getchar();//absorb the enter in the buffer.
        }
        printf("%d\n", count(m, n));
        scanf("%d%d", &n, &m);
    }
    return 0;
}
/*
1 1
*
3 5
*@*@*
**@**
*@*@*
1 8
@@****@*
5 5
****@
*@@*@
*@**@
@@@*@
@@**@
0 0
*/