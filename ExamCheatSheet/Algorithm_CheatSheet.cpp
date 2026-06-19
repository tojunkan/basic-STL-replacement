/*============================================================================
 *  数据结构与算法 上机考试 Cheat Sheet (C++ STL)
 *  题库: http://forhuwei.openjudge.cn/
 *
 *  结构：Part A = 泛型算法模板（含详细注释，讲清楚边界和为什么这样写）
 *        Part B = 每道题如何套用泛型模板（哪里改、改什么）
 *        Part C = 多变量DP实例
 *        Part D = 数据规模速查
 *============================================================================*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
const int INF = 0x3f3f3f3f;
const ll LINF = 0x3f3f3f3f3f3f3f3fLL;

/*============================================================================
 * PART A — 泛型算法模板
 * 每个模板都有详尽的注释说明「为什么这样写」、「边界在哪」、「如何修改」
 *============================================================================*/

// ==================== A1. IO 模板 ====================
/*
 * 读入模式总汇。每道题只需要选一种。
 *
 * ① 已知测试组数 T
 *   int T; cin >> T; while(T--) { solve(); }
 *
 * ② 读到 EOF（适合不知道多少组 / 直到文件结束）
 *   int x; while(cin >> x) { ... }
 *   string s; while(getline(cin, s)) { ... }
 *
 * ③ 读到特定结束标记（如 #）
 *   string s; while(getline(cin, s) && s != "#") { ... }
 *
 * ④ 以 0 结束
 *   int n; while(cin >> n && n != 0) { ... }
 *
 * ⑤ 一行不定量整数 → stringstream
 *   string line; getline(cin, line);
 *   stringstream ss(line); int v; vector<int> a; while(ss >> v) a.push_back(v);
 *
 * ⑥ 加速（放 main 开头）
 *   ios::sync_with_stdio(false); cin.tie(0);
 *   // 用了这个就别混用 scanf/printf 和 cin/cout
 */

// ==================== A2. 表达式求值框架（中缀 / 后缀 / 布尔）====================
/*
 * ┌────────────── 核心思想 ──────────────┐
 * │ 双栈法：操作数栈 val + 运算符栈 op    │
 * │ 遇到数字 → 压 val                     │
 * │ 遇到 (   → 压 op                     │
 * │ 遇到 )   → 不断 apply 直到弹出 (      │
 * │ 遇到运算符 → 栈顶优先级 ≥ 当前则先算   │
 * │ 最后清空 op 栈                        │
 * └──────────────────────────────────────┘
 *
 * ★ 优先级表（这是唯一需要修改的地方）：
 *    中缀四则运算: +/-=1, * / /=2
 *    布尔表达式:   !=3(最高单目), &=1, |=0（此处数字越大越优先）
 *       注意布尔表达式中!是单目运算符，需要特殊处理（读!时直接压栈，apply时取一个操作数）
 *
 * ★ 除法运算：C++中int/int向零舍入（与数学除法略有不同）
 * ★ 操作数可能为负 → 读数字时需判断前一个字符是否是 '-' 且在表达式开头或 '(' 后
 */
int expr_priority(char c) {  // ★ 中缀四则运算版
    return (c=='+'||c=='-')?1 : (c=='*'||c=='/')?2 : 0;
}
void expr_apply(stack<int> &val, char op) {
    int b=val.top(); val.pop();  // 注意弹出顺序：右操作数先出
    int a=val.top(); val.pop();
    if(op=='+') val.push(a+b);
    if(op=='-') val.push(a-b);
    if(op=='*') val.push(a*b);
    if(op=='/') val.push(a/b);   // 整数除法，题目保证除数非0
}
int eval_infix(const string &s) {
    stack<int> val; stack<char> op;
    for(int i=0; i<(int)s.size(); i++) {
        if(isdigit(s[i])) {
            int num=0; while(i<s.size()&&isdigit(s[i])) num=num*10+(s[i++]-'0');
            i--; val.push(num);
        } else if(s[i]=='(') op.push('(');
        else if(s[i]==')') {
            while(op.top()!='(') { expr_apply(val,op.top()); op.pop(); }
            op.pop();
        } else {
            while(!op.empty() && expr_priority(op.top()) >= expr_priority(s[i]))
                { expr_apply(val,op.top()); op.pop(); }
            op.push(s[i]);
        }
    }
    while(!op.empty()) { expr_apply(val,op.top()); op.pop(); }
    return val.top();
}
/*
 * ★ 改成布尔表达式只需要：
 *   1. 优先级: |=1, &=2, !=3
 *   2. apply中: a和b是bool(0/1), +→|  *→&  !→单目
 *   3. 读操作数改为读V/F → 压1/0
 *   4. !号读到时直接压栈，apply时弹出一个数取反压回
 * ★ 改成前缀表达式：
 *   从右往左扫描，遇到操作数压栈，遇到运算符弹出两个计算
 * ★ 改成后缀表达式：
 *   从左往右扫描，操作数压栈，运算符弹出两个计算（和后缀一样，只是方向不同）
 */

// ==================== A3. 单调队列（滑动窗口最值）====================
/*
 * 窗口大小为k，求每个窗口的最大值/最小值。
 * 核心：deque 存的是下标（不是值！），保证队首到队尾单调递减（求最大）。
 *
 * 为什么存下标不存值？因为需要判断队首是否已滑出窗口。
 * 判断条件 dq.front() <= i-k，则弹出。
 *
 * 变体：求最小值 → 把 <= 改成 >=（维护单调递增队列）
 * 变体：同时维护最大最小 → 两个deque，一个递减一个递增
 * 变体：窗口不定长但满足某种单调性 → 同样结构，边界条件改
 */
vector<int> slide_max(const vector<int> &a, int k) {
    int n=a.size(); vector<int> res; deque<int> dq;
    for(int i=0; i<n; i++) {
        // Step1: 移除过期的队首（滑出窗口的）
        while(!dq.empty() && dq.front() <= i-k) dq.pop_front();
        // Step2: 维护单调性——队尾比新元素小的全部淘汰
        while(!dq.empty() && a[dq.back()] <= a[i]) dq.pop_back();
        // ★ 求最小值时上面这行的 <= 改成 >=
        dq.push_back(i);
        // Step3: 窗口形成后输出答案
        if(i >= k-1) res.push_back(a[dq.front()]);
    }
    return res;
}

// ==================== A4. 优先队列（堆）—— 泛型 ====================
/*
 * 默认 priority_queue<T> = 大根堆（top是最大值）
 * 小根堆: priority_queue<T, vector<T>, greater<T>>
 *
 * 自定义比较（例如存pair或struct）：
 *   struct Node { int val, id; };
 *   bool operator<(const Node &a, const Node &b) { return a.val < b.val; } // 大根堆
 *   // 注意！priority_queue用<来判断，但"大"的在前面，需要反过来理解：
 *   // a<b为true → a在b后面 → b在top → 这是大根堆。想用小根堆就写成 a.val > b.val
 *
 * 常用模式：
 * ① 哈夫曼合并：每次取最小的两个 → 小根堆
 * ② Top-K最大值：维护大小为K的小根堆 → 新元素比堆顶大就替换
 * ③ N²和最小N个：BFS风格扩展 → 状态=当前选到的下标
 * ④ 动态中位数：对顶堆（大根堆L+小根堆R），保持L.size==R.size 或 L.size==R.size+1
 *
 * ★ 对顶堆维持平衡的代码（中位数问题）：
 *   if(L.empty()||x<=L.top()) L.push(x); else R.push(x);
 *   if(L.size() > R.size()+1) { R.push(L.top()); L.pop(); }
 *   if(R.size() > L.size())   { L.push(R.top()); R.pop(); }
 *   // 此时中位数永远是 L.top()
 */

// ==================== A5. BFS 泛型框架 ====================
/*
 * BFS = 求无权图的最短路径（每一步代价相同）
 *
 * 泛型写法（任意状态类型 State）：
 *   queue<State> q;
 *   unordered_map<State, int> dist;  // 或 vector<vector<int>> dist
 *   dist[start] = 0; q.push(start);
 *   while(!q.empty()) {
 *       State cur = q.front(); q.pop();
 *       if(cur == target) return dist[cur];  // ★ 出队时判重，不是入队时
 *       for each neighbor of cur:
 *           if(!dist.count(neighbor)) {
 *               dist[neighbor] = dist[cur] + 1;
 *               q.push(neighbor);
 *           }
 *   }
 *   return -1;  // 无法到达
 *
 * ★ 网格BFS（2D地图）：State = {x, y}，用二维数组 dist[x][y] 而非 map（更快）
 *   int dx[]={0,1,0,-1}, dy[]={1,0,-1,0}; // 四方向
 * ★ 迷宫变体（蛇）：State = {tail_x, tail_y, dir}  方向 0=水平 1=竖直
 * ★ 八数码：State = string(9个字符)，空格与上下左右交换（注意边界条件：在左边缘不能左移）
 *   移动规则：p=空白位置, 若p>=3可上移(swap(p,p-3)), p<=5可下移, p%3!=0可左移, p%3!=2可右移
 */

// ==================== A6. DFS 回溯框架 ====================
/*
 * 用于：N皇后、排列组合、棋盘覆盖
 *
 * 泛型写法：
 *   void dfs(int depth) {
 *       if(depth == n) { /* 找到一个解, 记录或计数 * / return; }
 *       for each candidate:
 *           if(!is_valid(candidate)) continue;  // 剪枝
 *           mark(candidate, used);
 *           dfs(depth+1);
 *           unmark(candidate, used);     // ★ 回溯——恢复现场
 *   }
 *
 * ★ N皇后剪枝：用3个bool数组标记列和两条对角线
 *   列 col[c], 主对角线 diag1[r+c], 副对角线 diag2[r-c+n]
 *   (r,c)占位 → col[c]=diag1[r+c]=diag2[r-c+n]=true
 *   为什么diag2的偏移是 n？因为 r-c 最小为 -(n-1)，加n映射到正数
 *   注意：副对角线编号为 r-c+n，对角线总数为 2n 个
 *
 * ★ N皇后变体（有障碍）：在is_valid中加 if(board[r][c]=='#') continue
 */

// ==================== A7. 并查集（DSU）====================
/*
 * 用途：连通性判断、MST-Kruskal、种类并查集(食物链)
 *
 * ★ 为什么要"按大小合并"（if(sz[a]<sz[b]) swap）？
 *   保证树高度 ≤ log n，路径压缩+按秩合并使单次操作接近O(1)
 * ★ 路径压缩：find(x)时把x直接挂到根上
 */
struct DSU {
    vector<int> fa, sz;
    DSU(int n):fa(n+1),sz(n+1,1) { for(int i=0;i<=n;i++) fa[i]=i; }
    int find(int x) { return fa[x]==x?x:fa[x]=find(fa[x]); }
    void unite(int a, int b) {
        a=find(a); b=find(b);
        if(a==b) return;
        if(sz[a] < sz[b]) swap(a, b);  // ★ a始终是大树，小树b挂在大树a上
        fa[b] = a; sz[a] += sz[b];
    }
    bool same(int a, int b) { return find(a)==find(b); }
};

/*
 * ★ 种类并查集（食物链 / 犯罪团伙）：
 * 方法1: 开 3*N 的空间。x 表示"x是A类"，x+N表示"x是B类"，x+2N表示"x是C类"
 *   A吃B → unite(x, y+N); unite(x+N, y+2N); unite(x+2N, y)
 *   A与B同类 → unite(x, y); unite(x+N, y+N); unite(x+2N, y+2N)
 *   判断冲突：如果已经 unite 过矛盾的关系 → 假话
 *
 * 方法2: 带权并查集（rel[x]=0同类/1吃父/2被父吃）
 *   路径压缩时更新 rel[x] = (rel[x]+rel[fa[x]])%3
 *   合并时根据关系推导 rel[rx] = (type - rel[x] + rel[y] + 3) % 3
 */
struct WeightedDSU {
    vector<int> fa, rel;
    WeightedDSU(int n):fa(n+1),rel(n+1,0) { for(int i=0;i<=n;i++) fa[i]=i; }
    int find(int x) {
        if(fa[x]==x) return x;
        int rt = find(fa[x]);
        rel[x] = (rel[x] + rel[fa[x]]) % 3;  // ★ 更新：链路上的关系累加
        return fa[x] = rt;
    }
    bool unite(int x, int y, int type) { // type:0同类 1吃 2被吃
        int rx=find(x), ry=find(y);
        if(rx==ry) return (rel[x]-rel[y]+3)%3 == type;  // 验证
        fa[rx] = ry;
        rel[rx] = (type - rel[x] + rel[y] + 3) % 3;     // ★ 推导新关系
        return true;
    }
};

// ==================== A8. 最短路 —— Dijkstra（堆优化+路径）====================
/*
 * 适用：非负权图。O((n+m) log n)
 * ★ 注意：用 priority_queue<pii, vector<pii>, greater<pii>> —— 小根堆
 * ★ dist[u]是最短路，当从堆里弹出来的 d > dist[u] 说明这是过时信息，跳过
 *   为什么会有过时信息？同一个点可能被多次push（每次找到更短路都会push），
 *   只有第一次弹出的是正确的（最小的那个），后面的都是过时的
 * ★ 路径记录：prev[v]=u 记录v的前驱。到达终点后从终点沿prev回溯到起点再reverse
 */
vector<int> dijkstra(int s, int n, const vector<vector<pii>> &g, vector<int> &prev) {
    vector<int> dist(n+1, INF); dist[s]=0;
    prev.assign(n+1, -1);
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    pq.push({0, s});
    while(!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if(d > dist[u]) continue;  // ★ 过时信息，跳过
        for(auto [v, w] : g[u]) {
            if(dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
                prev[v] = u;            // ★ 记录路径
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}
// 回溯路径：
vector<int> get_path(int s, int t, const vector<int> &prev) {
    vector<int> p;
    for(int v=t; v!=-1; v=prev[v]) p.push_back(v);
    reverse(p.begin(), p.end());
    return (p[0]==s) ? p : vector<int>{};
}

/*
 * ★ "最短路的边权全部为1"的变体 → BFS即可（不需要Dijkstra的堆）
 * ★ "二分答案 + 最短路"变体：二分一个阈值X，重新定义边权（>X的边权=1, ≤X的边权=0）
 *   跑0/1 BFS (deque: 0权从队首入, 1权从队尾入) 或直接用Dijkstra
 */

// ==================== A9. Floyd 全源最短路 + 路径 ====================
/*
 * 适用：n≤500 的图，需要任意两点间最短路。O(n³)
 *
 * ★ k在最外层（中介点），不是i或j！原因：当加入中介点k时，dist[i][j]必须使用前k-1个点的信息
 * ★ 路径记录：path[i][j] = i→j最短路上j的前一个节点
 *   初始：有直接边则path[i][j]=i，否则-1
 *   更新：如果经过k会更优，path[i][j]=path[k][j]（继承k→j路径上j的前驱）
 * ★ 判断负环：跑完Floyd后如果 dist[i][i] < 0，则存在负环
 * ★ 传递闭包变体：dist[i][j]改为bool，"加"改成"或"，"乘"改成"与"
 */
int Floyd_d[505][505], Floyd_path[505][505];
void floyd_init(int n) {
    for(int i=1; i<=n; i++)
        for(int j=1; j<=n; j++) {
            Floyd_d[i][j] = (i==j ? 0 : INF);
            Floyd_path[i][j] = (i==j || Floyd_d[i][j]==INF ? -1 : i);
        }
}
void floyd_run(int n) {
    for(int k=1; k<=n; k++)           // ★ k在最外层
        for(int i=1; i<=n; i++)
            for(int j=1; j<=n; j++)
                if(Floyd_d[i][k]!=INF && Floyd_d[k][j]!=INF &&
                   Floyd_d[i][j] > Floyd_d[i][k] + Floyd_d[k][j]) {
                    Floyd_d[i][j] = Floyd_d[i][k] + Floyd_d[k][j];
                    Floyd_path[i][j] = Floyd_path[k][j];
                }
}
vector<int> floyd_get_path(int i, int j) {
    if(Floyd_d[i][j]==INF) return {};
    vector<int> p;
    for(int cur=j; cur!=i; cur=Floyd_path[i][cur]) {
        p.push_back(cur);
        if(Floyd_path[i][cur]==-1) break;
    }
    p.push_back(i);
    reverse(p.begin(), p.end());
    return p;
}

// ==================== A10. 最小生成树 —— Kruskal + Prim ====================
/*
 * Kruskal（加边法）：对所有边排序，贪心选最小的不构成环的边。O(M log M)
 *   适用：稀疏图（M < N²）
 *   与DSU配合：每条边如果两端点不在同一集合则选中
 *
 * Prim（加点法）：从任意起点开始，每次加距离已选集合最近的未选点。O(M log N)
 *   适用：稠密图。O(N²)的暴力Prim（不用堆）在n=5000且边极密时反而更快
 *
 * ★ MST特殊变体（完全图只有0/1两种边权）：
 *   0权边构成的连通块内部不需要任何代价
 *   块之间需要1权边连接 → 答案是"连通块个数 − 1"
 *   用并查集合并所有0权边（其实是合并所有m条1权边之外的补图边）
 */
int kruskal(int n, vector<tuple<int,int,int>> &edges) {
    sort(edges.begin(), edges.end());  // {w, u, v} —— 按w排序
    DSU dsu(n); int ans=0, cnt=0;
    for(auto [w, u, v] : edges) {
        if(!dsu.same(u, v)) { dsu.unite(u, v); ans+=w; if(++cnt==n-1) break; }
    }
    return cnt==n-1 ? ans : -1;  // -1表示不连通
}
int prim(int n, const vector<vector<pii>> &g) {
    vector<bool> vis(n+1, false);
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    pq.push({0, 1});  // {边权, 节点}
    int ans=0, cnt=0;
    while(!pq.empty()) {
        auto [w, u] = pq.top(); pq.pop();
        if(vis[u]) continue;  // ★ 已经加入过了，跳过
        vis[u]=true; ans+=w; cnt++;
        for(auto [v, w2]: g[u])
            if(!vis[v]) pq.push({w2, v});
    }
    return cnt==n ? ans : -1;
}

// ==================== A11. 拓扑排序 + 关键路径 ====================
/*
 * 拓扑排序：每次选入度为0的节点输出。
 *   → 若要求编号小的优先：priority_queue<int,vector<int>,greater<int>> 替代 queue
 *   → 若最后结果长度 < n：有环，无法拓扑排序
 *
 * 关键路径（AOE网）：边权=活动持续时间，求关键活动（延迟它就会延迟整个项目）
 *   1. 正向拓扑求 ve[i]=从源点到i的最长路径（max）
 *   2. 反向拓扑求 vl[i]=从汇点反推的最晚开始时间（min），初始化 vl[汇]=ve[汇]
 *   3. 活动(u→v,耗时w)是关键活动 ⟺ ve[u] == vl[v] - w
 */
vector<int> topo_sort(int n, const vector<pii> &edges) {
    vector<vector<int>> g(n+1); vector<int> indeg(n+1);
    for(auto [u,v]:edges) { g[u].push_back(v); indeg[v]++; }
    priority_queue<int,vector<int>,greater<int>> pq;
    for(int i=1; i<=n; i++) if(!indeg[i]) pq.push(i);
    vector<int> res;
    while(!pq.empty()) {
        int u=pq.top(); pq.pop(); res.push_back(u);
        for(int v:g[u]) if(--indeg[v]==0) pq.push(v);
    }
    return res;  // res.size()<n 则说明有环
}
// 关键路径 → 参见 Part B 对应题目

// ==================== A12. KMP ====================
/*
 * next[i] = pattern[0..i]的最长相等前后缀长度（也叫LPS）
 * next[0]=0（单个字符没有真前后缀）
 * 使用场景：单模式匹配、字符串周期、最小循环节
 *   最小周期 = n - next[n-1]（如果 n % (n-next[n-1]) == 0）
 *
 * ★ 搜索时j=next[j-1]的作用：
 *   当text[i]和pattern[j]不匹配时，j应该跳到哪里重新开始比较？
 *   答案是next[j-1]——已经匹配的j个字符中，前缀和后缀相同的长度
 */
vector<int> kmp_build_next(const string &p) {
    int m=p.size(); vector<int> nxt(m);
    for(int i=1, j=0; i<m; i++) {   // j=当前匹配的前缀长度
        while(j>0 && p[i]!=p[j]) j=nxt[j-1];  // ★ 回退
        if(p[i]==p[j]) j++;
        nxt[i]=j;
    }
    return nxt;
}
int kmp_search(const string &t, const string &p) {
    if(p.empty()) return 0;
    auto nxt = kmp_build_next(p);
    int n=t.size(), m=p.size();
    for(int i=0, j=0; i<n; i++) {
        while(j>0 && t[i]!=p[j]) j=nxt[j-1];
        if(t[i]==p[j]) j++;
        if(j==m) return i-m+1;  // 找到，返回起始位置
    }
    return -1;
}

// ==================== A13. 树的多种构建方式 ====================
/*
 * ① 前序+中序 → 构建二叉树（后序+中序同理）
 *   关键：用 unordered_map 存中序中 value→index，使查找从O(n²)降到O(n)
 *   根 = pre[preL]，在中序中的位置 = idx[根]，左子树大小 = pos - inL
 *   递归：左=[preL+1, preL+leftSize] x [inL, pos-1]
 *        右=[preL+leftSize+1, preR] x [pos+1, inR]
 *
 * ② 层次构建BST（逐个插入）
 *   对每个输入值x：从根开始，小于往左，大于往右，直到空位插入。重复值跳过。
 *
 * ③ d/u字符串 → 树高度
 *   d=进入孩子(depth+1), u=回父节点(depth-1)
 *   普通树高度 = 整个遍历过程中depth的最大值
 *
 * ④ 完全二叉树的层序数组表示：节点i的左子=2i+1 右子=2i+2 (0-based)
 *   这个性质可以直接用来按层求和，不需要显式建树
 *
 * ★ "二叉树操作"（交换节点/查最左）用数组存：
 *   数组 lch[N], rch[N], parent[N] 存每个节点的孩子和父亲
 *   交换节点x和y：修改它们各自父亲的孩子指针，再交换x和y的父亲
 *   查最左节点：while(lch[x]!=-1) x=lch[x]
 *   N≤100 时数组完全够，不需要完全二叉树（数组索引就是节点标识，不是完全二叉树的层序编号！）
 */

/*============================================================================
 * PART B — 题库每道题的解法（套用泛型模板 + 指出哪里不同）
 *============================================================================*/
/*
 * 题1: 删除数组中的元素（链表）
 *   要求：必须用链表。建立[虚拟头→n个节点]，遍历删除值=k的节点
 *   数据: N≤200000（纯链表O(N)可以过）
 *
 * 题2: 字符串插入
 *   找str中ASCII码最大的第一个字符位置pos → substr拼接
 *
 * 题3: 拼写检查
 *   对每个查询词，遍历词典，编辑距离=1的加入答案
 *   编辑距离=1的检查：长度差>1直接跳过；长度相同→恰有1处不同；长度差1→双指针跳过一个
 *   复杂度: Q×D×L ≤ 50×10000×15 = 7.5M，完全足够
 *
 * 题4: 字符串周期
 *   枚举每个能整除n的len，检查s[0..n-len-1]==s[len..n-1]（或暴力s[i]==s[i%len]）
 *   n≤10^6，枚举所有约数+验证 O(n√n)可能超时 → 用KMP next数组优化
 *   最优：求 p=n-next[n-1]，若n%p==0则遍历所有p的倍数为周期，否则整个串是周期
 *
 * 题5: 通配符匹配
 *   DP: dp[i][j]=s前i个和p前j个是否匹配。O(nm)。利用A1泛型DP即可。
 *   ? → dp[i-1][j-1]转移; * → dp[i-1][j]||dp[i][j-1]转移
 *
 * 题6: 中缀表达式的值
 *   ★ 直接套 A2 中缀表达式模板。数据n≤600，O(n)秒过。
 *
 * 题7: 布尔表达式
 *   ★ 修改A2的优先级表，!=3单目, &=1, |=0。apply中改成逻辑运算
 *
 * 题8: 滑动窗口的最大值
 *   ★ 直接套 A3 单调队列模板。t组数据∑n≤10^6，O(n)秒过。
 *
 * 题9: 学生总分排序
 *   sort + 自定义cmp（多关键字：先总分降序，再学号升序）。输出时补充总分列。
 *
 * 题10: 字符串逆序对排序
 *   统计每个字符串的逆序对数 O(m*L²)，stable_sort按逆序对数排序（用stable保持稳定）
 *
 * 题11: 吃最大的糖果
 *   ★ 大根堆：A w→push(w); T→cout<<top(),pop()。O(N log N)
 *
 * 题12: 序列合并
 *   排序A和B。对每个A[i]与B[0]配对放入小根堆(sum,i,j=0)
 *   每次弹出一个，若j+1<N则推入(A[i]+B[j+1], i, j+1)。共弹N次。O(N log N)
 *
 * 题13: 合并果子
 *   ★ 套 A4 哈夫曼模板。小根堆取最小的两个合并再放回。n-1次合并，O(N log N)
 *
 * 题14: 二叉搜索树的层次遍历
 *   ★ 套 A13② 逐个插入构建BST，再BFS层次遍历
 *
 * 题15: 二叉树的操作
 *   ★ 用A13末尾的数组法存树：lch[n], rch[n], parent[n]
 *   交换节点x,y：先找各自的父亲px,py和是左子还是右子，交换两处指针，再交换parent[x],parent[y]
 *   查最左：while(lch[x]!=-1) x=lch[x]
 *
 * 题16: 树的转换(d/u字符串)
 *   ★ 套 A13③。转前树高=depth最大值。转后=构建N-ary树→转为左儿子右兄弟二叉树→算二叉树高度
 *
 * 题17: 热血格斗场
 *   set<pair<实力,id>>。新人加入时lower_bound找>=实力的第一个人，
 *   同时prev(it)找<实力的最后一个人。比较两者与新人实力差，选差的绝对值更小者。
 *   若差值相同选实力较小者。然后insert新人。O(N log N)
 *
 * 题18: 正方形
 *   所有点放入set<pair<int,int>>。枚举每对点，根据向量旋转90°计算另两点坐标，
 *   set检查是否存在。每个正方形被数4次→除以4。O(N² log N)，N≤1000可以在2000ms内完成。
 *
 * 题19: N皇后
 *   ★ 套 A6 DFS回溯框架。剪枝用3个bool数组（列、主对角线、副对角线）。
 *   n≤13，解总数≤73712。输出前3个解+总数。
 *
 * 题20: 聪明的质监员
 *   二分W，对每个W：前缀和预处理cnt和sum_v，O(m)求Y。
 *   若Y>S说明W太小需增大，否则减小。过程中跟踪min|S-Y|。O((n+m)logW)
 *
 * 题21: 判断图连通
 *   ★ 用A7 DSU（并查集）：合并所有边后检查是否所有点find(1)==find(i)
 *   或用BFS从1出发计访问点数==N。O(N+M)
 *
 * 题22: 拓扑排序
 *   ★ 套 A11 拓扑排序模板（小根堆版）。题目要求编号小的优先。
 *   输入格式特殊：顶点数v,弧数a,然后a行边。输出"v"+编号
 *
 * 题23: 丛林中的路（MST）
 *   ★ 套 A10 Kruskal。输入需要解析字母→编号(A=1,B=2,...)
 *
 * 题24: 兔子与樱花（Dijkstra+路径输出）
 *   ★ 套 A8 Dijkstra。地名用map<string,int>映射成编号。
 *   用prev数组记录前驱，到达终点后回溯输出路径
 *
 * 附加01: 最小生成树(0/1边权完全图)
 *   0权边不给定=补图。所有0权边构成的连通块内无需代价。
 *   问题转化为求补图的连通块数。用BFS+set维护未访问节点集遍历补图。
 *   答案 = 连通块数 - 1
 *
 * 附加02: 货运费用
 *   只保留限重L≥W的边，然后BFS从1开始求到N的最短步数。
 *   边权都为1所以BFS是最短路（不需要Dijkstra）。不能到达输出-1
 *
 * 附加03: 联合权值
 *   距离=2的点对有共同的邻居。遍历每个节点u，其邻居列表内两两距离都是2。
 *   最大联合权值=邻居中最大两个W的乘积
 *   权值和=(ΣW邻居)² - Σ(W邻居²)，对每个u累加并取模
 *
 * 附加04: 巨大的圣诞树
 *   ★ 套 A10 Kruskal或Prim求MST。每条边代价=单价×(该边连接的子树权重和)
 *   实际上是求以1为根的最小生成树时，总代价=Σ(边长×子树权重和)。
 *   等价于按MST选出n-1条边后，每条边的贡献=边长×(该边连接的子树节点权重和)
 *
 * 附加05: 电话线路
 *   二分答案X：若存在路径使得花费>X的边≤K条则可行。
 *   对每个X：>X的边权=1，≤X的边权=0，求1到N的0/1最短路。
 *   若最短距离≤K则X可行。二分求最小X。
 *
 * 附加06: 旅游巴士
 *   每条路开放时间a[i]，不能早于a[i]通过。到达/离开必须是k的倍数。
 *   状态：(node, t%k)，dist[node][r]=最早到达node且时刻%k=r的时间
 *   边转移：若当前时间t≥a[edge]，则可走→(next, (t+1)%k)
 *   N≤10^4, k≤100，状态数≤10^6。用Dijkstra（或BFS因为步长=1）
 *
 * 附加07: 李太白饮酒（不相邻选数）
 *   ★ dp[i]=max(dp[i-1], dp[i-2]+a[i])。可滚动到O(1)空间
 *
 * 附加08: 最优包含（S修改变成包含T的最少修改）
 *   ★ dp[i][j]=S前i个包含T前j个的最少修改次数
 *   dp[i][j]=min(dp[i-1][j], dp[i-1][j-1]+(S[i-1]!=T[j-1]))
 *
 * 附加09: 山区建小学
 *   区间DP: dp[i][j]=前i个村庄建j个小学的最小距离和
 *   w[l][r]=区间[l,r]只建1个小学的最小距离和（建在中位数位置）
 *   dp[i][j]=min_{k=j-1}^{i-1}{dp[k][j-1]+w[k+1][i]}
 *
 * 附加10: 发现它，抓住它（犯罪团伙）
 *   ★ 套 A7 WeightedDSU（带权并查集），rel=0同伙/1不同伙
 *   D a b → unite(a,b,1)
 *   A a b → same?根据rel判断：若rel[a]==rel[b]则同伙
 *
 * 附加11: 食物链
 *   ★ 套 A7 WeightedDSU，rel=0同类/1吃父/2被父吃
 *   假话判断：①X>N或Y>N ②说D=2(吃)但X==Y ③与已知关系矛盾
 *
 * 附加12: Mayan游戏
 *   DFS回溯+模拟。每一步枚举可移动的方块，模拟消除→掉落→连锁消除
 *
 * 重建01: 由中根和后根重建二叉树
 *   ★ 套 A13①：后序最后一个是根，在中序中定位根，递归左右
 *
 * 文本02: 文本二叉树
 *   根据'-'数量=深度来解析层次关系。用last_node_at_depth[d]存每层最后出现的节点
 *
 * 表达式03: 表达式树
 *   ★ 中缀→后缀：用A2框架，但apply时不计算结果而是输出运算符到字符串
 *   建树：后序遍历构建表达式树。再输出图形（需要计算每个节点位置）
 *
 * 完全04: 完全二叉树的权值
 *   按层求和：第i层有2^{i-1}个节点。直接遍历数组，按层累加
 *
 * FBI05: FBI树
 *   递归：长度为1→B(全0)或I(全1)；否则对半分递归，根据左右子类型决定当前类型
 *   输出后序遍历序列
 *
 * 查找树06: 判断BST/镜像BST前序+输出后序
 *   递归验证前序：第一个是根，之后<root是左，>root是右。左右分界后不能再有<root
 *   镜像版取反。验证通过后递归输出后序
 *
 * 镜面07: 树的镜面映射
 *   伪满二叉树前序输入。先构建二叉树（含虚节点$），再镜面映射（交换每个节点所有子节点的顺序）
 *   再转N-ary，再BFS
 *
 * 开关灯08: 树上开关灯
 *   N,Q≤10^5。子树修改+子树查询→Euler Tour(DFS序)+BIT/线段树
 *   每个节点的子树在Euler序中是一段连续区间！区间翻转=区间异或，区间查询=区间求和
 *
 * 同构09: 树的同构
 *   对每棵树做树哈希：每个节点的哈希值="("+排序后的孩子哈希+"拼接"+")"
 *   两棵树同构⟺根节点哈希值相同
 *
 * 对称10: 对称二叉树
 *   遍历每个节点，检查以该节点为根的子树是否对称
 *   对称检查递归：left的左vs right的右 + left的右vs right的左，且权值相等
 *
 * 树链11: 树链剖分
 *   重链剖分+线段树。路径修改/查询沿重链跳到LCA；子树修改/查询用Euler序区间操作
 *
 * 地铁03: 地铁环线
 *   前缀和：环形总距离sum = ΣAi。正向距离=pref[Y-1]-pref[X-1]
 *   答案=min(正向距离, sum-正向距离)
 *
 * 数对04: Ai≠Aj的数对个数
 *   总数对=C(n,2)。减去相同值的数对：对每种值v出现cnt[v]次→减去C(cnt[v],2)
 *   用map<int,int>统计次数。Ai≤10^9需map（不能直接数组）
 *
 * 跳石头05: 颜色跳跃
 *   从1跳到n，可以跳i+1或跳到右边第一个同色石头。
 *   BFS或DP：dp[i]=min(dp[i-1]+1, first_occur[color[i]]+1)，扫描一遍即可
 *
 * 踩方格06: 只能向北东西走，n≤20
 *   找规律递推: f[0]=1, f[1]=3, f[i]=2*f[i-1]+f[i-2]
 *
 * 完美的爱07: 子数组平均值=520
 *   等价于对所有数减去520后求子数组和为0的最长区间
 *   用前缀和+map：pref[j]==pref[i]→区间(i,j]的和为0
 *
 * 八数码08: 滑块谜题
 *   ★ 套 A5 BFS框架，State=9位string，dist用unordered_map<string,int>
 *
 * N皇后09(附加): 有障碍的N皇后
 *   ★ 套 A6 DFS，在is_valid中加 if(board[r][c]=='#') continue
 *
 * 密码15: 枚举满足"o必须包含/x不能包含/?任意"的4位密码数
 *   计算：确定必须包含的数字集合S，从0-9中选(4-|S|)个?位置填数字
 *   答案 = C(10-|x|-|o|, 4-|o|) * 4!（排列）
 *
 * 苹果树16: 树+修改节点状态+查询邻居苹果总数
 *   直接维护每个节点的苹果数，查询时遍历邻居累加
 *   如果度数大：维护每个节点的 answer = 邻居苹果和，修改时更新自己和所有邻居
 *
 * 蛇入迷宫17: 蛇(长度2)走迷宫
 *   ★ 套 A5 BFS。State = {tail_x, tail_y, 0水平/1竖直}
 *   平移：tail和head都往同一方向走，检查都不碰障碍不越界
 *   旋转：尾巴不动，头绕尾巴转90°，检查新head位置。水平→竖直：头从(r,c)转到(r+1,c-1)
 *
 * 复制粘贴18: 复制整个T+粘贴到末尾，使S成为T子序列的最少操作数
 *   贪心：每次在T中匹配S的尽可能多的字符，不够则copy+paste
 *   cnt=0; while(pos<S.size()){在T中顺序匹配S[pos..]; 不匹配则copy+paste}
 */

/*============================================================================
 * PART C — DP多变量实例
 *============================================================================*/
/*
 * DP没有统一的"泛型"，但有几个经典套路。每个套路给出核心状态定义和转移方程。
 */

// C1. 线性DP —— 状态通常是一维的，转移来自前1~3个位置
// 例：打家劫舍(不相邻选数)
int dp_house_robber(const vector<int> &a) {
    int pre2=0, pre1=0;
    for(int x:a) { int cur=max(pre1, pre2+x); pre2=pre1; pre1=cur; }
    return pre1;  // O(n), O(1)
}

// C2. 双序列DP —— dp[i][j]表示第一个序列前i个和第二个序列前j个的关系
// 例: 编辑距离 / LCS / 最优包含
// dp[i][j] = min(dp[i-1][j], dp[i-1][j-1]+(S[i-1]!=T[j-1]))  // 最优包含
int dp_min_modify(const string &S, const string &T) {
    int n=S.size(), m=T.size();
    vector<vector<int>> dp(n+1, vector<int>(m+1, INF));
    for(int i=0; i<=n; i++) dp[i][0]=0;  // 空T不需要修改
    for(int i=1; i<=n; i++)
        for(int j=1; j<=m; j++)
            dp[i][j]=min(dp[i-1][j], dp[i-1][j-1]+(S[i-1]!=T[j-1]));
    return dp[n][m];
}
// 通配符匹配(同样dp[i][j]结构):
// dp[i][j]=dp[i-1][j-1] (字符匹配或?)
// dp[i][j]=dp[i-1][j] || dp[i][j-1] (*匹配)

// C3. 区间DP —— 枚举区间长度len，再枚举起点i，在中间找分割点k
// dp[i][j] = min_{k=i}^{j-1}(dp[i][k] + dp[k+1][j] + cost(i,j))
// 例: 石子合并、山区建小学
int dp_school(const vector<int> &dist, int m, int n) {
    // dist: 相邻村庄距离的前缀和，m=村庄数，n=建小学数
    // w[l][r] = 在[l,r]建1所学校的最小距离和（建在中间位置）
    // dp[i][j] = min_{k=j-1}^{i-1} {dp[k][j-1] + w[k+1][i]}
    // 实现略——需预计算w[][]和dp[][]
    return 0;
}

// C4. 背包DP —— 每个物品选或不选，有容量限制
// 0-1背包: dp[w] = max(dp[w], dp[w-wi]+vi)  (w从大到小遍历! 保证每个物品只用一次)
// 完全背包: dp[w] = max(dp[w], dp[w-wi]+vi) (w从小到大遍历，允许多次)
// 例：李太白饮酒也可以看作每个酒家选/不选的0-1背包，容量=不能相邻的约束→实际是线性DP

// C5. 状态压缩DP —— n≤20时用位掩码表示集合
// dp[mask] = 以mask表示的集合的最优值
// 例: TSP、N皇后变体（小n）
// 转移: dp[mask|(1<<i)] = min(dp[mask|(1<<i)], dp[mask]+cost(last,i))

// C6. 树形DP —— 后序遍历，每个节点的dp值由孩子推导
// 例: 树的最大独立集、树的重心、树上最长路径
// dp[u][0] = Σmax(dp[v][0], dp[v][1])  // u不选
// dp[u][1] = 1 + Σdp[v][0]            // u选了，孩子都不能选

// C7. 滚动数组优化 —— 任意DP中如果dp[i]只依赖于dp[i-1]和dp[i-2]
// 可以用2~3个变量取代整个dp数组，使空间从O(n)降到O(1)

/*============================================================================
 * PART D — 数据规模 & 算法选择 & STL速查
 *============================================================================*/
// N ≤ 10         → O(N!) 全排列(next_permutation)、O(2^N)子集枚举
// N ≤ 15-20      → O(2^N) 状态压缩DP
// N ≤ 50         → 通配符DP O(N²) 小常数
// N ≤ 100        → Floyd O(N³)、区间DP O(N³)、BFS网格(10^4格)
// N ≤ 500        → Floyd O(N³)、DP O(N²)、Prim-Dense O(N²)、背包
// N ≤ 1000       → Dijkstra(O(N²)朴素)、DP O(N²)
// N ≤ 10000      → 堆优化Dijkstra O(MlogN)、Kruskal O(MlogM)、哈夫曼
// N ≤ 10^5       → sort O(NlogN)、BIT/线段树、并查集、单调队列、前缀和
//               → 堆优化Dijkstra (M≤2e5时)
// N ≤ 3×10^5     → O(NlogN) sort、O(N) DP+Deque优化、O(N) BFS/DFS
// N ≤ 10^6       → O(N) 双指针、桶排、前缀和、单调队列、KMP
// N ≤ 10^7       → 线性筛、快读（极少）

// STL速查:
// sort(v.begin(),v.end(),cmp)   stable_sort  stable_partition
// lower_bound(begin,end,x)      upper_bound(begin,end,x)
// binary_search(begin,end,x)    返回bool
// unique(v.begin(),v.end())     返回去重后的end迭代器，配合v.erase使用
// next_permutation(v.begin(),v.end())  生成全排列（必须先sort）
// __gcd(a,b)  (GCC内置, 也是C++17标准)    __builtin_popcount(x) 二进制1的个数
// min_element / max_element 返回迭代器，取值要解引用
// accumulate(v.begin(),v.end(), 0LL) 求和
// priority_queue<int,vector<int>,greater<int>> 小根堆

// 常用define:
// #define pb push_back
// #define all(v) v.begin(),v.end()
// typedef pair<int,int> pii;
// const int INF = 0x3f3f3f3f;  // 大约1.06e9，两个INF相加不溢出

signed main() {
    ios::sync_with_stdio(false); cin.tie(0);
    return 0;
}
