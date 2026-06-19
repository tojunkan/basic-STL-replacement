#include<iostream>
#include<iomanip>
#include<unordered_map>
#include<vector>
#include<string>

using namespace std;

const int N = 100005;
const int INF = 0x3f3f3f3f;

void get_name(int n, unordered_map<string, int>& name, unordered_map<int, string>& id)
{
    id[-1] = "NULL";
    string place;
    for(int i=0;i<n;i++)
    {
        cin>>place;
        name[place] = i;
        id[i] = place;
    }
}
vector<vector<int>> build(int n, unordered_map<string, int>& name)
{
    vector<vector<int>> g(n, vector<int>(n, INF));
    for(int i=0;i<n;i++)g[i][i] = 0;
    int m;
    cin>>m;
    string src, dest;
    int weight, srcnum, destnum;
    for(int i=0;i<m;i++)
    {
        cin>>src>>dest>>weight;
        g[name[src]][name[dest]] = weight;
        g[name[dest]][name[src]] = weight;
    }
    return g;
}

void Floyd(int n, vector<vector<int>>& g, vector<vector<int>>& mindist, vector<vector<int>>& intermedial)
{
    for(int inter = 0;inter < n;inter++)
    {
        for(int src=0;src<n;src++)
        {
            for(int dest=0;dest<n;dest++)
            {
                if(mindist[src][dest] > mindist[src][inter] + mindist[inter][dest])
                {
                    mindist[src][dest] = mindist[src][inter] + mindist[inter][dest];
                    intermedial[src][dest] = inter;
                }
            }
        }
    }
}

void getPath(int u, int v, vector<vector<int>>& intermid, vector<int>& path)
{
    int mid = intermid[u][v];
    if(mid == -1) // u直接到v，无中间点
    {
        path.push_back(u);
        return;
    }
    getPath(u, mid, intermid, path);
    getPath(mid, v, intermid, path);
}

int main()
{
    int n;
    cin>>n;
    unordered_map<string, int> name;
    unordered_map<int, string> id;
    get_name(n, name, id);
    auto g = build(n, name);
    vector<vector<int>> mindist(g), intermedial(n, vector<int>(n, -1));
    
    // for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(g[i][j] != INF)intermedial[i][j] = 0;
    Floyd(n, g, mindist, intermedial);
    // for(int i=0;i<n;i++)
    // {
    //     for(int j=0;j<n;j++)cout<<setw(15)<<g[i][j]<<"\t";
    //     cout<<endl;
    // }
    // for(int i=0;i<n;i++)
    // {
    //     for(int j=0;j<n;j++)cout<<setw(15)<<mindist[i][j]<<"\t";
    //     cout<<endl;
    // }
    // for(int i=0;i<n;i++)
    // {
    //     for(int j=0;j<n;j++)cout<<setw(15)<<id[intermedial[i][j]]<<"\t";
    //     cout<<endl;
    // }
    int m;
    string src, dest;
    cin>>m;
    while(m--)
    {
        cin>>src>>dest;
        int st = name[src], ed = name[dest];
        vector<int> path;
        getPath(st, ed, intermedial, path);
        if(st != ed)path.push_back(ed);
        for(int i=0;i<path.size();i++)
        {
            if(i>0)cout<<"->("<<mindist[path[i-1]][path[i]]<<")->";
            cout<<id[path[i]];
        }
        cout<<endl;
    }
    return 0;
}