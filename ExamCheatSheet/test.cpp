#include<iostream>
#include<vector>
#include<queue>
using namespace std;

vector<int> topo_sort(int n, const vector<pair<int, int>>& edges)
{
    vector<vector<int>>g(n+1);
    vector<int> indeg(n+1, 0);
    for(auto [u, v] : edges){g[u].push_back(v); indeg[v]++;}
    queue<int> pq;
    for(int i=1;i<=n;i++)if(!indeg[i])pq.push(i);
    vector<int> res;
    while(!pq.empty())
    {
        int u=pq.front();
        pq.pop();
        res.push_back(u);

        for(int v : g[u])
        {
            indeg[v]--;
            if(indeg[v] == 0)pq.push(v);
        }
    }
    return res;
}
int main()
{
    int n, dest;
    vector<pair<int, int>> e;
    cin>>n;
    for(int i=1;i<=n;i++)
    {
        while(cin>>dest && dest != 0)
        {
            e.push_back(make_pair(i, dest));
        }
    }
    auto ans = topo_sort(n, e);
    // cout<<ans.size();
    for(int i=0;i<n;i++)cout<<ans[i]<<" ";
    cout<<endl;
    return 0;
}
/*
5
0
4 5 1 0
1 0
5 3 0
3 0
*/