#include<cstdio>
#include<vector>
#include<queue>

using namespace std;
using VisitFunc = void(*)(int);

//return 1 if all vertex can be visited.
bool BreadthFirstSearch(int start, int n, vector<vector<int>>& g, VisitFunc func)
{
    queue<int> q;
    vector<bool> vis(n+1, false);
    vis[start] = true;
    q.push(start);
    while(!q.empty())
    {
        int cur = q.front();
        if(func)func(cur);
        q.pop();
        for(int i : g[cur])
        {
            if(!vis[i])
            {
                vis[i] = true;
                q.push(i);
            }
        }
    }
    for(int i=1;i<=n;i++)if(vis[i] == false)return false;
    return true;
}

vector<vector<int>> GraphConstruct(int n, int m)
{
    vector<vector<int>> g(n+1);
    int src, dest;
    for(int i=0;i<m;i++)
    {
        scanf("%d%d", &src, &dest);
        g[src].push_back(dest);
        g[dest].push_back(src);
    }
    return g;
}

int main()
{
    int n, m;
    scanf("%d%d", &n, &m);
    vector<vector<int>> graph = GraphConstruct(n, m);
    if(BreadthFirstSearch(1, n, graph, nullptr))printf("YES\n");
    else printf("NO\n");
    return 0;
}