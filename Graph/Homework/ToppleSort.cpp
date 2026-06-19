#include<cstdio>
#include<vector>
#include<queue>

using namespace std;

bool toposort(int n, vector<vector<int>>& graph, vector<int>& res)
{
    priority_queue<int, vector<int>, greater<int>> q;
    vector<int> inDeg(n+1, 0);

    for(int i=1;i<=n;i++)
        for(int v : graph[i])//that means one edge points from i to v.
            inDeg[v]++;
    // for(int i=1;i<=n;i++)printf("%d ", inDeg[i]);
    // printf("\n");
    for(int i=1;i<=n;i++)if(inDeg[i] == 0)q.push(i);
    while(!q.empty())
    {
        int cur = q.top();
        q.pop();
        res.push_back(cur);
        // printf("%d ", cur);
        for(int i : graph[cur])
        {
            inDeg[i]--;
            if(inDeg[i] == 0)q.push(i);
        }
    }

    return res.size() == n;

}

vector<vector<int>> GraphConstruct(int n, int m)
{
    vector<vector<int>> g(n+1);
    int src, dest;
    for(int i=0;i<m;i++)
    {
        scanf("%d%d", &src, &dest);
        g[src].push_back(dest);
    }
    return g;
}

int main()
{
    int m, n;
    scanf("%d%d", &n, &m);
    vector<vector<int>> g = GraphConstruct(n, m);
    vector<int> res;
    if(!toposort(n, g, res))printf("ERROR\n");
    else 
    {
        for(int i : res)printf("v%d ", i);
        printf("\n");
    }
    return 0;
}
/*
6 8
1 2
1 3
1 4
3 2
3 5
4 5
6 4
6 5
*/