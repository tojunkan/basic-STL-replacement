#include<cstdio>
#include<set>
#include<vector>
#include<queue>
#include<list>

using namespace std;


vector<vector<int>> build(int n)
{
    vector<vector<int>> g(n, vector<int>(n, 0x3f3f3f3f));
    char src, dest;
    int m, weight;
    for(int i=0;i<n-1;i++)
    {
        scanf(" %c", &src);
        src -= 'A';
        scanf("%d", &m);
        for(int j=0;j<m;j++)
        {
            scanf(" %c%d", &dest, &weight);
            
            dest -= 'A';
            g[src][dest] = weight;
            g[dest][src] = weight;
        }
    }
    return g;
}

const int INF = 0x3f3f3f3f;
int Prim(vector<vector<int>>& g, int n)
{
    int res=0;
    vector<int> dist(n, INF);
    vector<bool> vis(n, false);
    //initialize
    dist[0] = 0;
    int NewVert = 0;
    for(int i=0;i<n-1;i++)
    {
        int MinWeight = INF, NewCandidate = -1;
        vis[NewVert] = true;
        for(int j=0;j<n;j++)
        {
            //j must not be visited;
            //there is an edge between NewVert and j.
            if(g[NewVert][j] != INF && vis[j] == false)
            {
                //update the distance from j to the tree.
                if(g[NewVert][j] < dist[j])dist[j] = g[NewVert][j];
            }
            if(dist[j] < MinWeight && vis[j] == false)MinWeight = dist[j], NewCandidate = j;
        }
        if(NewCandidate == -1)return -1;
        NewVert = NewCandidate;
        res += MinWeight;
        // printf("%d edge weight: %d, total res %d\n", NewVert, MinWeight, res);
    }
    return res;
}

int main()
{
    int n;
    while(scanf("%d", &n) && n != 0)
    {
        auto graph = build(n);
        int ans = Prim(graph, n);
        printf("%d\n", ans);
    }
    return 0;
}
/*
9
A 2 B 12 I 25
B 3 C 10 H 40 I 8
C 2 D 18 G 55
D 1 E 44
E 2 F 60 G 38
F 0
G 1 H 35
H 1 I 35
3
A 2 B 10 C 40
B 1 C 20
0
*/